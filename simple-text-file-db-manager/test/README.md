# Test Framework (MVP) — Simple Text File DB Manager

Este diretório contém o nosso framework de testes minimalista em C e os testes por domínio do projeto. A proposta é didática, ergonômica e evolutiva: começar simples (MVP) e crescer com recursos como isolamento de processos, fixtures, mocking avançado e cobertura, conforme a necessidade.

---

## Objetivos

- Facilitar escrever e rodar testes unitários em C sem dependências externas.
- Separar testes por domínio (ex.: `db/`, `parser/`) com seus próprios mocks.
- Tornar o fluxo de execução simples: escrever um teste, compilar e rodar.
- Permitir simular cenários reais (sucesso/falha) com mocks de funções da libc.

---

## Estrutura do diretório

```
test/
├── framework/
│   ├── includes/
│   │   └── test_framework.h     # Macros (TEST, ASSERT_TRUE) e declarações
│   └── src/
│       └── test_framework.c     # Implementação: test_fail, registro, runner (MVP)
├── db/
│   ├── mock.h                   # Interface de mocks do domínio DB
│   ├── mock.c                   # Implementação dos mocks do domínio DB
│   └── database_open_test.c     # Testes do módulo DB
├── Makefile                     # Alvos para compilar/rodar testes (por domínio)
└── test_runner.c                # Runner principal (pode haver um por domínio)
```

---

## Convenções que adotamos

### Organização por domínio
- Cada domínio tem sua própria pasta de testes e seus próprios mocks:
  - `test/db/` para funcionalidades de banco de dados (arquivos, conexões, etc.).
  - `test/parser/` para funcionalidades de parsing/tokenização (futuramente).
- Cada domínio possui:
  - `mock.h` com a **interface pública** dos mocks daquele domínio.
  - `mock.c` com a **implementação** dos mocks (estado interno `static`).

### Nomeação
- Arquivos de teste terminam com `_test.c` (ex.: `database_open_test.c`).
- Funções de teste usam a macro `TEST(nome_do_teste)` com snake_case.
- Helpers de mock são prefixados pelo domínio:
  - DB: `db_mock_fopen_returns_null`, `db_mock_reset`, etc.
  - Parser (futuro): `parser_mock_read_returns_eof`, `parser_mock_reset`, etc.

### Mocks com Linker Wrapping
- Interceptamos chamadas a funções da libc via linker (`--wrap`):
  - DB: `-Wl,--wrap=fopen` (e opcionalmente `--wrap=fclose`, `--wrap=fprintf`, etc.).
  - Parser (futuro): `-Wl,--wrap=read`, `--wrap=open`, `--wrap=close`.
- Dentro do mock, implementamos `__wrap_<func>` e, quando necessário, chamamos a função real via `__real_<func>`.

### Macros do framework
- `TEST(name)`: define e auto-registra um teste via `__attribute__((constructor))` (GCC/Clang).
- `ASSERT_TRUE(condition)`: falha o teste se `condition` for falsa e chama `test_fail`.

### Auto-registro de testes
- Cada `TEST(...)` gera uma função construtora que chama `test_register("nome", ponteiro)` **antes** do `main()`.
- Isso elimina a necessidade de manter manualmente uma lista de testes.
- Observação: `__attribute__((constructor))` não é suportado em MSVC; para portabilidade total, podemos adicionar um modo de registro manual futuramente.

### Limpeza de estado
- Todo teste que muda estado (ex.: mocks) deve chamar `*_mock_reset()` no início e no fim.
- Testes que criam arquivos devem removê-los no cleanup.

---

## Como escrever um teste

### 1) Inclua o framework e os headers necessários
```c
#include "framework/includes/test_framework.h"
#include "includes/text-db.h"
#include "db/mock.h"  // mocks do domínio DB
```

### 2) Escreva um teste simples
```c
TEST(database_open_succeeds_with_valid_path) {
    db_mock_reset();

    // Chame sua função sob teste (exemplo com enum de ação DB_CREATE)
    Connection conn = database_open("/tmp/test_db.txt", DB_CREATE);

    ASSERT_TRUE(conn.file != NULL);

    // Cleanup
    if (conn.file) fclose(conn.file);
    remove("/tmp/test_db.txt");
}
```

### 3) Teste cenário de falha com mock
```c
TEST(database_open_fails_when_fopen_returns_null) {
    // Arrange
    db_mock_reset();
    db_mock_fopen_returns_null();

    // Act
    Connection conn = database_open("/tmp/test_db.txt", DB_CREATE);

    // Assert
    ASSERT_TRUE(conn.file == NULL);

    // Cleanup
    db_mock_reset();
}
```

### 4) (Opcional) Mock customizado
```c
// Exemplo de mock custom para capturar argumentos ou simular comportamento avançado
static FILE* my_custom_fopen(const char* path, const char* mode) {
    // retornar NULL para caminhos específicos, por exemplo
    if (path && strstr(path, "forbidden")) return NULL;
    return __real_fopen(path, mode);  // chama função real
}

TEST(database_open_with_custom_fopen) {
    db_mock_reset();
    db_mock_fopen_set_custom(my_custom_fopen);

    Connection conn = database_open("/tmp/test_db.txt", DB_CREATE);
    ASSERT_TRUE(conn.file != NULL);

    if (conn.file) fclose(conn.file);
    remove("/tmp/test_db.txt");

    db_mock_reset();
}
```

---

## Como rodar os testes

Os comandos exatos dependem do `test/Makefile`. A ideia é manter alvos por domínio e um alvo agregado.

### Exemplos (zsh/Linux)
```sh
# Rodar todos os testes (agregado)
make -C test test

# Rodar apenas a suíte de DB
make -C test test-db

# Rodar apenas a suíte de Parser (quando existir)
make -C test test-parser

# (Opcional) Rodar um teste específico, se houver suporte no Makefile
# Ex.: TEST=nome_do_teste conforme exposto pelo runner
make -C test test-one TEST=database_open_succeeds_with_valid_path
```

> Dica: alguns Makefiles criam binários por domínio (ex.: `db_runner`, `parser_runner`). Você pode rodá-los diretamente se preferir: `./test/db_runner`.

---

## Como os mocks funcionam (DB)

No DB, usamos wrapping do linker para interceptar `fopen`:

- `mock.c` implementa:
  - `FILE* __wrap_fopen(const char* path, const char* mode)` — decide se retorna `NULL`, um `FILE` falso ou chama `__real_fopen`.
  - Helpers para configurar o comportamento do mock:
    - `db_mock_fopen_returns_null()`
    - `db_mock_fopen_returns_valid()`
    - `db_mock_fopen_set_custom(FILE* (*impl)(const char*, const char*))`
    - `db_mock_reset()`
- O `Makefile` deve linkar com: `-Wl,--wrap=fopen` (e, se necessário, outras funções).

Exemplo de fluxo:
1. Teste chama `db_mock_fopen_returns_null()`.
2. `__wrap_fopen` passa a retornar `NULL` independentemente de `path/mode`.
3. Função sob teste (ex.: `database_open`) chama `fopen` e recebe `NULL`.
4. Teste valida que o erro foi tratado corretamente.

---

## Notas de implementação (MVP)

- `ASSERT_TRUE(condition)` expande para `test_fail(__FILE__, __LINE__, #condition " is false")` quando `condition` é falsa.
  - Atenção ao espaço em `" is false"` para evitar concatenação indevida no preprocessador.
- `test_fail(...)` (MVP) imprime a mensagem e chama `exit(1)`.
  - Futuro: manter estado global e usar `setjmp/longjmp` para continuar execução após falhas.
- `TEST(nome)` gera uma declaração, um construtor (auto-registro) e a definição da função de teste.
  - Requer GCC/Clang por usar `__attribute__((constructor))`.

---

## Boas práticas

- Resete mocks no início e no fim de cada teste (`*_mock_reset`).
- Não compartilhe mocks entre domínios; deixe cada mock com seu escopo (`static`) e prefixo.
- Remova artefatos temporários criados pelos testes (arquivos, buffers, etc.).
- Evite wraps amplos (ex.: `--wrap=malloc`) sem necessidade; podem impactar todo o binário.
- Não use macros que redefinam funções da libc diretamente (ex.: `#define fopen ...`) — prefira wrapping.

---

## Roadmap (futuro)

Veja `framework/## MVP (Fase 1).md` para o checklist e evolução planejada. Principais itens:
- Continuar executando testes após falhas (estado global + `setjmp/longjmp`).
- Isolamento por processo (fork por teste).
- Fixtures de setup/teardown por teste e por suíte.
- Mocking com expectativas (contagem de chamadas, validação de argumentos).
- Cobertura de código (gcov/lcov) e relatórios (TAP/JUnit).

---

## Troubleshooting

- "undefined reference to `__wrap_fopen`": verifique se o `Makefile` está linkando com `-Wl,--wrap=fopen` no runner da suíte DB.
- Falso loop em `fopen`: não redefina `fopen` via macro; use wrapping de linker.
- Mensagens de assertion sem o código da condição: confirme que `ASSERT_TRUE` usa `#condition " is false"` (com espaço).
- Teste altera estado global e afeta testes seguintes: sempre faça `*_mock_reset()`.

---

## Licença

Uso educacional e pessoal. Adapte livremente às necessidades do seu projeto.

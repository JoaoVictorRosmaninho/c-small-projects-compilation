## MVP (Fase 1)
- [ ] Criar estrutura de diretórios test/framework/
- [ ] Implementar test_framework.h com assertions básicas
- [ ] Implementar test_framework.c com registro e runner
- [ ] Criar mock.h com mock básico de fopen
- [ ] Escrever Makefile para testes
- [ ] Criar test_runner.c
- [ ] Implementar database_open_test.c com 3-5 testes
- [ ] Documentar uso do framework em README_TESTS.md

## Features Futuras (Fase 2+)
- [ ] Continuar executando testes após falhas (setjmp/longjmp)
  - Implementar estado global para rastrear falhas
  - Usar longjmp para retornar ao runner após assertion falhar
  - Permitir múltiplos testes falharem antes de reportar resultado final
- [ ] Isolamento de processos (fork)
- [ ] Setup/Teardown fixtures
- [ ] Mocking avançado com expectativas
- [ ] Cobertura de código (gcov)
- [ ] Relatórios em múltiplos formatos
- [ ] CI/CD integration



test/
├── framework/
│   ├── includes/
│   │   └── test_framework.h
│   └── src/
│       └── test_framework.c
├── db/
│   ├── mock.h            # interface pública de mocks do domínio DB
│   ├── mock.c            # implementação dos mocks de DB
│   ├── database_open_test.c
│   └── ...               # outros testes de DB
├── parser/
│   ├── mock.h            # interface pública de mocks do domínio Parser
│   ├── mock.c            # implementação dos mocks de Parser
│   ├── tokenizer_test.c
│   └── ...               # outros testes de Parser
└── Makefile              # com alvos por domínio
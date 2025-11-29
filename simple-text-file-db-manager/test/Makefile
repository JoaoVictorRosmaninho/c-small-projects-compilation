GREEN         := \e[92m
RED           := \e[91m
YELLOW        := \e[93m
RESET         := \e[0m

CC            := gcc
CFLAGS        := -Wall -Wextra -Werror
GDBFLAGS      := -ggdb
STD			  := -std=c23

SRCDIR        := ../src
INCDIR        := ../includes


# Framework files
FRAMEWORK_SRC := framework/src/test_framework.c
FRAMEWORK_OBJ := $(FRAMEWORK_SRC:.c=.o)


# Codigos de produção que devem ser testados
SRC_FILES     := $(filter-out $(SRCDIR)/main.c, $(wildcard $(SRCDIR)/**/*.c))
SRC_OBJECTS   := $(SRC_FILES:.c=.o)

# Dominios que devem ser testados
DB_SRC_TESTS     := $(wildcard db/*.c)
DB_TEST_OBJECTS  := $(DB_SRC_TESTS:.c=.o)
DB_LDFLAGS       := -Wl,--wrap=fopen # adicione os wraps que forem necessários
# Includes
INCLUDES := -I$(INCDIR) -I./framework/includes -I../libs/libft/includes

# Libft
LIBFT := -L../build/libs -lft

LM    := -lm

# Flags que substituirão a chamadas das funções em tempo de compilação 
LDFLAGS := -Wl,--wrap=fopen  # ← ADICIONAR ESTA LINHA

.PHONY: test test-db test-clean

# Compila e roda todos os testes
test: test_runner
	@echo -e "$(GREEN) Running all tests...$(RESET)"
	@./test_runner || true
	
# Roda apenas testes do módulo db
test-db: test_runner
	@echo -e "$(GREEN)Running database tests...$(RESET)"
	@./test_runner db

# Roda teste específico
test-one: test_runner
	@echo -e "$(GREEN)Running test: $(TEST)$(RESET)"
	@./test_runner $(TEST)

# Compila o runner de testes
test_runner: $(FRAMEWORK_OBJ) $(DB_TEST_OBJECTS) $(SRC_OBJECTS) test_runner.o
	$(CC) $(CFLAGS) $^ $(LIBFT) $(LM) $(LDFLAGS) -o $@

# Compila arquivos objeto
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

test-clean:
	rm -f test_runner $(FRAMEWORK_OBJ) $(DB_TEST_OBJECTS) test_runner.o
	rm -f db/*.o

clean: test-clean
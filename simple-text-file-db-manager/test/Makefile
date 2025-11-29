GREEN             := \e[92m
RED               := \e[91m
YELLOW            := \e[93m
RESET             := \e[0m

CC                := gcc
CFLAGS            := -Wall -Wextra -Werror
GDBFLAGS          := -ggdb
STD			      := -std=c23

SRCDIR            := ../src
INCDIR            := ../includes


# Framework files
SRC_OBJ_DIR       := ../build
FRAMEWORK_OBJ_DIR := ../build/test

FRAMEWORK_SRC     := framework/src/test_framework.c
FRAMEWORK_OBJ     := $(addprefix $(FRAMEWORK_OBJ_DIR)/, $(FRAMEWORK_SRC:.c=.o))
FRAMEWORK_DIR     := $(dir $(FRAMEWORK_OBJ)) 


# Codigos de produção que devem ser testados
SRC_FILES         := $(shell find $(SRCDIR) -name "*.c" -not -name "main.c")
SRC_OBJECTS       := $(patsubst $(SRCDIR)/%.c,$(SRC_OBJ_DIR)/src/%.o,$(SRC_FILES))
SRC_DIR           := $(sort $(dir $(SRC_OBJECTS))) 


# Dominios que devem ser testados
DB_SRC_TESTS      := $(wildcard db/*.c)

DB_TEST_OBJECTS   := $(addprefix $(FRAMEWORK_OBJ_DIR)/,  $(DB_SRC_TESTS:.c=.o))

DB_LDFLAGS        := -Wl,--wrap=fopen # adicione os wraps que forem necessários

DB_DIRS           := $(dir $(DB_TEST_OBJECTS)) 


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

# Compila o runner de testes (usa dependência apenas de objetos; diretórios são pré-requisitos de ordem)
test_runner: $(FRAMEWORK_OBJ) $(DB_TEST_OBJECTS) $(SRC_OBJECTS) test_runner.o
	$(CC) $(CFLAGS) $(filter %.o,$^) $(LIBFT) $(LM) $(LDFLAGS) -o $@

# Compila arquivos objeto (código de produção) - busca fonte em SRCDIR
$(SRC_OBJ_DIR)/src/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(STD) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compila arquivos objeto (framework e testes)
$(FRAMEWORK_OBJ_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(STD) $(CFLAGS) $(INCLUDES) -c $< -o $@


$(FRAMEWORK_OBJ_DIR):
	@echo -e "$(GREEN)Creating Test Dirs...$(RESET)"
	@mkdir -p $(SRC_DIR)
	@mkdir -p $(DB_DIRS)
	@mkdir -p $(FRAMEWORK_DIR)

test-clean:
	@echo "apagando testes..."
	@rm test_runner.o
	@rm test_runner
	@rm -rf $(SRC_OBJ_DIR)/test

clean: test-clean


#include "mock.h"
#include <stdlib.h>

static enum {
    MOCK_DISABLED,      // usa fopen real
    MOCK_RETURN_NULL,   // sempre retorna NULL
    MOCK_RETURN_VALID,  // retorna FILE* fake
    MOCK_CUSTOM         // usa função customizada
} mock_state = MOCK_DISABLED;

// função que irá mockar a função original
static FILE* (*custom_fopen)(const char*, const char*) = NULL; 

static FILE fake_file; // fake file that will be returned

// Declaração da função REAL (o linker vai encontrar)
extern FILE* __real_fopen(const char* path, const char* mode);

// Versão wrapped que intecepta as chamadas
FILE* __wrap_fopen(const char* path, const char* mode) {
    switch (mock_state)
    {
        case MOCK_RETURN_NULL:
            return NULL;
        
        case MOCK_RETURN_VALID:
            return &fake_file;

        case MOCK_CUSTOM:
            return custom_fopen(path, mode);
        
        case MOCK_DISABLED:
        default:
            return __real_fopen(path, mode);
    }
}

void db_mock_fopen_returns_null(void) {
    mock_state = MOCK_RETURN_NULL;
}

void db_mock_fopen_returns_valid(void) {
    mock_state = MOCK_RETURN_VALID;
}

void db_mock_fopen_set_custom(FILE* (*impl)(const char*, const char*)) {
    custom_fopen = impl;
    mock_state   = MOCK_CUSTOM;
}

void db_mock_reset(void) {
    mock_state    = MOCK_DISABLED;
    custom_fopen  = NULL;
}
// mock.h
#ifndef DB_MOCK_H
#   define DB_MOCK_H

#   include <stdio.h>

    void db_mock_fopen_returns_null(void);
    void db_mock_fopen_returns_valid(void);
    void db_mock_fopen_set_custom(FILE* (*custom_impl)(const char*, const char*));
    // reseta o estado
    void db_mock_reset(void);

#endif
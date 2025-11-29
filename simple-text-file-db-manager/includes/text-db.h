#ifndef TEXT_DB
# define TEXT_DB

# include <stdio.h>
# include "libft.h"

#define MAX_DATA 512
#define MAX_ROWS 100

struct Address  {
    int   id;
    int   set;
    char  name[MAX_DATA];
    char  email[MAX_DATA];
};

struct Database {
    struct Address rows[MAX_ROWS];
};

typedef struct {
    FILE *file;
} Connection ;


Connection database_open(char* filename, char* action);


void die(const char* msg);

#endif

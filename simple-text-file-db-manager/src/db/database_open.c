

#include "text-db.h"

Connection database_open(char* filename, char* action) {

    FILE* file = NULL;

    if (( file = fopen(filename, action) ) ) {
        return (Connection) { .file = file };
    }
    
    return  (Connection) { .file = NULL };
}
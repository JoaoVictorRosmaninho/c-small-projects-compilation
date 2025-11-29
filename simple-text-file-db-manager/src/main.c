
#include <stdio.h>
#include "text-db.h"

# define MAX_ROWS 100
# define MAX_DATA 512

int main(int argc, char* argv[]) {

    if ( argc < 3 ) {
        ft_printf("USAGE: textDB <dbfile> <action> [action params]");
    }

    char* file_name = argv[1];
    char  action    = argv[2][0];
    int   id        = 0;

    if ( argc > 3 ) id = ft_atoi(argv[3]);

    if ( id > MAX_ROWS ) {
        ft_printf("There's not that many records.");
    }

    
    switch (action) {
        case 'c':
            database_open(file_name, DB_CREATE);
        break;
        case 'g':
        break;
        case 'd':
        break;
        case 'l':
        break;
    }
    


    return 0;
}

#include "text-db.h"

void    die(const char* message) {
    if ( message ) {
        ft_printf("%s\n", message);
    } else {
        ft_printf("Interruping program");
    }
    exit(1);
}
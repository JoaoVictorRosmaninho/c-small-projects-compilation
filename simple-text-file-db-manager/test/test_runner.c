#include "framework/includes/test_framework.h"

int main(int argc, char* argv[]) {

    if ( argc > 1 ) {
        return test_run_single(argv[1]);
    }

    return test_run_all();
}
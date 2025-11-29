# include "test_framework.h"

static Test tests[MAX_TESTS] = { 0 };
static int  test_count = 0;

void test_fail(const char* file, int line, const char* message) {
    fprintf(stderr,
        RED "✗ Assertion failed" RESET "\n"
        " File: %s:%d\n"
        " Error: %s\n",
        file, line, message);

    /* For while just exit*/
    exit(1);

}

void test_success(const char* file, int line, const char* message) {

    (void) line;
    (void) message;

    fprintf(stderr, "✓ %s", file);
    /* For while just exit*/
}

void test_register(const char* name, void (*test_func)(void)) {
    tests[test_count].name = name;
    tests[test_count].func = test_func;
    test_count++;
}


int test_run_single(char* filename) {
    (void) filename;
    
    return 0;
}

int test_run_all( void ) {
    for ( int i  = 0; i < test_count; i++ ) {
        tests[i].func();
        fprintf(stdout, " - %s\n", tests[i].name);
    }

    return 0;
}
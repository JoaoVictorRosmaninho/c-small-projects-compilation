#ifndef TEST_FRAMEWORK_H
# define TEST_FRAMEWORK_H
# include <stdio.h>
# include <stdlib.h>

// Cores ANSI
# define RED     "\e[91m"
# define RESET   "\e[0m"

# define MAX_TESTS 512

typedef struct {
    const char* name;
    void (*func)(void);
} Test;

/* Function that will be call when a procedure fail */
void test_fail(const char* file, int line, const char* message);

/* Function that will be call when a procedure dont fail */
void test_success(const char* file, int line, const char* message);

/* Function that register a created method in a in-memory data-structure */
void test_register(const char* name, void (*test_func)(void));

int test_run_all( void );

int test_run_single(char* filename);

/* Assertion Macro */
#   define ASSERT_TRUE(condition) \
        do { \
            if ( !(condition) ) \
                test_fail(__FILE__, __LINE__, #condition " is false"); \
            else \
                test_success(__FILE__, __LINE__, #condition " OK"); \
        } while(0);


#   define ASSERT_FALSE(condition) \
        ASSERT_TRUE(!(condition))

#   define ASSERT_NULL(pointer) \
        do { ((ptr) != null)  ? test_fail(__FILE__, __LINE__, #pointer " is not NULL") : (test_success(__FILE__, __LINE__, #pointer " OK")); } while(0)

#   define ASSERT_NOT_NULL(pointer) \
         do { ((ptr) == null)  ? test_fail(__FILE__, __LINE__, #pointer " is not NULL") : (test_success(__FILE__, __LINE__, #pointer " OK")); } while(0)

#   define ASSERT_EQUAL_INT(expected, actual) \
        do { ((expected) != (actual))  ? test_fail(__FILE__, __LINE__, #actual " is not EQUAL to" #expected) : (test_success(__FILE__, __LINE__, #actual " is EQUAL to" #expected)); } while(0)

#   define ASSERT_EQUAL_STR(expected, actual) \
        do { ( strcmp(expected, actual) != 0) ? test_fail(__FILE__, __LINE__, #actual " is not EQUAL to" #expected) : (test_success(__FILE__, __LINE__, #actual " is EQUAL to" #expected)); } while(0)

/* Test Definition Macro
    That macro will expand in a 
        1 => forward declaration
        2 => register function with __attribbute__(constructor) that will call test_register
        3 => beginning of definition

    Create a registration function and call it before the main method starts, ensuring that
    the data structure has information about the tests that should be run.
*/
#   define TEST(test_name) \
        void test_##test_name(void); \
        __attribute__((constructor)) void register_##test_name(void) { \
            test_register(#test_name, test_##test_name); \
        } \
        void test_##test_name(void)
#endif





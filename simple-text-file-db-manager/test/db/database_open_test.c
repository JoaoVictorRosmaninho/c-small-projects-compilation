#include "test_framework.h"
#include "text-db.h"
#include "mock.h"

TEST(database_open_succeeds_with_valid_path) {

    db_mock_reset();

    Connection c = database_open("/tmp/test_db.txt", "w");

    ASSERT_TRUE( c.file != NULL );
    
    //cleanup
    fclose(c.file);
}

TEST(database_open_fails_when_fopen_returns_null) {
    // given:
    db_mock_reset();
    db_mock_fopen_returns_null();

    // when:
    Connection c = database_open("/tmp/test_db.txt", "w");
    
    // then:
    ASSERT_TRUE(c.file == NULL);

    //cleanup
    db_mock_reset();

}

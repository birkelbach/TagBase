#include <stdlib.h>
#include <stdio.h>
#include <tagbase.h>
#include <testing.h>

/* This tests a regression where the whole byte was being sent back
   from tag_read_handle() when only one bit was being read */
int
main(int argc, char *argv[]) {
    int result;
    uint8_t buff;

    tag_db_t *db;
    db = new_tagbase();
    xassert(db != NULL);

    xassert(tag_add(db, "test_bool", TYPE_BOOL, 3, 0x0000, NULL) != NULL);
    tag_handle_t *a, *b, *c;
    a = tag_gethandle(db, "test_bool[0]", 1, &result);
    b = tag_gethandle(db, "test_bool[1]", 1, &result);
    c = tag_gethandle(db, "test_bool[2]", 1, &result);

    buff = 0x05;
    result = tag_write(db, "test_bool", 0, &buff);
    xassert(result == 0);

    tag_read_handle(db, a, &buff);
    TP("buff = 0x%02X", buff);
    xassert(buff == 0x01);

    tag_read_handle(db, b, &buff);
    TP("buff = 0x%02X", buff);
    xassert(buff == 0x00);

    tag_read_handle(db, c, &buff);
    TP("buff = 0x%02X", buff);
    xassert(buff == 0x01);

    exit(0);
}

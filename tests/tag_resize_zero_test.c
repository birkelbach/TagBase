#include <stdlib.h>
#include <stdio.h>
#include <tagbase.h>
#include <testing.h>


int
main(int argc, char *argv[]) {
    uint8_t buff[128];

    tag_db_t *db;
    db = new_tagbase();
    xassert(db != NULL);

    tag_add(db, "booltag", TYPE_BOOL, 13, 0, NULL);
    tag_add(db, "bytetag", TYPE_BYTE, 10, 0, NULL);

    buff[0] = 0xFF;
    buff[1] = 0xFF;

    tag_write(db, "booltag", 0, buff);
    tag_read(db, "booltag", 0, buff);
    xassert(buff[0] == 0xFF);
    xassert(buff[1] == 0x1F);
    printf("0x%02X 0x%02X\n", buff[0], buff[1]);

    tag_add(db, "booltag", TYPE_BOOL, 24, 0, NULL);
    tag_read(db, "booltag", 0, buff);
    xassert(buff[2] == 0x00);

    for(int n=0; n<16; n++) {
        buff[n] = n;
    }

    tag_write(db, "bytetag", 0, buff);
    tag_read(db, "bytetag", 0, buff);

    xassert(buff[9] == 9);

    tag_add(db, "bytetag", TYPE_BYTE, 24, 0, NULL);
    tag_read(db, "bytetag", 0, buff);

    for(int n=10; n<24; n++) {
        xassert(buff[n] == 0);
    }

    exit(0);
}

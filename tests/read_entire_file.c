#include "shared.h"

int main(void)
{
    String_Builder sb = {0};

    if (!nob_write_entire_file("test.txt", "Hello", 5))
        return 1;

    if (!nob_read_entire_file("test.txt", &sb))
        return 1;

    printf("count = %zu, items = \"%.*s\"\n",
           sb.count, (int)sb.count, sb.items);

    if (!nob_read_entire_file("test.txt", &sb))
        return 1;

    printf("count = %zu, items = \"%.*s\"\n",
           sb.count, (int)sb.count, sb.items);

    nob_sb_free(sb);

    return 0;
}

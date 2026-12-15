// $ cc repro.c && ./repro
// But be careful as it creates nested foo-s infinitely
#define NOB_IMPLEMENTATION
#include "../../nob.h"

int main(int argc, char **argv)
{
    if (!mkdir_if_not_exists("foo")) return 1;
    if (!copy_directory_recursively("foo", "foo/foo")) return 1;
    return 0;
}

// cc -o repro repro.c && ./repro
#define NOB_IMPLEMENTATION
#define NOB_EXPERIMENTAL_TRACE_CMD_RUN_FAIL
#include "../../nob.h"

int main(void)
{
    Procs procs = {0};
    Cmd cmd = {0};

    cmd_append(&cmd, "false");
    cmd_run(&cmd);
    nob_log(INFO, "^ Location is printed");

    cmd_append(&cmd, "false");
    if (!cmd_run(&cmd, .async = &procs)) return 1;
    cmd_append(&cmd, "false");
    if (!cmd_run(&cmd, .async = &procs)) return 1;
    procs_flush(&procs);
    nob_log(INFO, "^ No location this time");

    return 0;
}

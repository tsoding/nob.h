# `NOB_EXPERIMENTAL_TRACE_CMD_RUN_FAIL` doesn't work on async tasks

- STATUS: OPEN
- PRIORITY: 100
- TAGS:

See [./repro.c][]

This is because `procs_flush()` does not have any information on where 
corresponding `cmd_run()` was called. The only way to pass this information
is through `Procs` structure. But it's unclear how to do that in a backward
compatible way. Ideally if we didn't care about backward compatibility such
structure should've looked like this:

```c
typedef struct Loc Loc;

typedef struct {
    struct {
        Loc loc;
        Proc proc;
    } *items;
    size_t count;
    size_t capacity;
} Procs_With_Loc;

struct Loc {
    const char *file;
    int line;
};
```

And this is already a second time I'm thinking of introducing some sort of `Loc`
structure. The first time was for `nob_log()` to keep track of the log locations
which also requires lots of backward incompatible changes. See TASK(20261220-011336).

---

One way I see how to maintain backward compatibility is to have a second `.async`-like field
in `Cmd_Opt`:

```c
typedef struct {
    ...
    Procs *async;
    Procs_With_Loc *async_with_loc;
    ...
} Cmd_Opt;
```

In `cmd_run()` we assert that either `.async` or `.async_with_loc` is set, but not both.
Then depending on which one we set we either print the location or do not in all the
relevant places including `procs_flush()`.

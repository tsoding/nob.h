# Logging system should keep track of source code locations

- STATUS: OPEN
- PRIORITY: 100
- TAGS:

Similar problem to TASK(20261220-005902).

This requires modifying signature of `Log_Handler` function and that
breaks all existing code externally and internally.

Maybe similar to TASK(20261220-005902) there should be some sort of
`Log_Handler_With_Loc`:

```c
typedef struct Loc Loc;
typedef void (Log_Handler_With_Loc)(Log_Level level, Loc loc, const char *fmt, va_list args);
struct Loc {
    const char *file;
    int line;
};
```

And depending on which one the user uses we either track the locations or
we do not.

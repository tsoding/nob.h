# Recursive copy bomb

- STATUS: OPEN
- PRIORITY: 100
- TAGS: bug

See [repro.c][1].

When you do the same with `cp(1)` it's fine:

```console
$ mkdir foo
$ cp -rv ./foo ./foo/foo
'./foo' -> './foo/foo'
cp: cannot copy a directory, './foo', into itself, './foo/foo'
```

We should probably do the same.

[1]: ./repro.c

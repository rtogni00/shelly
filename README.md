# Shelly

Basic shell written in C.

# TODOs

- [x] Remove need for full command path
- [ ] Handle command history
- [ ] Handle pipes
- [ ] Handle redirection (`ls > output.txt`)
- [ ] Handle tab completion + history
- [ ] Handle commands that must run in the shell process, not a child (e.g. `cd`)
- [ ] Handle signals
- [ ] Handle background jobs (`&`)

# Notes

This section simply contains a collection of functions/topics that were new to
me and/or had me thinking before understanding them fully.

## `stat` and `access`

`stat()` gets detailed info about a file (metadata). It fills a `struct stat`
with all kinds of useful information. The `struct stat` looks as follows:

```c
struct stat {
    dev_t     st_dev;     // Device ID
    ino_t     st_ino;     // Inode number
    mode_t    st_mode;    // File type and permissions
    nlink_t   st_nlink;   // Number of hard links
    uid_t     st_uid;     // User ID of owner
    gid_t     st_gid;     // Group ID of owner
    dev_t     st_rdev;    // Device ID (if special file)
    off_t     st_size;    // Total size in bytes
    blksize_t st_blksize; // Block size for filesystem I/O
    blkcnt_t  st_blocks;  // Number of 512B blocks allocated
    time_t    st_atime;   // Last access time
    time_t    st_mtime;   // Last modification time
    time_t    st_ctime;   // Last status change time
}
```

`stat(path_buffer, &file_path) == 0` checks if the file exists at that path.
`access(path_buffer, X_OK) == 0` cheks whether the file is executable by the
current user. Note that we could simply use `stat` as follows:

```c
if (stat(path_buffer, &file_path) == 0 &&
    (file_path.st_mode & S_IXUSR)) {
    // Do something
}
```

## Memory mgmt

Note that `char *get_file_path(char *file_name)` has a contract: it returns
a newly allocated string that the caller must free. Therefore, in case of an
absolute path, we still allocate new memory through `strdup` in order to offer
a consistent API. Not doing so would result in the caller not knowing when to
free and when not to.

## Empty command

Upon pressing ENTER, `array[0]` is `NULL` because there are no tokens. Passing
it to `get_file_path()` would then cause a segfault. Hence the need for a 
check before the function call.

## Cleanup

Sticking to the DRY principle, I used a single resource collection point. In
order to be able to use it extensively, I initialized the arrays to `NULL`
(since `free(NULL)` is safe).

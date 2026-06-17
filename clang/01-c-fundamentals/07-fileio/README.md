# Module 1.07: File I/O

## C# Bridge

In C#, file I/O goes through `FileStream`, `BinaryReader`, `StreamReader`, `File.ReadAllBytes()`, etc. You call `Close()` or use `using` to ensure cleanup. Exceptions like `FileNotFoundException` propagate cleanly.

C uses `FILE *` — an opaque pointer to a struct representing an open file. You open with `fopen()`, close with `fclose()`. No `using` — you must remember to close. No exceptions — you check return values.

`fread()` and `fwrite()` are the binary workhorses. `fseek()` positions the file cursor. `ftell()` reports the current position.

## Theory

### Opening and Closing Files

```c
FILE *fp = fopen("file.txt", "r");
if (fp == NULL) {
    perror("fopen");
    return 1;
}
// ... read/write ...
fclose(fp);
```

`fopen` returns `NULL` on failure. `perror("message")` prints `"message: "` followed by the system error description to stderr.

### File Modes

| Mode | Meaning | Creates? | Truncates? | Position |
|------|---------|----------|------------|----------|
| `"r"` | Read text | No | No | Start |
| `"w"` | Write text | Yes | Yes | Start |
| `"a"` | Append text | Yes | No | End |
| `"rb"` | Read binary | No | No | Start |
| `"wb"` | Write binary | Yes | Yes | Start |
| `"ab"` | Append binary | Yes | No | End |
| `"r+"` | Read/Write | No | No | Start |
| `"w+"` | Read/Write | Yes | Yes | Start |
| `"a+"` | Read/Append | Yes | No | End |

### Reading and Writing

**Binary I/O:**

```c
size_t fread(void *ptr, size_t size, size_t nmemb, FILE *stream);
size_t fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream);
```

Returns number of items read/written. Check against `nmemb` to detect short reads.

```c
char buf[1024];
size_t n = fread(buf, 1, sizeof(buf), fp);
// n = bytes actually read (less than sizeof(buf) at EOF)
```

**Formatted I/O:**

```c
fprintf(fp, "x = %d\n", x);
fscanf(fp, "%d", &x);
```

### Seeking and Position

```c
fseek(fp, offset, whence);  // 0 on success
long pos = ftell(fp);       // current position (or -1 on error)
rewind(fp);                  // reset to beginning
```

`whence` values:
- `SEEK_SET` — from beginning of file
- `SEEK_CUR` — from current position
- `SEEK_END` — from end of file

Get file size:
```c
fseek(fp, 0, SEEK_END);
long size = ftell(fp);
rewind(fp);
```

### Error Handling

```c
if (ferror(fp)) {
    printf("Error reading file\n");
    clearerr(fp);
}

if (feof(fp)) {
    printf("End of file reached\n");
}
```

### Text vs Binary Mode

On Unix, there's no difference — `\n` is `\n`. On Windows, text mode translates `\r\n` ↔ `\n`. For binary data, always use `"rb"`/`"wb"` to avoid corruption.

### Buffering

By default, `FILE *` is buffered. Control with:

```c
setvbuf(fp, NULL, _IONBF, 0);   // unbuffered
setvbuf(fp, buf, _IOLBF, size); // line-buffered (text)
setvbuf(fp, buf, _IOFBF, size); // fully buffered
```

## Exercises

### Exercise 1: Hex Dump

Write a program that:
1. Opens a file (path from command-line argument) in binary mode
2. Reads 16 bytes at a time
3. Prints the byte offset (hex), 16 hex bytes, and ASCII representation (printable chars only; others as `.`)

```
00000000  48 65 6c 6c 6f 20 57 6f 72 6c 64 0a 00 00 00 00  |Hello World.....|
```

### Exercise 2: Add ASCII Column

The ASCII column shows printable characters (0x20–0x7E) as-is; non-printable bytes as `.`.

### Exercise 3: Handle Errors

If the file doesn't exist, print an error and exit with code 1. If `fread` fails, print an error. Always close the file.

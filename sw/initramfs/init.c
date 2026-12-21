/* Minimal nommu init for RISC-V 32 -- static PIE, no libc.
 *
 * For the MySoft RV32IMA soft-core SoC (own Verilog RTL): nommu Linux in
 * M-mode, 32 MiB RAM @ 0x80000000, 16550 UART @ 0x10000000, single hart.
 *
 * Build (rv32ima -- NO 'c', our CPU has no compressed extension):
 *   riscv32-linux-musl-gcc -nostdlib -nostartfiles -fpie -mcmodel=medany \
 *       -fno-plt -static -Wl,-pie -Wl,--no-dynamic-linker \
 *       -Os -fno-stack-protector -fno-builtin \
 *       -march=rv32ima -mabi=ilp32 -o init init.c -e _start
 *
 * The kernel runs this in U-mode (MPP=U via mret); `ecall` is cause 8 ->
 * syscall.  MMIO is unrestricted (the CPU implements no PMP), so we can poke
 * the 16550 and the simulator control register directly.
 *
 * Shell commands (all builtins -- there is no other binary in the image):
 *   echo pwd cd ls cat head tail grep find wc whoami
 *   mkdir rm cp mv touch  +  uname info amo help exit
 *
 * struct utsname MUST have 6 fields (incl. domainname): the kernel's uname()
 * writes all 6; a 5-field struct corrupts the stack.
 */

/* ------------------------------------------------------------------ */
/* syscall plumbing (RISC-V: a7 = nr, a0..a5 = args; -errno on error) */
/* ------------------------------------------------------------------ */

static inline long my_syscall6(long n, long a0, long a1, long a2,
                               long a3, long a4) {
    register long _a7 __asm__("a7") = n;
    register long _r0 __asm__("a0") = a0;
    register long _r1 __asm__("a1") = a1;
    register long _r2 __asm__("a2") = a2;
    register long _r3 __asm__("a3") = a3;
    register long _r4 __asm__("a4") = a4;
    __asm__ volatile(
        "ecall"
        : "+r"(_r0)
        : "r"(_r1), "r"(_r2), "r"(_r3), "r"(_r4), "r"(_a7)
        : "memory", "t0", "t1", "t2", "t3", "t4", "t5", "t6"
    );
    return _r0;
}

static inline __attribute__((always_inline)) long
my_syscall(long n, long a0, long a1, long a2) {
    return my_syscall6(n, a0, a1, a2, 0, 0);
}

/* syscall numbers (RISC-V uses the asm-generic table) */
#define __NR_exit       93
#define __NR_getcwd     17
#define __NR_mkdirat    34
#define __NR_unlinkat   35
#define __NR_renameat2  276  /* renameat(38) is NOT wired on RISC-V */
#define __NR_mount      40
#define __NR_chdir      49
#define __NR_openat     56
#define __NR_close      57
#define __NR_getdents64 61
#define __NR_lseek      62
#define __NR_read       63
#define __NR_write      64
#define __NR_uname      160
#define __NR_getuid     174
#define __NR_sysinfo    179

/* errno values (asm-generic) */
#define EPERM   1
#define ENOENT  2
#define EINTR   4
#define EIO     5
#define EBADF   9
#define ENOMEM  12
#define EACCES  13
#define EBUSY   16
#define EEXIST  17
#define ENODEV  19
#define ENOTDIR 20
#define EISDIR  21
#define EINVAL  22
#define EFBIG   27
#define ENAMETOOLONG 36
#define ENOTEMPTY 39
#define ELOOP      40

/* open flags / at_* constants (asm-generic fcntl.h) */
#define O_RDONLY    00000000
#define O_WRONLY    00000001
#define O_RDWR      00000002
#define O_CREAT     00000100
#define O_EXCL      00000200
#define O_TRUNC     00001000
#define O_APPEND    00002000
#define O_DIRECTORY 02000000
#define AT_FDCWD    (-100)
#define AT_REMOVEDIR 0x200
#define SEEK_SET 0
#define SEEK_END 2

/* directory-entry types (linux/fs_types.h) */
#define DT_UNKNOWN 0
#define DT_DIR     4
#define DT_REG     8

struct utsname {
    char sysname[65];
    char nodename[65];
    char release[65];
    char version[65];
    char machine[65];
    char domainname[65]; /* MUST include -- kernel writes all 6 fields */
};

struct sysinfo {
    long uptime;
    unsigned long loads[3];
    unsigned long totalram;
    unsigned long freeram;
    unsigned long sharedram;
    unsigned long bufferram;
    unsigned long totalswap;
    unsigned long freeswap;
    unsigned short procs;
    unsigned short pad;
    unsigned long totalhigh;
    unsigned long freehigh;
    unsigned int mem_unit;
    char _f[8]; /* padding */
};

/* matches include/linux/dirent.h -- layout is ABI, do not reorder */
struct linux_dirent64 {
    unsigned long long d_ino;
    long long          d_off;
    unsigned short     d_reclen;
    unsigned char      d_type;
    char               d_name[1];
};

/* ------------------------------------------------------------------ */
/* tiny libc replacements                                              */
/* ------------------------------------------------------------------ */

static int my_strlen(const char *s) { int n = 0; while (s[n]) n++; return n; }

static int my_strcmp(const char *a, const char *b) {
    while (*a && *a == *b) { a++; b++; }
    return (unsigned char)*a - (unsigned char)*b;
}

/* bounded copy: at most cap-1 chars + NUL */
static void my_strcpy(char *dst, const char *src, int cap) {
    int i = 0;
    if (cap <= 0) return;
    for (; i < cap - 1 && src[i]; i++) dst[i] = src[i];
    dst[i] = 0;
}

static char my_tolower(char c) {
    return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c;
}

static void write_all(int fd, const char *b, long n) {
    while (n > 0) {
        long w = my_syscall(__NR_write, fd, (long)b, n);
        if (w > 0) { b += w; n -= w; }
        else if (w != -EINTR) return;
    }
}

static void my_puts(const char *s) { write_all(1, s, my_strlen(s)); }

static void my_putc(char c) { write_all(1, &c, 1); }

static void my_putnum(unsigned long v) {
    char buf[12];
    int i = 11;
    buf[i] = 0;
    if (v == 0) { my_puts("0"); return; }
    do { buf[--i] = '0' + (v % 10); v /= 10; } while (v);
    my_puts(buf + i);
}

static void my_puthex(unsigned long v) {
    char buf[12];
    int i;
    buf[0] = '0'; buf[1] = 'x';
    for (i = 0; i < 8; i++)
        buf[2+i] = "0123456789abcdef"[(v >> (28 - i*4)) & 0xf];
    buf[10] = 0;
    my_puts(buf);
}

static void chomp(char *s) {
    int n = my_strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) s[--n] = 0;
}

static void err_name(long r) {
    switch (-r) {
    case EPERM:   my_puts("Operation not permitted"); break;
    case ENOENT:  my_puts("No such file or directory"); break;
    case EINTR:   my_puts("Interrupted system call"); break;
    case EIO:     my_puts("Input/output error"); break;
    case EBADF:   my_puts("Bad file descriptor"); break;
    case ENOMEM:  my_puts("Out of memory"); break;
    case EACCES:  my_puts("Permission denied"); break;
    case EBUSY:   my_puts("Device or resource busy"); break;
    case EEXIST:  my_puts("File exists"); break;
    case ENODEV:  my_puts("No such device"); break;
    case ENOTDIR: my_puts("Not a directory"); break;
    case EISDIR:  my_puts("Is a directory"); break;
    case EINVAL:  my_puts("Invalid argument"); break;
    case EFBIG:   my_puts("File too large"); break;
    case ENAMETOOLONG: my_puts("File name too long"); break;
    case ENOTEMPTY:    my_puts("Directory not empty"); break;
    case ELOOP:        my_puts("Too many levels of symbolic links"); break;
    default: my_puts("Error "); my_putnum((unsigned long)(-r)); break;
    }
}

/* r must be a negative errno (raw syscall failure) */
static void syserr(const char *cmd, const char *what, long r) {
    my_puts(cmd); my_puts(": '"); my_puts(what); my_puts("': ");
    err_name(r);
    my_puts("\n");
}

/* ------------------------------------------------------------------ */
/* syscall wrappers                                                    */
/* ------------------------------------------------------------------ */

static long sys_open(const char *path, int flags, int mode) {
    return my_syscall6(__NR_openat, AT_FDCWD, (long)path, flags, mode, 0);
}
static long sys_close(int fd)            { return my_syscall(__NR_close, fd, 0, 0); }
static long sys_read(int fd, void *b, long n)  { return my_syscall(__NR_read, fd, (long)b, n); }
static long sys_lseek(int fd, long off, int w) { return my_syscall(__NR_lseek, fd, off, w); }
static long sys_getdents(int fd, void *b, long n) { return my_syscall(__NR_getdents64, fd, (long)b, n); }
static long sys_getcwd(char *b, long n)  { return my_syscall(__NR_getcwd, (long)b, n, 0); }
static long sys_chdir(const char *p)     { return my_syscall(__NR_chdir, (long)p, 0, 0); }
static long sys_mkdir(const char *p, int m) { return my_syscall6(__NR_mkdirat, AT_FDCWD, (long)p, m, 0, 0); }
static long sys_unlink(const char *p)    { return my_syscall6(__NR_unlinkat, AT_FDCWD, (long)p, 0, 0, 0); }
static long sys_rmdir(const char *p)     { return my_syscall6(__NR_unlinkat, AT_FDCWD, (long)p, AT_REMOVEDIR, 0, 0); }
static long sys_rename(const char *o, const char *n) {
    /* renameat2(old_dirfd, old, new_dirfd, new, flags=0) == plain rename */
    return my_syscall6(__NR_renameat2, AT_FDCWD, (long)o, AT_FDCWD, (long)n, 0);
}
static long sys_getuid(void)             { return my_syscall(__NR_getuid, 0, 0, 0); }
static long sys_mount_proc(void) {
    return my_syscall6(__NR_mount, (long)"proc", (long)"/proc", (long)"proc", 0, 0);
}

/* ------------------------------------------------------------------ */
/* shared buffers (static: keeps stack frames tiny; ~300 KB of BSS is */
/* nothing against the ~28 MB of free RAM)                            */
/* ------------------------------------------------------------------ */

static unsigned char dent_buf[8192] __attribute__((aligned(8)));
static char file_buf[256 * 1024];
static char io_buf[4096];
static char head_acc[1024];
static char cwd_buf[512];

#define WALK_DEPTH 24
static char walk_path[WALK_DEPTH][256];

/* Read an entire file into buf (at most cap bytes).  Returns length or a
 * negative errno.  *trunc is set when the file was larger than cap.  Works
 * on /proc files too (they report size 0; we simply read until EOF). */
static long read_whole(const char *path, char *buf, long cap, int *trunc) {
    long fd = sys_open(path, O_RDONLY, 0);
    long total = 0, n;
    *trunc = 0;
    if (fd < 0) return fd;
    for (;;) {
        if (total > cap) break;              /* read one past cap to detect */
        n = sys_read(fd, buf + total, (cap + 1) - total);
        if (n < 0) {
            if (-n == EINTR) continue;
            sys_close(fd);
            return n;
        }
        if (n == 0) break;
        total += n;
    }
    sys_close(fd);
    if (total > cap) { *trunc = 1; total = cap; }
    return total;
}

/* Read the LAST up-to-cap bytes of a file (for tail on big files).
 * *partial is set when the first byte in buf is mid-line. */
static long read_tail_bytes(const char *path, char *buf, long cap, int *partial) {
    long fd = sys_open(path, O_RDONLY, 0);
    long size, start, total = 0, n;
    *partial = 0;
    if (fd < 0) return fd;
    size = sys_lseek(fd, 0, SEEK_END);
    if (size < 0) { sys_close(fd); return size; }
    start = (size > cap) ? size - cap : 0;
    if (start > 0) *partial = 1;
    if (sys_lseek(fd, start, SEEK_SET) < 0) { sys_close(fd); return -EIO; }
    while (total < cap) {
        n = sys_read(fd, buf + total, cap - total);
        if (n < 0) {
            if (-n == EINTR) continue;
            sys_close(fd);
            return n;
        }
        if (n == 0) break;
        total += n;
    }
    sys_close(fd);
    return total;
}

/* simple glob with '*' and '?' only (for find -name) */
static int glob_match(const char *p, const char *s) {
    for (;;) {
        if (*p == '*') {
            while (*p == '*') p++;
            if (*p == 0) return 1;
            while (*s) {
                if (glob_match(p, s)) return 1;
                s++;
            }
            return 0;
        }
        if (*p == 0) return *s == 0;
        if (*s == 0) return 0;
        if (*p != '?' && *p != *s) return 0;
        p++; s++;
    }
}

static int is_dir_path(const char *p) {
    long fd = sys_open(p, O_RDONLY | O_DIRECTORY, 0);
    if (fd >= 0) { sys_close(fd); return 1; }
    return 0;
}

/* dst = dir [+ '/'] + name ; returns 0 if it would not fit */
static int build_child(char *dst, int cap, const char *dir, const char *name) {
    int dlen = my_strlen(dir), nlen = my_strlen(name);
    int slash = (dlen > 0 && dir[dlen - 1] != '/') ? 1 : 0;
    int i;
    if (dlen + slash + nlen + 1 > cap) return 0;
    for (i = 0; i < dlen; i++) dst[i] = dir[i];
    if (slash) dst[dlen++] = '/';
    for (i = 0; i < nlen; i++) dst[dlen + i] = name[i];
    dst[dlen + nlen] = 0;
    return 1;
}

/* ------------------------------------------------------------------ */
/* file utilities used by several commands                             */
/* ------------------------------------------------------------------ */

static long do_cat_one(const char *path) {
    long fd = sys_open(path, O_RDONLY, 0), n;
    if (fd < 0) { syserr("cat", path, fd); return fd; }
    for (;;) {
        n = sys_read(fd, io_buf, sizeof io_buf);
        if (n < 0) {
            if (-n == EINTR) continue;
            syserr("cat", path, n);
            break;
        }
        if (n == 0) break;
        write_all(1, io_buf, n);
    }
    sys_close(fd);
    return 0;
}

/* print "==> name <==" header when streaming several files */
static void file_header(const char *name, int multi) {
    if (multi) { my_puts("==> "); my_puts(name); my_puts(" <==\n"); }
}

/* ------------------------------------------------------------------ */
/* commands                                                            */
/* ------------------------------------------------------------------ */

static void cmd_echo(int argc, char **argv) {
    int i, start = 1, nonl = 0;
    if (argc > 1 && my_strcmp(argv[1], "-n") == 0) { nonl = 1; start = 2; }
    for (i = start; i < argc; i++) {
        if (i > start) my_putc(' ');
        my_puts(argv[i]);
    }
    if (!nonl) my_putc('\n');
}

static void cmd_pwd(int argc, char **argv) {
    long r = sys_getcwd(cwd_buf, sizeof cwd_buf);
    if (r > 0) { my_puts(cwd_buf); my_putc('\n'); }
    else syserr("pwd", ".", r);
}

static void cmd_cd(int argc, char **argv) {
    const char *dir = (argc > 1) ? argv[1] : "/";
    long r = sys_chdir(dir);
    if (r < 0) syserr("cd", dir, r);
}

#define LS_MAXENT 512
static char ls_name[LS_MAXENT][48];
static unsigned char ls_type[LS_MAXENT];

static void ls_one(const char *path, int all) {
    long fd = sys_open(path, O_RDONLY, 0);
    long n, off;
    int cnt = 0, first = 1, i, j;

    if (fd < 0) { syserr("ls", path, fd); return; }
    for (;;) {
        n = sys_getdents(fd, dent_buf, sizeof dent_buf);
        if (n < 0) {
            if (-n == EINTR) continue;
            if (first && (-n == ENOTDIR || -n == EINVAL)) {
                my_puts(path); my_putc('\n');   /* ls of a plain file */
            } else {
                syserr("ls", path, n);
            }
            break;
        }
        first = 0;
        if (n == 0) break;
        for (off = 0; off < n; ) {
            struct linux_dirent64 *de = (struct linux_dirent64 *)(dent_buf + off);
            const char *name = de->d_name;
            if (!all && (my_strcmp(name, ".") == 0 || my_strcmp(name, "..") == 0))
                goto next;
            if (cnt < LS_MAXENT) {
                my_strcpy(ls_name[cnt], name, sizeof ls_name[0]);
                ls_type[cnt] = de->d_type;
                cnt++;
            }
next:
            off += de->d_reclen;
        }
    }
    sys_close(fd);

    /* insertion sort by name (deterministic output) */
    for (i = 1; i < cnt; i++) {
        char tn[sizeof ls_name[0]];
        unsigned char tt;
        my_strcpy(tn, ls_name[i], sizeof ls_name[0]);
        tt = ls_type[i];
        for (j = i - 1; j >= 0 && my_strcmp(ls_name[j], tn) > 0; j--) {
            my_strcpy(ls_name[j+1], ls_name[j], sizeof ls_name[0]);
            ls_type[j+1] = ls_type[j];
        }
        my_strcpy(ls_name[j+1], tn, sizeof ls_name[0]);
        ls_type[j+1] = tt;
    }

    for (i = 0; i < cnt; i++) {
        my_puts(ls_name[i]);
        if (ls_type[i] == DT_DIR) my_putc('/');
        my_putc('\n');
    }
    if (cnt >= LS_MAXENT) my_puts("(entry limit reached)\n");
}

static void cmd_ls(int argc, char **argv) {
    int all = 0, i, k;
    char *paths[8];
    int np = 0;
    for (i = 1; i < argc; i++) {
        if (my_strcmp(argv[i], "-a") == 0) all = 1;
        else if (np < 8) paths[np++] = argv[i];
        else { my_puts("ls: too many operands\n"); return; }
    }
    if (np == 0) { paths[np++] = (char *)"."; }
    for (k = 0; k < np; k++) {
        if (np > 1) { my_puts(paths[k]); my_puts(":\n"); }
        ls_one(paths[k], all);
    }
}

static void cmd_cat(int argc, char **argv) {
    int i;
    if (argc < 2) { my_puts("usage: cat file...\n"); return; }
    for (i = 1; i < argc; i++) do_cat_one(argv[i]);
}

static void cmd_head(int argc, char **argv) {
    long want = 10;
    int i = 1, k, multi;
    char *files[8];
    int nf = 0;

    while (i < argc && my_strcmp(argv[i], "-n") == 0) {
        if (i + 1 >= argc) { my_puts("head: -n needs an argument\n"); return; }
        want = 0;
        for (k = 0; argv[i+1][k]; k++) {
            if (argv[i+1][k] < '0' || argv[i+1][k] > '9') {
                my_puts("head: bad number\n"); return;
            }
            want = want * 10 + (argv[i+1][k] - '0');
        }
        i += 2;
    }
    while (i < argc && nf < 8) files[nf++] = argv[i++];
    if (nf == 0) { my_puts("usage: head [-n N] file...\n"); return; }
    multi = (nf > 1);

    for (k = 0; k < nf; k++) {
        long fd = sys_open(files[k], O_RDONLY, 0), n, cnt = 0;
        long acclen = 0, ci;
        int done = 0;
        file_header(files[k], multi);
        if (fd < 0) { syserr("head", files[k], fd); continue; }
        for (;;) {
            n = sys_read(fd, io_buf, sizeof io_buf);
            if (n < 0) {
                if (-n == EINTR) continue;
                syserr("head", files[k], n);
                break;
            }
            if (n == 0) break;
            for (ci = 0; ci < n; ci++) {
                char c = io_buf[ci];
                if (c == '\n') {
                    if (cnt < want) {
                        write_all(1, head_acc, acclen);
                        my_putc('\n');
                    }
                    cnt++; acclen = 0;
                    if (cnt >= want) { done = 1; break; }
                } else if (acclen < (long)sizeof head_acc - 1) {
                    head_acc[acclen++] = c;
                }
            }
            if (done) break;
        }
        if (!done && cnt < want && acclen > 0) {   /* final line w/o newline */
            write_all(1, head_acc, acclen);
            my_putc('\n');
        }
        sys_close(fd);
    }
}

static void cmd_tail(int argc, char **argv) {
    long want = 10;
    int i = 1, k, multi;
    char *files[8];
    int nf = 0;

    while (i < argc && my_strcmp(argv[i], "-n") == 0) {
        if (i + 1 >= argc) { my_puts("tail: -n needs an argument\n"); return; }
        want = 0;
        for (k = 0; argv[i+1][k]; k++) {
            if (argv[i+1][k] < '0' || argv[i+1][k] > '9') {
                my_puts("tail: bad number\n"); return;
            }
            want = want * 10 + (argv[i+1][k] - '0');
        }
        i += 2;
    }
    while (i < argc && nf < 8) files[nf++] = argv[i++];
    if (nf == 0) { my_puts("usage: tail [-n N] file...\n"); return; }
    multi = (nf > 1);

    for (k = 0; k < nf; k++) {
        int partial = 0, trunc = 0;
        char *p;
        long len, rem, lines = 0, idx = 0, skip, i2 = 0;
        file_header(files[k], multi);
        len = read_tail_bytes(files[k], file_buf, sizeof file_buf, &partial);
        if (len < 0) { syserr("tail", files[k], len); continue; }
        trunc = (len == (long)sizeof file_buf) && partial;
        if (trunc) my_puts("(file larger than buffer -- showing its end)\n");

        p = file_buf; rem = len;
        if (partial) {                    /* drop the incomplete first line */
            long j;
            int found = 0;
            for (j = 0; j < len; j++)
                if (file_buf[j] == '\n') { p = file_buf + j + 1; rem = len - j - 1; found = 1; break; }
            if (!found) { p = file_buf; rem = len; }  /* one huge line */
        }
        for (i2 = 0; i2 < rem; i2++)
            if (p[i2] == '\n') lines++;
        if (rem > 0 && p[rem-1] != '\n') lines++;

        skip = (lines > want) ? lines - want : 0;
        i2 = 0;
        while (i2 < rem) {
            char *nl = 0;
            long j, lend;
            for (j = i2; j < rem; j++)
                if (p[j] == '\n') { nl = p + j; break; }
            lend = nl ? (nl - p) + 1 : rem;
            if (idx >= skip) write_all(1, p + i2, lend - i2);
            idx++;
            if (!nl) break;
            i2 = nl - p + 1;
        }
    }
}

static int line_contains(const char *hay, long hlen, const char *needle, int ic) {
    long nlen = my_strlen(needle), i, j;
    if (nlen == 0) return 1;
    if (hlen < nlen) return 0;
    for (i = 0; i + nlen <= hlen; i++) {
        int ok = 1;
        for (j = 0; j < nlen; j++) {
            char a = hay[i+j], b = needle[j];
            if (ic) { a = my_tolower(a); b = my_tolower(b); }
            if (a != b) { ok = 0; break; }
        }
        if (ok) return 1;
    }
    return 0;
}

static void cmd_grep(int argc, char **argv) {
    int ic = 0, ln = 0, i = 1, k;
    const char *pat;
    char *files[8];
    int nf = 0;

    while (i < argc && argv[i][0] == '-') {
        if (my_strcmp(argv[i], "-i") == 0) ic = 1;
        else if (my_strcmp(argv[i], "-n") == 0) ln = 1;
        else { my_puts("grep: unknown option (supported: -i -n)\n"); return; }
        i++;
    }
    if (i >= argc) { my_puts("usage: grep [-i] [-n] pattern file...\n"); return; }
    pat = argv[i++];
    while (i < argc && nf < 8) files[nf++] = argv[i++];
    if (nf == 0) { my_puts("usage: grep [-i] [-n] pattern file...\n"); return; }

    for (k = 0; k < nf; k++) {
        int trunc = 0;
        long len, lineno = 0, i2 = 0;
        char *p;
        len = read_whole(files[k], file_buf, (long)sizeof file_buf - 1, &trunc);
        if (len < 0) { syserr("grep", files[k], len); continue; }
        if (trunc) my_puts("(file larger than 256 KB -- searching only the first part)\n");
        p = file_buf;
        while (i2 <= len) {
            char *nl = 0;
            long j, lend, linelen;
            for (j = i2; j < len; j++)
                if (file_buf[j] == '\n') { nl = file_buf + j; break; }
            lend = nl ? (nl - file_buf) : len;
            linelen = lend - i2;
            lineno++;
            if (line_contains(p + i2, linelen, pat, ic)) {
                if (nf > 1) { my_puts(files[k]); my_putc(':'); }
                if (ln) { my_putnum((unsigned long)lineno); my_putc(':'); }
                write_all(1, p + i2, linelen);
                my_putc('\n');
            }
            if (!nl) break;
            i2 = (nl - file_buf) + 1;
            if (i2 > len) break;
        }
    }
}

static void find_rec(const char *dir, int depth, const char *pat, int use_pat) {
    long fd, n, off;
    if (depth >= WALK_DEPTH) {
        my_puts("find: directory depth limit reached\n");
        return;
    }
    fd = sys_open(dir, O_RDONLY | O_DIRECTORY, 0);
    if (fd < 0) { syserr("find", dir, fd); return; }
    for (;;) {
        n = sys_getdents(fd, dent_buf, sizeof dent_buf);
        if (n < 0) {
            if (-n == EINTR) continue;
            syserr("find", dir, n);
            break;
        }
        if (n == 0) break;
        for (off = 0; off < n; ) {
            struct linux_dirent64 *de = (struct linux_dirent64 *)(dent_buf + off);
            const char *name = de->d_name;
            if (my_strcmp(name, ".") != 0 && my_strcmp(name, "..") != 0) {
                if (build_child(walk_path[depth], (int)sizeof walk_path[0],
                                dir, name)) {
                    if (!use_pat || glob_match(pat, name)) {
                        my_puts(walk_path[depth]);
                        my_putc('\n');
                    }
                    if (de->d_type == DT_DIR ||
                        (de->d_type == DT_UNKNOWN &&
                         is_dir_path(walk_path[depth])))
                        find_rec(walk_path[depth], depth + 1, pat, use_pat);
                }
            }
            off += de->d_reclen;
        }
    }
    sys_close(fd);
}

static void cmd_find(int argc, char **argv) {
    const char *pat = 0;
    int use_pat = 0, i, k;
    char *paths[8];
    int np = 0;
    for (i = 1; i < argc; i++) {
        if (my_strcmp(argv[i], "-name") == 0 && i + 1 < argc) {
            pat = argv[++i];
            use_pat = 1;
        } else if (np < 8) {
            paths[np++] = argv[i];
        } else { my_puts("find: too many operands\n"); return; }
    }
    if (np == 0) { paths[np++] = (char *)"."; }
    for (k = 0; k < np; k++)
        find_rec(paths[k], 0, pat, use_pat);
}

static void cmd_wc(int argc, char **argv) {
    int i, k;
    char *files[8];
    int nf = 0;
    for (i = 1; i < argc && nf < 8; i++) files[nf++] = argv[i];
    if (nf == 0) { my_puts("usage: wc file...\n"); return; }
    for (k = 0; k < nf; k++) {
        long fd = sys_open(files[k], O_RDONLY, 0), n;
        unsigned long bytes = 0, lines = 0, words = 0;
        int inword = 0;
        long ci;
        if (fd < 0) { syserr("wc", files[k], fd); continue; }
        for (;;) {
            n = sys_read(fd, io_buf, sizeof io_buf);
            if (n < 0) {
                if (-n == EINTR) continue;
                syserr("wc", files[k], n);
                break;
            }
            if (n == 0) break;
            for (ci = 0; ci < n; ci++) {
                char c = io_buf[ci];
                bytes++;
                if (c == '\n') lines++;
                if (c == ' ' || c == '\t' || c == '\n' || c == '\r' ||
                    c == 0x0b || c == 0x0c) {
                    inword = 0;
                } else if (!inword) {
                    inword = 1;
                    words++;
                }
            }
        }
        sys_close(fd);
        my_putnum(lines); my_putc(' ');
        my_putnum(words); my_putc(' ');
        my_putnum(bytes); my_putc(' ');
        my_puts(files[k]); my_putc('\n');
    }
}

static void cmd_whoami(int argc, char **argv) {
    long uid = sys_getuid();
    if (uid == 0) my_puts("root\n");
    else { my_puts("uid="); my_putnum((unsigned long)uid); my_putc('\n'); }
}

static void cmd_mkdir(int argc, char **argv) {
    int i;
    if (argc < 2) { my_puts("usage: mkdir dir...\n"); return; }
    for (i = 1; i < argc; i++) {
        long r = sys_mkdir(argv[i], 0755);
        if (r < 0) syserr("mkdir", argv[i], r);
    }
}

static void rm_rec(const char *dir, int depth) {
    long fd, n, off, r;
    if (depth >= WALK_DEPTH) {
        my_puts("rm: directory depth limit reached\n");
        return;
    }
    fd = sys_open(dir, O_RDONLY | O_DIRECTORY, 0);
    if (fd < 0) { syserr("rm", dir, fd); return; }
    for (;;) {
        n = sys_getdents(fd, dent_buf, sizeof dent_buf);
        if (n < 0) {
            if (-n == EINTR) continue;
            syserr("rm", dir, n);
            break;
        }
        if (n == 0) break;
        for (off = 0; off < n; ) {
            struct linux_dirent64 *de = (struct linux_dirent64 *)(dent_buf + off);
            const char *name = de->d_name;
            if (my_strcmp(name, ".") != 0 && my_strcmp(name, "..") != 0) {
                if (build_child(walk_path[depth], (int)sizeof walk_path[0],
                                dir, name)) {
                    if (de->d_type == DT_DIR ||
                        (de->d_type == DT_UNKNOWN &&
                         is_dir_path(walk_path[depth])))
                        rm_rec(walk_path[depth], depth + 1);
                    else {
                        r = sys_unlink(walk_path[depth]);
                        if (r < 0) syserr("rm", walk_path[depth], r);
                    }
                }
            }
            off += de->d_reclen;
        }
    }
    sys_close(fd);
    r = sys_rmdir(dir);
    if (r < 0) syserr("rm", dir, r);
}

static void cmd_rm(int argc, char **argv) {
    int rec = 0, i = 1, k;
    char *paths[8];
    int np = 0;
    while (i < argc) {
        if (my_strcmp(argv[i], "-r") == 0 || my_strcmp(argv[i], "-R") == 0)
            rec = 1;
        else if (np < 8)
            paths[np++] = argv[i];
        else { my_puts("rm: too many operands\n"); return; }
        i++;
    }
    if (np == 0) { my_puts("usage: rm [-r] path...\n"); return; }
    for (k = 0; k < np; k++) {
        if (rec) {
            rm_rec(paths[k], 0);
        } else {
            long r = sys_unlink(paths[k]);
            if (r < 0) {
                if (-r == EISDIR || -r == EPERM || -r == EINVAL) {
                    long r2 = sys_rmdir(paths[k]);
                    if (r2 < 0) syserr("rm", paths[k], r2);
                } else {
                    syserr("rm", paths[k], r);
                }
            }
        }
    }
}

static void cmd_cp(int argc, char **argv) {
    long sfd, dfd, n;
    if (argc != 3) { my_puts("usage: cp src dst\n"); return; }
    sfd = sys_open(argv[1], O_RDONLY, 0);
    if (sfd < 0) { syserr("cp", argv[1], sfd); return; }
    dfd = sys_open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dfd < 0) { sys_close((int)sfd); syserr("cp", argv[2], dfd); return; }
    for (;;) {
        n = sys_read((int)sfd, io_buf, sizeof io_buf);
        if (n < 0) {
            if (-n == EINTR) continue;
            syserr("cp", argv[1], n);
            break;
        }
        if (n == 0) break;
        write_all((int)dfd, io_buf, n);
    }
    sys_close((int)sfd);
    sys_close((int)dfd);
}

static void cmd_mv(int argc, char **argv) {
    long r;
    if (argc != 3) { my_puts("usage: mv old new\n"); return; }
    r = sys_rename(argv[1], argv[2]);
    if (r < 0) syserr("mv", argv[1], r);
}

static void cmd_touch(int argc, char **argv) {
    int i;
    if (argc < 2) { my_puts("usage: touch file...\n"); return; }
    for (i = 1; i < argc; i++) {
        long fd = sys_open(argv[i], O_WRONLY | O_CREAT, 0644);
        if (fd < 0) syserr("touch", argv[i], fd);
        else sys_close((int)fd);
    }
}

/* ---- system commands (pre-existing) ---- */

static void cmd_uname(int argc, char **argv) {
    struct utsname u;
    if (my_syscall(__NR_uname, (long)&u, 0, 0) == 0) {
        my_puts(u.sysname); my_puts(" ");
        my_puts(u.nodename); my_puts(" ");
        my_puts(u.release); my_puts(" ");
        my_puts(u.version); my_puts(" ");
        my_puts(u.machine); my_puts("\n");
    }
}

static void cmd_info(int argc, char **argv) {
    struct sysinfo si;
    if (my_syscall(__NR_sysinfo, (long)&si, 0, 0) == 0) {
        unsigned long unit = si.mem_unit ? si.mem_unit : 1;
        my_puts("Uptime:    "); my_putnum(si.uptime); my_puts(" s\n");
        my_puts("Total RAM: "); my_putnum((si.totalram * unit) >> 10); my_puts(" KB\n");
        my_puts("Free RAM:  "); my_putnum((si.freeram * unit) >> 10); my_puts(" KB\n");
        my_puts("Processes: "); my_putnum(si.procs); my_puts("\n");
    }
}

/* Exercise the A extension (LR/SC/AMO) from userspace -- proves the CPU's
 * atomic datapath works end-to-end under Linux. */
static void cmd_amo(int argc, char **argv) {
    volatile int val __attribute__((aligned(4)));
    int result, tmp;
    int pass = 0, fail = 0;

    my_puts("=== AMO test (A ext) ===\n");

    val = 100;
    __asm__ volatile("amoadd.w %0, %1, (%2)"
        : "=r"(result) : "r"(50), "r"(&val) : "memory");
    my_puts("amoadd.w: old="); my_puthex(result);
    my_puts(" new="); my_puthex(val); my_puts("\n");
    if (result == 100 && val == 150) { my_puts("  [PASS]\n"); pass++; }
    else { my_puts("  [FAIL]\n"); fail++; }

    val = 0xDEAD;
    __asm__ volatile("amoswap.w %0, %1, (%2)"
        : "=r"(result) : "r"(0xBEEF), "r"(&val) : "memory");
    my_puts("amoswap.w: old="); my_puthex(result);
    my_puts(" new="); my_puthex(val); my_puts("\n");
    if (result == 0xDEAD && val == 0xBEEF) { my_puts("  [PASS]\n"); pass++; }
    else { my_puts("  [FAIL]\n"); fail++; }

    val = 0xF0;
    __asm__ volatile("amoor.w %0, %1, (%2)"
        : "=r"(result) : "r"(0x0F), "r"(&val) : "memory");
    my_puts("amoor.w: old="); my_puthex(result);
    my_puts(" new="); my_puthex(val); my_puts("\n");
    if (result == 0xF0 && val == 0xFF) { my_puts("  [PASS]\n"); pass++; }
    else { my_puts("  [FAIL]\n"); fail++; }

    val = 0xFF;
    __asm__ volatile("amoand.w %0, %1, (%2)"
        : "=r"(result) : "r"(0x0F), "r"(&val) : "memory");
    my_puts("amoand.w: old="); my_puthex(result);
    my_puts(" new="); my_puthex(val); my_puts("\n");
    if (result == 0xFF && val == 0x0F) { my_puts("  [PASS]\n"); pass++; }
    else { my_puts("  [FAIL]\n"); fail++; }

    my_puts("\n=== LR/SC tests ===\n");

    val = 42;
    __asm__ volatile(
        "lr.w %0, (%2)\n"
        "sc.w %1, %3, (%2)\n"
        : "=&r"(result), "=&r"(tmp)
        : "r"(&val), "r"(99)
        : "memory");
    my_puts("basic lr/sc: lr="); my_puthex(result);
    my_puts(" sc="); my_puthex(tmp);
    my_puts(" mem="); my_puthex(val); my_puts(" (expect 0x2a/0x0/0x63)\n");
    if (result == 42 && tmp == 0 && val == 99) { my_puts("  [PASS]\n"); pass++; }
    else { my_puts("  [FAIL]\n"); fail++; }

    /* intervening store must break the reservation -> sc fails (rd != 0) */
    val = 42;
    __asm__ volatile(
        "lr.w %0, (%2)\n"
        "sw   %3, 0(%2)\n"
        "sc.w %1, %4, (%2)\n"
        : "=&r"(result), "=&r"(tmp)
        : "r"(&val), "r"(55), "r"(99)
        : "memory");
    my_puts("broken resv: lr="); my_puthex(result);
    my_puts(" sc="); my_puthex(tmp);
    my_puts(" mem="); my_puthex(val); my_puts(" (expect sc!=0, mem=0x37)\n");
    if (result == 42 && tmp != 0 && val == 55) { my_puts("  [PASS]\n"); pass++; }
    else { my_puts("  [FAIL]\n"); fail++; }

    my_puts("\nResult: ");
    my_putnum(pass); my_puts("/"); my_putnum(pass + fail);
    my_puts(pass + fail == pass ? " ALL PASSED\n" : " SOME FAILED\n");
}

static void cmd_help(int argc, char **argv) {
    my_puts("File commands:\n");
    my_puts("  echo [args...]              print arguments\n");
    my_puts("  pwd                         print working directory\n");
    my_puts("  cd [dir]                    change directory (no arg -> /)\n");
    my_puts("  ls [-a] [path...]           list directory (sorted)\n");
    my_puts("  cat file...                 print file contents\n");
    my_puts("  head [-n N] file...         first N lines (default 10)\n");
    my_puts("  tail [-n N] file...         last N lines (default 10)\n");
    my_puts("  grep [-i] [-n] pat file...  search fixed string (-i ignore case,\n");
    my_puts("                               -n line numbers; not a regex)\n");
    my_puts("  find [path...] [-name pat]  recursive list (* and ? in pat)\n");
    my_puts("  wc file...                  lines words bytes\n");
    my_puts("  whoami                      print user name\n");
    my_puts("  mkdir dir...                create directories\n");
    my_puts("  rm [-r] path...             remove (-r: recursive)\n");
    my_puts("  cp src dst                  copy a file\n");
    my_puts("  mv old new                  rename/move\n");
    my_puts("  touch file...               create empty files\n");
    my_puts("System commands:\n");
    my_puts("  uname                       kernel info\n");
    my_puts("  info                        memory & uptime\n");
    my_puts("  amo                         test AMO/LR/SC instructions\n");
    my_puts("  help                        this message\n");
    my_puts("  exit                        halt system\n");
    my_puts("(shell splits on spaces; no quoting/pipes/globs)\n");
}

/* ------------------------------------------------------------------ */
/* command dispatch                                                    */
/* ------------------------------------------------------------------ */

/* Dispatch is a plain if/else chain of string-literal comparisons (run_cmd
 * below) -- NOT a table of {name, fn} pointers.  Reason: this is a static
 * PIE and the kernel's binfmt_elf does not apply R_RISCV_RELATIVE
 * relocations, so any stored absolute pointer (a table entry) would keep
 * its link-time value and dereference to garbage.  String literals and
 * static globals are referenced PC-relative, which is position-independent
 * and needs no relocations, so they work at any load bias. */

#define MAXARGV 24
#define LINEBUF 256

static int split_args(char *line, char **argv) {
    int argc = 0;
    char *p = line;
    while (*p && argc < MAXARGV - 1) {
        while (*p == ' ' || *p == '\t') *p++ = 0;
        if (!*p) break;
        argv[argc++] = p;
        while (*p && *p != ' ' && *p != '\t') p++;
    }
    argv[argc] = 0;
    return argc;
}

/* returns 1 to quit the shell */
static int run_cmd(char *line) {
    char *argv[MAXARGV];
    int argc = split_args(line, argv);
    if (argc == 0) return 0;
    if (!my_strcmp(argv[0], "exit"))   return 1;
    if (!my_strcmp(argv[0], "echo"))   { cmd_echo(argc, argv);   return 0; }
    if (!my_strcmp(argv[0], "pwd"))    { cmd_pwd(argc, argv);    return 0; }
    if (!my_strcmp(argv[0], "cd"))     { cmd_cd(argc, argv);     return 0; }
    if (!my_strcmp(argv[0], "ls"))     { cmd_ls(argc, argv);     return 0; }
    if (!my_strcmp(argv[0], "cat"))    { cmd_cat(argc, argv);    return 0; }
    if (!my_strcmp(argv[0], "head"))   { cmd_head(argc, argv);   return 0; }
    if (!my_strcmp(argv[0], "tail"))   { cmd_tail(argc, argv);   return 0; }
    if (!my_strcmp(argv[0], "grep"))   { cmd_grep(argc, argv);   return 0; }
    if (!my_strcmp(argv[0], "find"))   { cmd_find(argc, argv);   return 0; }
    if (!my_strcmp(argv[0], "wc"))     { cmd_wc(argc, argv);     return 0; }
    if (!my_strcmp(argv[0], "whoami")) { cmd_whoami(argc, argv); return 0; }
    if (!my_strcmp(argv[0], "mkdir"))  { cmd_mkdir(argc, argv);  return 0; }
    if (!my_strcmp(argv[0], "rm"))     { cmd_rm(argc, argv);     return 0; }
    if (!my_strcmp(argv[0], "cp"))     { cmd_cp(argc, argv);     return 0; }
    if (!my_strcmp(argv[0], "mv"))     { cmd_mv(argc, argv);     return 0; }
    if (!my_strcmp(argv[0], "touch"))  { cmd_touch(argc, argv);  return 0; }
    if (!my_strcmp(argv[0], "uname"))  { cmd_uname(argc, argv);  return 0; }
    if (!my_strcmp(argv[0], "info"))   { cmd_info(argc, argv);   return 0; }
    if (!my_strcmp(argv[0], "amo"))    { cmd_amo(argc, argv);    return 0; }
    if (!my_strcmp(argv[0], "help"))   { cmd_help(argc, argv);   return 0; }
    my_puts("unknown: ");
    my_puts(argv[0]);
    my_puts("\n");
    return 0;
}

/* ------------------------------------------------------------------------
 * Direct 16550 access from userspace (no PMP on this CPU, so U-mode can do
 * MMIO).  Bypasses the kernel tty path -- used for a tiny "we started" proof
 * and for the (guaranteed-flushed) halt message before poking SIMCTL.
 *
 *   LSR @ 0x10000005:  bit5 THRE (hold reg empty), bit6 TEMT (tx empty)
 *   THR @ 0x10000000
 * ---------------------------------------------------------------------- */
#define UART_LSR (*(volatile unsigned char *)0x10000005)
#define UART_THR (*(volatile unsigned char *)0x10000000)
#define SIMCTL   (*(volatile unsigned int *)0x40000000)

static inline void __attribute__((always_inline)) diag_putc(char c)
{
    while (!(UART_LSR & (1u << 5)))   /* wait THRE */
        ;
    UART_THR = (unsigned char)c;
}

static void diag_puts(const char *s) { while (*s) diag_putc(*s++); }

static void diag_flush(void) { while (!(UART_LSR & (1u << 6))) ; }  /* wait TEMT */

void _start(void) __attribute__((section(".text.init")));
void _start(void) {
    char buf[LINEBUF];
    long n;

    diag_putc('!');   /* direct-UART proof we reached userspace */

    sys_mount_proc();   /* ignore failure: /proc may be absent */

    my_puts("\n");
    my_puts("========================================\n");
    my_puts(" MySoft RV32IMA nommu Linux -- shell    \n");
    my_puts("========================================\n");
    cmd_uname(0, 0);
    cmd_info(0, 0);
    my_puts("\nType 'help' for commands.\n\n");

    for (;;) {
        my_puts("mysoft# ");
        n = my_syscall(__NR_read, 0, (long)buf, LINEBUF - 1);
        if (n <= 0) break;
        buf[n] = 0;
        chomp(buf);
        if (run_cmd(buf)) break;
    }

    /* Halt: flush a direct-UART message, then poke SIMCTL so the Verilator
     * testbench exits cleanly (code 0) instead of the kernel panicking on
     * "init died". */
    diag_puts("\nHalting.\n");
    diag_flush();
    SIMCTL = 0x55555555;
    for (;;) ;
}
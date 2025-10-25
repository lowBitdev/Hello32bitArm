// hello.c
// Build on 32-bit ARM (Android) with CxxDroid's gcc/clang.
// Uses direct syscalls: write(fd=1, buf, len) and exit(status).

const char msg[] = "Hello, world\n";

int main(void) {
    int len = (int)(sizeof(msg) - 1); // exclude terminating NUL

    /* write(1, msg, len) via inline asm syscall */
    __asm__ volatile (
        "mov r0, %0\n"    /* fd = 1 (stdout) */
        "mov r1, %1\n"    /* buf = address of msg */
        "mov r2, %2\n"    /* len = length */
        "mov r7, %3\n"    /* syscall number: __NR_write (ARM) */
        "svc 0\n"
        :
        : "r"(1), "r"(msg), "r"(len), "r"(4)
        : "r0", "r1", "r2", "r7", "memory"
    );

    /* exit(0) via inline asm syscall */
    __asm__ volatile (
        "mov r0, %0\n"    /* status = 0 */
        "mov r7, %1\n"    /* syscall number: __NR_exit (ARM) */
        "svc 0\n"
        :
        : "r"(0), "r"(1)
        : "r0", "r7"
    );

    /* unreachable, but keep a return for C semantics */
    return 0;
}
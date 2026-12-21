// Torture test: force the compiler to emit every RV32C instruction class.
// Compile: riscv32-linux-musl-gcc -march=rv32imac -mabi=ilp32 -O2 -c gen_c.c
// Then objdump -d to collect ground-truth 16-bit encodings.
unsigned int g[64];
int arr[64] __attribute__((aligned(4)));

__attribute__((noinline)) int f_add(int a, int b)  { return a + b; }
__attribute__((noinline)) int f_sub(int a, int b)  { return a - b; }
__attribute__((noinline)) int f_and(int a, int b)  { return a & b; }
__attribute__((noinline)) int f_or (int a, int b)  { return a | b; }
__attribute__((noinline)) int f_xor(int a, int b)  { return a ^ b; }
__attribute__((noinline)) int f_sll(int a)         { return a << 3; }
__attribute__((noinline)) unsigned f_srl(int a)    { return (unsigned)a >> 3; }
__attribute__((noinline)) int f_sra(int a)         { return a >> 3; }
__attribute__((noinline)) int f_andi(int a)        { return a & 0x1f; }
__attribute__((noinline)) int f_li(int a)          { return a + 12345; }
__attribute__((noinline)) int f_lw(int p)          { return *(int*)(p + 32); }
__attribute__((noinline)) void f_sw(int p, int v)  { *(int*)(p + 36) = v; }
__attribute__((noinline)) int f_lwsp(int p)        { return *(int*)(p + 8); }
__attribute__((noinline)) void f_swsp(int p, int v){ *(int*)(p + 12) = v; }
__attribute__((noinline)) int f_eq(int a, int b)   { return a == b; }
__attribute__((noinline)) int f_ne(int a, int b)   { return a != b; }
__attribute__((noinline)) int f_jmp(int a)         { if (a > 100) a += 1; else a += 2; if (a > 50) a += 4; return a; }
__attribute__((noinline)) int f_call(int (*fp)(int,int), int a, int b) { return fp(a, b); }
__attribute__((noinline)) int f_ret(int a)         { return a + 1; }
__attribute__((noinline)) int f_frames(int a,int b,int c,int d,int e,int f2,int g,int h)
{ int v1=a+1,v2=b+2,v3=c+3,v4=d+4,v5=e+5,v6=f2+6,v7=g+7,v8=h+8; return v1+v2+v3+v4+v5+v6+v7+v8; }
__attribute__((noinline)) unsigned f_mul(unsigned a, unsigned b) { return a * b; }
__attribute__((noinline)) int f_div(int a, int b)  { return a / b; }
__attribute__((noinline)) int f_rem(int a, int b)  { return a % b; }
__attribute__((noinline)) unsigned f_divu(unsigned a, unsigned b) { return a / b; }

unsigned amo_test(unsigned *p, unsigned v)
{
    unsigned old;
    __asm__ volatile("amoadd.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    __asm__ volatile("amoxor.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    __asm__ volatile("amoswap.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    __asm__ volatile("amoand.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    __asm__ volatile("amoor.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    __asm__ volatile("amomin.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    __asm__ volatile("amominu.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    __asm__ volatile("amomax.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    __asm__ volatile("amomaxu.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    __asm__ volatile("lr.w %0, (%1)" : "=r"(old) : "r"(p) : "memory");
    __asm__ volatile("sc.w %0, %1, (%2)" : "=r"(old) : "r"(v), "r"(p) : "memory");
    return old;
}

int main(void)
{
    g[0]=f_add(1,2); g[1]=f_sub(3,4); g[2]=f_and(5,6); g[3]=f_or(1,2);
    g[4]=f_xor(3,4); g[5]=f_sll(5); g[6]=f_srl(6); g[7]=f_sra(7);
    g[8]=f_andi(8); g[9]=f_li(9); g[10]=f_lw(arr); f_sw(arr,42);
    g[11]=f_lwsp(arr); f_swsp(arr,7); g[12]=f_eq(1,1); g[13]=f_ne(1,2);
    g[14]=f_jmp(200); g[15]=f_call(f_add,5,6); g[16]=f_ret(3);
    g[17]=f_frames(1,2,3,4,5,6,7,8); g[18]=f_mul(3,5);
    g[19]=f_div(20,3); g[20]=f_rem(20,3); g[21]=f_divu(20u,3u);
    g[22]=amo_test(arr, 99);
    return 0;
}
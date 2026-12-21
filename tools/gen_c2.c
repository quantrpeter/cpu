// Force emission of every RV32C instruction class for ground-truth encoding extraction.
unsigned arr[128] __attribute__((aligned(4)));
volatile int sink;

// c.addi4spn + c.lw/c.sw (Q0, sp-relative stack frame)
__attribute__((noinline)) int f_stack(int a){ int t[8]; t[0]=a; t[1]=a+1; t[2]=a+2; t[3]=a+3;
    int s = t[0]+t[1]+t[2]+t[3]; sink=s; return s; }
// c.lwsp / c.swsp
__attribute__((noinline)) int f_lwsp(int a){ int t[16]; t[0]=a; int x=t[4]; int y=t[8]; sink=x+y; return x+y; }
// c.lui (large constant)
__attribute__((noinline)) int f_lui(void){ int x = 0x12345; sink=x; return x; }
// c.addi16sp (positive/negative)
__attribute__((noinline)) int f_sp(int a){ int t[4]; t[0]=a; sink=t[0]; return t[0]; }
// c.j (unconditional)
__attribute__((noinline)) int f_j(int a){ if(a>5){ a+=1; } else { a+=2; } sink=a; return a; }
// c.jal (call) - normal function call already uses jalr; force direct call
__attribute__((noinline)) int callee(int a){ return a*2; }
__attribute__((noinline)) int f_jal(int a){ return callee(a); }
// c.jalr / c.jr (indirect)
__attribute__((noinline)) int f_ind(int (*fp)(int), int a){ return fp(a); }
// c.beqz / c.bnez
__attribute__((noinline)) int f_bz(int a){ int r=0; if(a==0) r=1; if(a!=0) r+=2; sink=r; return r; }
// c.li / c.addi / c.mv / c.add / c.and / c.or / c.xor / c.sub
__attribute__((noinline)) int f_arith(int a,int b){ int c=a+b; int d=a-b; int e=a&b; int f=a|b; int g=a^b;
    sink=c+d+e+f+g; return c; }
// c.slli/c.srli/c.srai/c.andi
__attribute__((noinline)) int f_shift(int a){ int c=a<<2; unsigned d=(unsigned)a>>2; int e=a>>2; int f=a&7;
    sink=c+d+e+f; return c; }
// c.nop hint (addi16sp x0)
__attribute__((noinline)) int f_nop(void){ asm volatile("nop"); sink=1; return 1; }

int main(void){
    sink=f_stack(3); sink=f_lwsp(4); sink=f_lui(); sink=f_sp(5);
    sink=f_j(6); sink=f_jal(7); sink=f_ind(callee,8); sink=f_bz(9);
    sink=f_arith(10,11); sink=f_shift(12); sink=f_nop();
    return 0;
}
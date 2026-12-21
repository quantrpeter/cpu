#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){
    char *p = malloc(64);
    strcpy(p, "hello world test of static libc linking");
    printf("%s\n", p);
    printf("len=%zu sum=%d\n", strlen(p), (int)p[0]+(int)p[1]);
    int a=1234567, b=890; printf("mul=%d div=%d rem=%d\n", a*b, a/b, a%b);
    free(p);
    return 0;
}

// @basics: a ternary needs its else part (doesn't compile)
#include <stdio.h>
#include <stdlib.h>

int main(){
    int i=9;
    (i==9)?printf("yes\n");

    return 0;
}

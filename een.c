// @strings: sizeof on string literals, and token lengths found with strchr
/* playing around with string literals */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STR "eenie,meenie,miney"

int main(int argc, char *argv[])
{
    const char *my_array[] = {"eenie","meenie","miney"};
    const char s[] = "eeniemeenieminey";
    // char s2[] = "eenie,
    //              meenie,miney";
    char s2[] = STR;

    printf("Res_1: %zu\n", sizeof(my_array));
    printf("Res_1: %zu\n", sizeof(s));

    char *t=NULL;
    char *told=(char*)s2;
    while(1) {
        t=strchr(told, ',');
        if(t==NULL)
            break;
        printf("slen=%u\n", (unsigned)(t-told)); 
        t++;
        told=t;
    }

    return 0;
}

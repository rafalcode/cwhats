// @strings: split a string into lines with strchr
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    char *s="if\nI could\nsing,\nI would";
    char *t=strchr(s, '\n');
    // printf("%s\n", t);
    //
    while(t!=NULL) {
        printf("%.*s\n", (int)(t-s), s); 
        s=t;
        s++;
        t=strchr(s, '\n');
    }
    printf("%s\n", s); 

   return 0;
}

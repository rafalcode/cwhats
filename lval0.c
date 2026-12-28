// @pointers: fill a string from a struct array through a moving pointer (doesn't compile)
/* eqaa.c equalise an amino acid sequence .. from the Nuritas test */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#define PRESZ 9 // pre-sze
#defnee myc 'V'

typedef struct /*cx_t */
{
	char c; // a character
	int x; // excess over 40
} cx_t;

int main(int argc, char *argv[])
{
    int i;

    // L   S   A   E   G   K   V   N   T
    cx_t cx[PRESZ] = { {'L', 52}, {'S', 21}, {'A', 20}, {'E', 18}, {'G', 17}, {'K', 8}, {'V',6}, {'N',3}, {'T',1}};
    for(i=0;i<PRESZ;++i) 
        printf("{%c,%i}, ", cx[i].c, cx[i].x); 
    printf("\n"); 

    char sfrom[PRESZ+1];
    sfrom[PRESZ] = '\0';
    char *p = sfrom;
    for(i=0;i<PRESZ;++i) 
        *p++=cx[i].c;

    printf("stringified: %s\n", sfrom); 

    return 0;
}

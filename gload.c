// @files: load one integer column of a table with getline and sscanf
/* get line LOAD table data */
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define GBUF 4
#define CONDREALLOC(x, b, c, a, t); \
    if((x)>=((b)-1)) { \
        (b) += (c); \
        (a)=realloc((a), (b)*sizeof(t)); \
        for(i=((b)-(c));i<(b);++i) \
            (a)[i].num = 0; \
    }

typedef struct  /* tast_t table struct type */
{
    int num;
}  tast_t;

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("one arg please: the file with the table data).\n"); 
        exit(EXIT_FAILURE);
    }

    FILE *fin=fopen(argv[1], "r");

    /*OK, let's turn our attention to reading the file */
    size_t len = 0;
    ssize_t nread=0;
    int i, j;

    int tbuf=GBUF;

    tast_t *taarr=malloc(tbuf*sizeof(tast_t));

    int asz=0;
    char *tline=NULL;

    while ((nread = getline(&tline, &len, fin)) != -1) {
        CONDREALLOC(asz, tbuf, GBUF, taarr, tast_t);
        // header (or any line without a number in 3rd column) is skipped
        if(sscanf(tline, "%*s %*s %i %*s", &taarr[asz].num) == 1)
            asz++;
    }

    for(i=0;i<asz;++i) 
        printf("%i ", taarr[i].num); 
    printf("\n"); 

    free(taarr);
    free(tline);
    fclose(fin);
    exit(EXIT_SUCCESS);
}

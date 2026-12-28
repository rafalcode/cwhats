// @files: read the third column of a table into a growable struct array, skipping the header
/* gtlint.c: Get Table Line INTeger:
 * populates an integer array from the thord column of a tbale -like file */
#include <stdio.h>
#include <stdlib.h>

#define GBUF 4
#define CONDREALLOC(x, b, c, a, t); \
    if((x)>=((b)-1)) { \
        (b) += (c); \
        (a)=realloc((a), (b)*sizeof(t)); \
    }

typedef struct  /* tast_t table struct type */
{
    int num;
}  tast_t;

int main( int argc, char *argv[] )
{
    if (argc != 2) {
        printf("one arg please: the file with the table data).\n"); 
        exit(EXIT_FAILURE);
    }
    int i;
    FILE *fin=fopen(argv[1], "r");

    /* so what we get here is a FILE ppoint, right? WHat;s that? It's a file descriptor
       and to pull text out of it we use fets which relies on a text buffer? */
    char *line = NULL;
    size_t len = 0;
    ssize_t nread;

    // first line special
    if((nread = getline(&line, &len, fin)) != -1)
        printf("First line read OK, but ignored as it's the headers.\n"); 
    else 
        printf("Problem reading first (header) line.\n"); 

    int k=0;
    int tbuf=GBUF;
    tast_t *taarr=malloc(tbuf*sizeof(tast_t*));

    while ((nread = getline(&line, &len, fin)) != -1) {
        CONDREALLOC(k, tbuf, GBUF, taarr, tast_t);
        sscanf(line, "%*s %*s %i %*s", &taarr[k].num);
        k++;
    }

    for(i=0;i<k;++i) 
        printf("%i ", taarr[i].num); 
    printf("\n"); 

    free(line);
    free(taarr);
    fclose(fin);

    return 0;
}

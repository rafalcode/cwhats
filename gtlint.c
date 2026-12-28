// @files: read the third column of a table into a fixed int array, skipping the header
/* gtlint.c: Get Table Line INTeger:
 * populates an integer array from the thord column of a tbale -like file */
#include <stdio.h>
#include <stdlib.h>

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
    int *num=calloc(10, sizeof(int));

    while ((nread = getline(&line, &len, fin)) != -1) {
        // printf("Retrieved line of length %zu:\n", nread);
        // fwrite(line, nread, 1, stdout);
        // printf("%s", line); // no \n because newline in file also gets copy to buffer
        sscanf(line, "%*s %*s %i %*s", num+k);
        k++;
    }

    for(i=0;i<10;++i) 
        printf("%i ", num[i]); 
    printf("\n"); 

    free(line);
    free(num);
    fclose(fin);

    return 0;
}

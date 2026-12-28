// @time: print a file's modification time with ctime, localtime and strftime
/* Takes an input file and uses it's time stamp for some time ops */
#include<stdlib.h>
#include<stdio.h>
#include<time.h>
#include<sys/stat.h>

#define THROWAWAYMEMSZ 128

int main (int argc, char *argv[])
{
    if(argc!=2) {
        printf("give a filename\n");
        exit(EXIT_FAILURE);
    }

    struct stat ifsta;
    if(stat(argv[1], &ifsta) == -1) {
        fprintf(stderr,"Can't stat the input file %s", argv[1]);
        exit(EXIT_FAILURE);
    }

    // So ifsta.st_mtime is a timespec, and to print it out we need time() from time.h
    printf("%s\n", ctime(&ifsta.st_mtime));

    // now you may think that's fine now, I've printed a data out as a string
    // (although you may want a different string.)
    // But the truth is that ctime is old and infleixble
    // so the following is recommended treatment of this st_mtime component.

    struct tm *t0 = localtime(&ifsta.st_mtime); // breaks down st_mtime
    if(t0 == NULL) {
        perror("localtime");
        exit(EXIT_FAILURE);
    }

    // Create a buffer to hold the formatted time string
    char t0str[THROWAWAYMEMSZ];
    if (strftime(t0str, THROWAWAYMEMSZ, "%a %d %b %Y %H:%M:%S", t0) == 0) {
        // by the way strftime null-terminates.
        fprintf(stderr, "strftime returned 0");
        exit(EXIT_FAILURE);
    }

    printf("%s\n", t0str);

    /* The process is a bit convoluted alright, you need a timespec to start off with,
     * you apply localtime to it (by pointer) and you use strftime() to load it onto 
     * strings with your desired spec */

    return 0;
}

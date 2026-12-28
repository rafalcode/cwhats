// @numbers: C has no ** operator (doesn't compile)
/* just checking strncpy to a un-malloced site */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int x=10;
    printf("%i\n", x**3);

   return 0;
}

// @numbers: round a float to 3 decimals, and how printf shows it
/* exercises in precision */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc, char *argv[])
{
    float f=M_PI;
    printf("f, prec 10=%4.8f\n", f); 
    printf("With print at 4.8f prec:\n"); 
    printf("f, prec 3=%4.8f\n", round(1000.*f)/1000.); 
    printf("With print at f prec:\n"); 
    printf("f, prec 3=%f\n", round(1000.*f)/1000.); 
    printf("iso freef spec will not cut out zeros.\n"); 

    return 0;
}

// @random: grow a vector of random values from a seed size, multiplier and reducing factor
// seev stands for SEEd Vector
// a way to seed a vecotr from an initial value
// want to use for perturbing normal distros
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.1416
#endif

#define RANGE_MIN 0.0      // Minimum range of random values
#define RANGE_MAX 1.0      // Maximum range of random values

double standard_normal()
{
    return sqrt(-2.0 * log(rand() / (double)RAND_MAX)) * cos(2.0 * M_PI * rand() / (double)RAND_MAX);
}

double random_double()
{
    return RANGE_MIN + (RANGE_MAX - RANGE_MIN) * ((double) rand() / RAND_MAX);
}

int main(int argc, char *argv[])
{
    /* argument accounting: remember argc, the number of arguments, _includes_ the executable */
    if(argc!=5) {
        printf("Usage:\n");
        printf("       Arg1 is size of vector\n");
        printf("       Arg2 is first valuee of vector\n");
        printf("       Arg3 is multiplier\n");
        printf("       Arg4 is influence-reducer (multiplied by negative index-power of ten). \n");
        exit(EXIT_FAILURE);
    }

    int sz = atoi(argv[1]);
    int fv = atoi(argv[2]);
    int mult= atoi(argv[3]);
    double redf = atof(argv[4]);
    int i, j;

    int *v=calloc(sz, sizeof(int)); // cumulatively multiplied 
    v[0] = fv;
    for(i=1;i<sz;++i) 
        v[i] = pow(mult, i)*v[i-1];

    for(i=1;i<sz;++i) 
        printf("%i ", v[i]);
    printf("\n"); 

    int *cmv=calloc(sz, sizeof(int)); // cumulatively multiplied 

    printf("Program summary: A vector of size %i will be created, first value being %i, and multiplied by %i\n", sz, fv, mult);
    printf("though brought to the power of its index (as growth factor) and added to itself.\n"); 

    cmv[0] = fv;
    for(i=1;i<sz;++i) 
        cmv[i] = cmv[i-1] + pow(mult, i)*cmv[i-1];

    printf("cmv: "); 
    for(i=0;i<sz;++i) 
        printf("%i ", cmv[i]);
    printf("\n"); 

    for(i=1;i<sz;++i) 
        printf("Each of %i multiplied by %i totals %i plus themselves gives %i.\n", cmv[i-1], (int)pow(mult,i), cmv[i]-cmv[i-1], cmv[i]);
    printf("\n"); 

    double *rv=malloc(cmv[sz-1]*sizeof(double));
    for(j=0;j<cmv[0];++j) 
        rv[j]=random_double(); // first set of variates go un touched, pob best for them to be draws from uniform distro.

    double redp; // reducing part
    for(i=1;i<sz;++i) {
        redp=redf * pow(10, -(i-1)); // so that 4th arg can actually look like a reducing factor.
        printf("%2.4f\n", redp); 
        for(j=cmv[i-1];j<cmv[i];++j) 
            rv[j]=redp * standard_normal();
    }

    for(i=0;i<cmv[0];++i) 
        printf("%i:%2.4f ", i, rv[i]); 
    printf("\n"); 
    for(i=1;i<sz;++i) {
        for(j=cmv[i-1];j<cmv[i];++j) 
            printf("%i: %2.4f ", j, rv[j]); 
        printf("\n"); 
    }

    double *trv=malloc(cmv[sz-1]*sizeof(double)); // true random vector
    for(i=1;i<sz;++i) 
        printf("foreach %i do %i times\n", cmv[i-1], (cmv[i]-cmv[i-1])/cmv[i-1]);
    printf("\n"); 

    // for(j=0;j<sz;++j) 
    //     for(i=0;i<cmv[j],i++)
    //    (cmv[i]-cmv[1-1])/cmv[i-1]);
    // printf("\n"); 
    free(cmv);
    free(rv);
    free(v);
    return 0;
}

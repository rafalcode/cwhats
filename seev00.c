// @random: hard-coded, simpler version of seev0.c (crashes)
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
    if(argc!=1) {
        printf("No args! All hard coded!\n");
        exit(EXIT_FAILURE);
    }

    int sz = 4;
    int fv = 2;
    int mult= 2;
    int i, j;

    float *mv=calloc(sz-1, sizeof(float)); // cumulatively multiplied 
    for(i=0;i<sz-1;++i) 
        mv[i] = pow(mult, i);
    printf("mv (i.e. each of prev):\n"); 
    for(i=0;i<sz-1;++i) 
        printf("%2.4f ", mv[i]);
    printf("\n"); 

    int *v=calloc(sz, sizeof(int)); // cumulatively multiplied 
    v[0] = fv;
    for(i=1;i<sz;++i) 
        v[i] = mv[i-1]*v[i-1];

    printf("v:\n"); 
    for(i=0;i<sz;++i) 
        printf("%i ", v[i]);
    printf("\n"); 

    int *cmv=calloc(sz, sizeof(int)); // cumulatively multiplied 

    cmv[0] = v[0];
    for(i=1;i<sz;++i) 
        cmv[i] = cmv[i-1] + v[i];

    printf("cmv:\n"); 
    for(i=0;i<sz;++i) 
        printf("%i ", cmv[i]);
    printf("\n"); 

    float *rv=calloc(sz, sizeof(float));
    for(i=0;i<v[0];++i) 
        rv[i]=random_double();

    float multa[]= {.25, .1, .05};
    int ii, k=2;
    for(i=1;i<sz-1;++i) {
        for(ii=0;ii<v[i-1];++ii) {
            printf("ii:%i/%2.4f\n", ii, rv[ii]); 
            for(j=0;j<v[i];++j) {
                rv[k]= rv[ii] * multa[i-1];
                printf("%i/%2.4f ", j, rv[k]); 
                k++;
            }
            printf("\n"); 
        }
    }

        printf("rv:\n"); 
        for(i=0;i<sz;++i) 
            printf("%2.4f ", rv[i]);
        printf("\n"); 

        free(mv);
        free(rv);
        free(cmv);
        free(v);
        return 0;
    }

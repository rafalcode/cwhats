/* gtat.c get selected table columns */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GBUF 4
#define CONDREALLOC(x, b, c, a, t) \
    if((x)>=((b)-1)) { \
        (b) += (c); \
        (a)=realloc((a), (b)*sizeof(t)); \
    }

#define CONDREALLOC2(x, b, c, a, z, p, t, u) \
    if((x)>=((b)-1)) { \
        (b) += (c); \
        (a)=realloc((a), (b)*sizeof(t)); \
        (z)=realloc((z), (b)*sizeof(t)); \
        (p)=realloc((p), (b)*sizeof(u)); \ 
    }

#define FTHRESH 10.

typedef struct  /* tast_t table struct type */
{
    float num;
    struct tm dt;
}  tast_t;

typedef struct /* av_c */
{
    int vbf, vsz, *s /*start (idx)  of burst */, *d /* duration of burst */;
    float *p /* peak of this burst */;
} av_c;

av_c *crea_avc(int vbf)
{
    av_c *avc=malloc(sizeof(av_c));
    avc->vbf=vbf;
    avc->s=malloc(avc->vbf*sizeof(int));
    avc->d=malloc(avc->vbf*sizeof(int));
    avc->p=malloc(avc->vbf*sizeof(float));
    avc->vsz=0;
    return avc;
}

void condrea_avc(av_c *avc)
{
    /* somewhat trivial, but idea is that, as avc is a container, it can be re-alloced inside a function */
    CONDREALLOC2(avc->vsz, avc->vbf, GBUF, avc->s, avc->d, avc->p, int, float);
    return;
}

void norm_avc(av_c *avc)
{
    /* somewhat trivial, but idea is that, as avc is a container, it can be re-alloced inside a function */
    avc->s=realloc(avc->s, avc->vsz*sizeof(int));
    avc->d=realloc(avc->d, avc->vsz*sizeof(int));
    avc->p=realloc(avc->p, avc->vsz*sizeof(float));
    return;
}

void free_avc(av_c *avc)
{
    free(avc->s);
    free(avc->d);
    free(avc->p);
    free(avc);
    return;
}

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
    tast_t *taarr=malloc(tbuf*sizeof(tast_t));

    int ye=0, mo=0, da=0, hr=0, mn=0; // ignoring se=0;

    while ((nread = getline(&line, &len, fin)) != -1) {
        CONDREALLOC(k, tbuf, GBUF, taarr, tast_t);
        // sscanf(line, "%s %s %i %*s", &dat, &tim, &taarr[k].num);
        // 2026-12-03 23:34:47             4         0.07
        sscanf(line, "%d-%d-%d %d:%d:%*d %*s %f", &ye, &mo, &da, &hr, &mn, &taarr[k].num);
        taarr[k].dt.tm_year = ye;
        taarr[k].dt.tm_mon = mo;
        taarr[k].dt.tm_mday = da;
        taarr[k].dt.tm_hour = hr;
        taarr[k].dt.tm_min = mn;
        taarr[k].dt.tm_sec = 0;
        k++;
    }
    int ndr=k; // Num of Data Rows
    printf("ndr=%i\n", ndr); 

    // for(i=0;i<ndr;++i)
    //     printf("%d-%02d-%02d %02d:%02d:%02d = %2.2f\n", taarr[i].dt.tm_year, taarr[i].dt.tm_mon, taarr[i].dt.tm_mday, taarr[i].dt.tm_hour, taarr[i].dt.tm_min, taarr[i].dt.tm_sec, taarr[i].num); 

    // processing our array
    unsigned char inbu=0; // in burst
    av_c *avc=crea_avc(GBUF);
    int busz;
    for(i=0;i<ndr;++i) {
         if( !inbu & (taarr[i].num >= FTHRESH)) {
            inbu=1;
            busz=0;
            condrea_avc(avc);
            avc->s[avc->vsz]=i;
            avc->d[avc->vsz]=1;
            avc->p[avc->vsz]=taarr[i].num;
         } else if( inbu & (taarr[i].num <FTHRESH)) {
             inbu=0;
            avc->vsz++;
         } else if ( inbu & (taarr[i].num >= FTHRESH)) {
            avc->d[avc->vsz]++;
            if(avc->p[avc->vsz] < taarr[i].num)
                avc->p[avc->vsz]=taarr[i].num;
         }
    }
    // norm_avc(avc);
    printf("number of inbu's= %i\n", avc->vsz); 

    for(i=0; i<avc->vsz; i++) {
        printf("%i) s:%i d:%i p:%4.2f\n", i, avc->s[i], avc->d[i], avc->p[i]);
    }

    free_avc(avc);
    free(line);
    free(taarr);
    fclose(fin);

    return 0;
}

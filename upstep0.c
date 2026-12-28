// @arrays: step through an array two at a time, unfinished (doesn't compile)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
   int i;
   int n=15;
   for(i=0;i<9;i+=2) {
       printf("%i ", a[i]); 
       printf((i!=n-3)?"%i ":"%i\n", a[i+1]); 
   }


   return 0;
}

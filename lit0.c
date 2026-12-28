// @numbers: convert a hex string to a number with strtol
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{

   char *col="F1";
   printf("%li\n", strtol(col, NULL, 16)); 





   return 0;
}

// @strings: escaped backslashes and quotes in a string literal
/* dynamic string exercise */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
   /* declarations */
   char *s="what\\nyou\\n\"want\"";

   /* print stuff out */
   printf("Res_1: %s\n", s);

   return 0;
}

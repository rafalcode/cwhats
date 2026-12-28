// @bits: decode a prefix code given as a string of 0s and 1s into U, D, L, R moves
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main(int argc, char *argv[])
{
    char *s="1001100110010";
    // 0 is U, 10 is D, 110 is 'L' and 111 is 'R'
    unsigned m=strlen(s);
    printf("m is %u\n", m); 
    unsigned k = 0;
    do {
        if(*(s+k) == '0') {
            k++;
            putchar('U');
        } else if (*(s+k) =='1') {
            k++;
            if(*(s+k) =='0') {
                k++;
                putchar('D');
            } else if (*(s+k) =='1') {
                k++;
                if(*(s+k) =='0') {
                    k++;
                    putchar('L');
                } else if (*(s+k) =='1') {
                    k++;
                    putchar('R');
                }
            }
        }
    } while (*(s+k));

    putchar('\n');

   return 0;
}

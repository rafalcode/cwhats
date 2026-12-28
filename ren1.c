// @filenames: show how badly encoded accented filenames would be fixed (dry run)
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <wchar.h>
#include <string.h>
#include <stdbool.h>

#define STDSTRSZ 1024 // standard string size.

int main(int argc, char *argv[])
{
   setlocale(LC_ALL, "");

   /* argument accounting: remember argc, the number of arguments, _includes_ the executable */
	if(argc==1) {
		printf("Error. Pls lst of filenames, i.e. *.\n");
		exit(EXIT_FAILURE);
	}
    int i,j;

    size_t lna, lnn, ln2;
    wchar_t *nn=calloc(STDSTRSZ, sizeof(wchar_t));
    char *n2=calloc(STDSTRSZ, sizeof(char));
    unsigned cc, oldcc=0;
    bool ych; // yes change

    for(j=1;j<argc;++j) {
        lna=strlen(argv[j]);
        ych=false; // yes change false to begin
        for(i=0;i<lna;++i) {
            cc=(unsigned)argv[j][i];
            switch(cc){
                case 0xFFFFFFAC: case 0xFFFFFFEA: 
                    // ecirconflex
                    nn[i]=L'ê'; ych=true; break;
                case 0xFFFFFFE3:
                    // atilde
                    nn[i]=L'ã'; ych=true; break;
                case 0xFFFFFFED: case 0xFFFFFFA1:
                    // iacute
                    nn[i]=L'í'; ych=true; break;
                case 0xFFFFFF82: case 0xFFFFFFE9: case 0xFFFFFFC9:
                // case 0xFFFFFFC3: dangerous ... will convert and cut off a name if there's an egrave!
                    // eacute
                    nn[i]=L'é'; ych=true; break;
                case 0xFFFFFFBF:
                    // I thought this was egrave, but I've seen it be question mark
                    nn[i]=L'¿'; ych=true; break;
                case 0xFFFFFF8A: case 0xFFFFFFEB:
                    // thought 0xFFFFFFE8 was this, turns out, it's c inverse circonflex
                    // egrave the EB could be cpaital egrave, not sure.
                    nn[i]=L'è'; ych=true; break;
                case 0xFFFFFFD6:
                    // eogonek
                    nn[i]=L'ę'; ych=true; break;
                case 0xFFFFFF86:
                    // a abovering: with setxkbmap ie, altgr k is dead_abovering
                    nn[i]=L'å'; ych=true; break;
                case 0xFFFFFF85: case 0xFFFFFFE0:
                    // agrave
                    nn[i]=L'à'; ych=true; break;
                case 0xFFFFFFDF: case 0xFFFFFFF3:
                    // ß? Nope ó!
                    nn[i]=L'ó'; ych=true; break;
                case 0xFFFFFFF2:
                    // ß? Nope ó! But F2 seems to be Latvian ņ
                    nn[i]=L'ņ'; ych=true; break;
                case 0xFFFFFFE7: case 0xFFFFFF87:
                    // ccedilla: unfort also seems to be ć in Polish etc.
                    nn[i]=L'ç'; ych=true; break;
                case 0xFFFFFFE1:
                    // ß thought it was agrave! unsigned 337
                    // nn[i]=L'ß'; ych=true; break;
                    // // however, "now" mostly coming up as á
                    nn[i]=L'á'; ych=true; break;
                case 0xFFFFFFA0:
                    // aacute
                    nn[i]=L'á'; ych=true; break;
                case 0xFFFFFFC3:
                    // aacute
                    nn[i]=L'ö'; ych=true; i++; break;
                case 0xFFFFFF84: case 0xFFFFFFE4:
                    // aumlaut
                    nn[i]=L'ä'; ych=true; break;
                case 0xFFFFFFF6: case 0xFFFFFFF7: case 0xFFFFFF94:
                    // oumlaut
                    nn[i]=L'ö'; ych=true; break;
                case 0xFFFFFFB6:
                    // oumlaut as well, but checking prev char.
                    if(oldcc==0xFFFFFFC3) {
                        printf("\nYes, here\n"); 
                        i--;
                        nn[i]=L'ö';
                    }
                    ych=true; break;
                case 0xFFFFFFFA:
                    // uacute
                    nn[i]=L'ú'; ych=true; break;
                case 0xFFFFFF81: case 0xFFFFFFFC:
                    // uumlaut
                    nn[i]=L'ü'; ych=true; break;
                case 0xFFFFFFA2:
                    // &#242; or ograve, as in "che farò senza Euridice" that's Italian for you.
                    nn[i]=L'ò'; ych=true; break;
                case 0xFFFFFFF9:
                    // ugrave, as in "più"
                    nn[i]=L'ù'; ych=true; break;
                case 0xFFFFFFF1: case 0xFFFFFFA4:
                    // ñ
                    nn[i]=L'ñ'; ych=true; break;
                case 0xFFFFFFB0: case 0xFFFFFFBA:
                    // º, called the "masculine" in xkbcomp
                    nn[i]=L'º'; ych=true; break;
                case 0xFFFFFFE8:
                    nn[i]=L'č'; ych=true; break;
                case 0xFFFFFFF5:
                    // Estonian o with upper bar, sometimes occurs twice in sucession.
                    nn[i]=L'õ'; ych=true; break;
                case 0xFFFFFF9C:
                    if(oldcc==0xFFFFFFBD)
                        nn[i]=L'_';
                    ych=true; break;
                default:
                    nn[i]=argv[j][i];
            }
            oldcc=cc;
            // printf("%c:%x ", argv[1][i], argv[1][i]);
        }
        lnn=wcslen(nn);
        if(ych) {
            memset(n2, 0, STDSTRSZ*sizeof(char));
            wcstombs(n2, nn, lnn*sizeof(wchar_t));
            ln2=strlen(n2);
            printf("(lai:%i;Sz:%zu) WOULDREN: %s --> %s(len:%zu)\n", i, lna, argv[j], n2, ln2);
            ych=false;
        } 
        memset(nn, 0, STDSTRSZ*sizeof(wchar_t));
    }

    free(nn);
    free(n2);
    return 0;
}

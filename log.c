#include <stdio.h>
#include <time.h>
#include "log.h"

typedef struct {
    int h;
    int m;
    int s;
} Temp;

void ecrire_log(char *niveau,char *texte){
    FILE *f;
    Temp tm;
    long t,temp;
    t=time(NULL);
    tm.s=t%60;
    temp=t/60;
    tm.m=temp%60;
    temp=temp/60;
    tm.h=(temp+1)%24;
    f=fopen("minichat.log","a");
    if (f==NULL){
        return;
    }
    fprintf(f,"[%02d:%02d:%02d] %s %s\n",tm.h,tm.m,tm.s,niveau,texte);
    fclose(f);
}

#include <stdio.h>
#include "historique.h"
#include "log.h"

void ajouter_histo(Message *M){
    FILE *f;
    f=fopen("historique.txt","a");
    if (f==NULL){
        ecrire_log("ERREUR","impossible d'ouvrir historique.txt");
        return;
    }
    fprintf(f,"%s|%s\n",M->auteur,M->texte);
    fclose(f);
}

Noeud *afficher_histo(FILE *f,Noeud *a){
    Message *m;
    f=fopen("historique.txt","r");
    char aut[50],txt[200];
    int n,i;
    if (f==NULL){
        return a;
    }
    else {
        while((n=fgetc(f)) !=EOF){
            i=0;
            while(n !='|' && n!=EOF){
                aut[i]=n;
                i++;
                n=fgetc(f);
            }
            aut[i]='\0';
            i=0;
            while((n=fgetc(f)) !='\n' && n!=EOF){
                txt[i]=n;
                i++;
            }
            txt[i]='\0';
            m=message_cree(aut,txt);
            a=enfiler(a,m);
        }
    }
    fclose(f);
    return a;
}

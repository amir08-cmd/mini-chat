#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    char auteur[50];
    char texte[200];
} message;

message *message_cree(char *auteur,char *texte){
    message *mess = malloc(sizeof(message));
    if (mess == NULL) {
        printf("allocation echouee");
        return NULL;
    }

    else{
        strcpy(mess->auteur,auteur);
        strcpy(mess->texte,texte);

    }
    return mess;
}
void message_afficher(message *m){
    printf("[%s] %s \n",m->auteur,m->texte);
}
void message_liberer(message *m){
    free(m);
}
int main(){
    message *m1,*m2,*m3;
    m1=message_cree("Amir","Salut");
    m2=message_cree("Sara","cava?");
    m3=message_cree("Karim","Bonjour");
    message_afficher(m1);
    message_afficher(m2);
    message_afficher(m3);
    message_liberer(m1);
    message_liberer(m2);
    message_liberer(m3);

    return 0;
}

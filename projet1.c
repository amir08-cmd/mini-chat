#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    char auteur[50];
    char texte[200];
} Message;
typedef struct Noeud{
    Message *message;
    struct Noeud *suivant;
} Noeud;

Message *message_cree(char *auteur,char *texte){
    Message *mess = malloc(sizeof(Message));
    if (mess ==   NULL) {
        printf("allocation echouee");
        return NULL;
    }

    else{
        strcpy(mess->auteur,auteur);
        strcpy(mess->texte,texte);

    }
    return mess;
}
void message_afficher(Message *m){
    printf("[%s] %s \n",m->auteur,m->texte);
}
void message_liberer(Message *m){
    free(m);
}
Noeud *liste_ajouter(Noeud *tete, Message *m) {
    Noeud *nouveau = malloc(sizeof(Noeud));
    if (nouveau == NULL) {
        return tete;
    }
    nouveau->message = m;
    nouveau->suivant = tete;
    return nouveau;
}
void liste_afficher(Noeud *tete) {
    Noeud *courant = tete;
    while (courant != NULL) {
        message_afficher(courant->message);
        courant = courant->suivant;
    }
}
void liste_liberer(Noeud *tete) {
    Noeud *courant = tete;
    while (courant != NULL) {
        Noeud *suivant = courant->suivant;
        message_liberer(courant->message);
        free(courant);
        courant = suivant;
    }
}
int main() {
    Noeud *tete = NULL;

    tete = liste_ajouter(tete, message_cree("Amir", "Salut"));
    tete = liste_ajouter(tete, message_cree("Sara", "cava?"));
    tete = liste_ajouter(tete, message_cree("Karim", "Bonjour"));

    liste_afficher(tete);
    liste_liberer(tete);
    return 0;
}

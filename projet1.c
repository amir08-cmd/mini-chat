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
Noeud *pile_empiler(Noeud *tete, Message *m) {
    Noeud *miniboite=malloc(sizeof(Noeud));
    if (miniboite == NULL) {
        return tete;
    }
    miniboite->message=m;
    miniboite->suivant=tete;

    return miniboite;
}Noeud *depiler(Noeud *tete){
    if (tete==NULL){
        return tete;
    }
    Noeud *temp=tete;
    
    tete=temp->suivant;
    free(temp);
    return tete;
}

Noeud *enfiler(Noeud *tete, Message *m){
    Noeud *t=malloc(sizeof(Noeud));
    if (t == NULL) return tete;
    Noeud *courant;
    courant=tete;
    t->message=m;
    t->suivant=NULL;
    if(tete==NULL){
        tete=t;
    }
    else{
        while(courant->suivant!=NULL){
            courant=courant->suivant;
        }
        courant->suivant=t;
    }
    return tete;
}

int main() {
    Noeud *tete =NULL;
    Message *m;
    tete=enfiler(tete, message_cree("Amir", "Salut"));
    tete=enfiler(tete, message_cree("Sara", "cava?"));
    tete=enfiler(tete, message_cree("Karim", "Bonjour"));
    while(tete!=NULL){
    m=tete->message;
    message_afficher(m);
    tete=depiler(tete);
    free(m);}
    return 0;
}

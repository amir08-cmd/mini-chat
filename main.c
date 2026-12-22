#include <stdio.h>
#include "message.h"
#include "liste.h"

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
    message_liberer(m);}
    return 0;
}

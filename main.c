#include <stdio.h>
#include "message.h"
#include "liste.h"
#include "historique.h"

int main(void) {
    Noeud *tete = NULL;
    Message *m;
    FILE *f=NULL;

    // au demarrage : on recharge l'ancien historique
    tete = afficher_histo(f,tete);

    // nouveaux messages : on les enfile ET on les enregistre
    m = message_cree("Amir", "salut");
    tete = enfiler(tete, m);
    ajouter_histo(m);

    m = message_cree("Sara", "yo");
    tete = enfiler(tete, m);
    ajouter_histo(m);

    m = message_cree("Karim", "wesh");
    tete = enfiler(tete, m);
    ajouter_histo(m);

    // affichage dans l'ordre d'arrivee
    while (tete != NULL) {
        m = tete->message;
        message_afficher(m);
        tete = depiler(tete);
        message_liberer(m);
    }

    return 0;
}

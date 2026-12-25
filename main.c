#include <stdio.h>
#include "message.h"
#include "liste.h"
#include "historique.h"
#include "log.h"

int main(void) {
    ecrire_log("INFO","demarrage de minichat");
    Noeud *tete = NULL;
    Message *m;
    FILE *f=NULL;

    tete = afficher_histo(f,tete);
    ecrire_log("INFO","chargement de l'historique");

    m = message_cree("Amir", "salut");
    tete = enfiler(tete, m);
    ajouter_histo(m);

    m = message_cree("Sara", "yo");
    tete = enfiler(tete, m);
    ajouter_histo(m);

    m = message_cree("Karim", "wesh");
    tete = enfiler(tete, m);
    ajouter_histo(m);

    while (tete != NULL) {
        m = tete->message;
        message_afficher(m);
        tete = depiler(tete);
        message_liberer(m);
    }
    ecrire_log("INFO","Fermeture de minichat");

    return 0;
}

#ifndef LISTE_H
#define LISTE_H

#include "message.h"

typedef struct Noeud {
    Message *message;
    struct Noeud *suivant;
} Noeud;

Noeud *liste_ajouter(Noeud *tete, Message *m);
void liste_afficher(Noeud *tete);
void liste_liberer(Noeud *tete);

Noeud *pile_empiler(Noeud *tete, Message *m);
Noeud *depiler(Noeud *tete);

Noeud *enfiler(Noeud *tete, Message *m);

#endif
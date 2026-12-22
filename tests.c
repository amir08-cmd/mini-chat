#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "message.h"
#include "liste.h"

void test_message_cree(void) {
    // préparer + agir
    Message *m = message_cree("Amir", "salut");

    // vérifier
    assert(m != NULL);
    assert(strcmp(m->auteur, "Amir") == 0);
    assert(strcmp(m->texte, "salut") == 0);

    message_liberer(m);
}

void test_pile(void) {
    // préparer
    Noeud *tete = NULL;
    Message *a = message_cree("Amir", "salut");
    Message *s = message_cree("Sara", "yo");

    // agir
    tete = pile_empiler(tete, a);
    tete = pile_empiler(tete, s);

    // vérifier : le dernier empilé sort en premier
    assert(strcmp(tete->message->auteur, "Sara") == 0);
    tete = depiler(tete);
    assert(strcmp(tete->message->auteur, "Amir") == 0);
    tete = depiler(tete);
    assert(tete == NULL);

    message_liberer(a);
    message_liberer(s);
}

void test_file(void) {
    // préparer
    Noeud *tete = NULL;
    Message *a = message_cree("Amir", "salut");
    Message *s = message_cree("Sara", "yo");
    Message *k = message_cree("Karim", "wesh");

    // agir
    tete = enfiler(tete, a);
    tete = enfiler(tete, s);
    tete = enfiler(tete, k);

    // vérifier : le premier enfilé sort en premier
    assert(strcmp(tete->message->auteur, "Amir") == 0);
    tete = depiler(tete);
    assert(strcmp(tete->message->auteur, "Sara") == 0);
    tete = depiler(tete);
    assert(strcmp(tete->message->auteur, "Karim") == 0);
    tete = depiler(tete);
    assert(tete == NULL);

    message_liberer(a);
    message_liberer(s);
    message_liberer(k);
}

int main(void) {
    test_message_cree();
    test_pile();
    test_file();
    printf("Tous les tests passent\n");
    return 0;
}

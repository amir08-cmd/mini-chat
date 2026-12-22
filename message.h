#ifndef MESSAGE_H
#define MESSAGE_H

typedef struct {
    char auteur[50];
    char texte[200];
} Message;

Message *message_cree(char *auteur, char *texte);
void message_afficher(Message *m);
void message_liberer(Message *m);

#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "message.h"

Message *message_cree(char *auteur, char *texte) {
    Message *mess = malloc(sizeof(Message));
    if (mess == NULL) {
        printf("allocation echouee\n");
        return NULL;
    }
    strcpy(mess->auteur, auteur);
    strcpy(mess->texte, texte);
    return mess;
}

void message_afficher(Message *m) {
    printf("[%s] %s\n", m->auteur, m->texte);
}

void message_liberer(Message *m) {
    free(m);
}
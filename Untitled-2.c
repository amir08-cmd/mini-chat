#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
    int nombre;
    struct Boite *suivante;}Boite;
    Boite *z=malloc(sizeof(Boite));
    z->nombre=2;
    z->suivante=y;
    Boite *courant=z;
    while(courant !=NULL){
        printf("courant = ",courant->nombre);
        courant=courant->suivant;
    }
    printf("z= %d , y=%d , x =%d",z->nombre;z->suivante->nombre,z->suivante->suivante->nombre);
    free(z)
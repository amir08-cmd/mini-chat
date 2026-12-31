#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
typedef struct Client{
    int prise;
    char pseudo[50];
    struct Client *suivant;
}Client;
Client *ajouter(Client *tete,int prise){
    Client *nouveau;
    nouveau=malloc(sizeof(Client));
    if(nouveau==NULL){
        return tete;
    }
    nouveau->prise=prise;
    sprintf(nouveau->pseudo,"client %d",prise);
    nouveau->suivant=tete;
    return nouveau;
}
Client *supprimer(Client *tete,int prise){
    Client *courant,*derriere;
    courant=tete;
    derriere=NULL;
    while(courant!=NULL && courant->prise!=prise){
        derriere=courant;
        courant=courant->suivant;
    }
    if(courant==NULL){
        return tete;
    }
    if(derriere==NULL){
        tete=courant->suivant;
    }
    else{
        derriere->suivant=courant->suivant;
    }
    close(courant->prise);
    free(courant);
    return tete;
}
int main(){
    int s,c,l,n,nouveau,maxi,prise;
    char buf[200],mot[200],nom[200],envoi[300],noms[1000];
    struct sockaddr_in a;
    fd_set liste;
    Client *tete=NULL,*p,*q;
    s=socket(AF_INET, SOCK_STREAM, 0);
    if (s==-1){
        printf("erreur socket\n");
        return 1;
    }
    a.sin_family=AF_INET;
    a.sin_port = htons(5000);
    a.sin_addr.s_addr = INADDR_ANY;
    c=bind(s,(struct sockaddr *)&a,sizeof(a));
    if(c==-1){
        printf("erreur bind\n");
        return 1;
    }
    l=listen(s,5);
    if(l==-1){
        printf("erreur listen\n");
        return 1;
    }
    printf("serveur pret sur le port 5000\n");
    while(1){
        FD_ZERO(&liste);
        FD_SET(s,&liste);
        maxi=s;
        p=tete;
        while(p!=NULL){
            FD_SET(p->prise,&liste);
            if(p->prise>maxi){
                maxi=p->prise;
            }
            p=p->suivant;
        }
        if(select(maxi+1,&liste,NULL,NULL,NULL)==-1){
            printf("erreur select\n");
            return 1;
        }
        if(FD_ISSET(s,&liste)){
            nouveau=accept(s,NULL,NULL);
            if(nouveau!=-1){
                tete=ajouter(tete,nouveau);
                printf("client %d connecte\n",nouveau);
            }
        }
        p=tete;
        while(p!=NULL){
            q=p->suivant;
            if(FD_ISSET(p->prise,&liste)){
                n=recv(p->prise,buf,sizeof(buf)-1,0);
                if(n==0 || n==-1){
                    prise=p->prise;
                    printf("client %d deconnecte\n",prise);
                    tete=supprimer(tete,prise);
                }
                else{
                    buf[n]='\0';
                    if(sscanf(buf,"%s %s",mot,nom)==2 && strcmp(mot,"/pseudo")==0){
                        strncpy(p->pseudo,nom,49);
                        p->pseudo[49]='\0';
                    }
                    else if(sscanf(buf,"%s",mot)==1 && strcmp(mot,"/liste")==0){
                        strcpy(noms,"");
                        q=tete;
                        while(q!=NULL){
                            if(q!=p && strlen(noms)+strlen(q->pseudo)+2<sizeof(noms)){
                                strcat(noms,q->pseudo);
                                strcat(noms,"\n");
                            }
                            q=q->suivant;
                        }
                        if(strlen(noms)==0){
                            strcpy(noms,"vous etes le seul connecte a ce serveur\n");
                        }
                        send(p->prise,noms,strlen(noms),0);
                        q=p->suivant;
                    }
                    else{
                        sprintf(envoi,"%s : %s",p->pseudo,buf);
                        printf("%s",envoi);
                        q=tete;
                        while(q!=NULL){
                            if(q!=p){
                                send(q->prise,envoi,strlen(envoi),0);
                            }
                            q=q->suivant;
                        }
                        q=p->suivant;
                    }
                }
            }
            p=q;
        }
    }
    close(s);
    return 0;
}

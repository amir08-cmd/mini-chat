#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
int main(){
    int s,c,n;
    char msg[200];
    struct sockaddr_in a;
    fd_set liste;
    s=socket(AF_INET, SOCK_STREAM, 0);
    if (s==-1){
        printf("erreur socket\n");
        return 1;
    }
    a.sin_family=AF_INET;
    a.sin_port = htons(5000);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");
    c=connect(s,(struct sockaddr *)&a,sizeof(a));
    if(c==-1){
        printf("erreur connect (serveur lance ?)\n");
        return 1;
    }
    printf("connecte au serveur, tapez vos messages (/quitter pour sortir)\n");
    while(1){
        FD_ZERO(&liste);
        FD_SET(0,&liste);
        FD_SET(s,&liste);
        if(select(s+1,&liste,NULL,NULL,NULL)==-1){
            printf("erreur select\n");
            break;
        }
        if(FD_ISSET(0,&liste)){
            if(fgets(msg,sizeof(msg),stdin)==NULL){
                break;
            }
            if(strcmp(msg,"/quitter\n")==0){
                break;
            }
            send(s,msg,strlen(msg),0);
        }
        if(FD_ISSET(s,&liste)){
            n=recv(s,msg,sizeof(msg)-1,0);
            if(n==0 || n==-1){
                printf("serveur deconnecte\n");
                break;
            }
            msg[n]='\0';
            printf("> %s",msg);
        }
    }
    close(s);
    return 0;
}

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
int main(){
    int s,c,l,client,n;
    char buf[200];
    struct sockaddr_in a;
    s=socket(AF_INET, SOCK_STREAM, 0);
    if (s==-1){
        printf("erreur socket\n");
        return 1;
    }
    else{
        printf("la prise %d est cree \n",s);
    }
    a.sin_family=AF_INET;
    a.sin_port = htons(5000);
    a.sin_addr.s_addr = INADDR_ANY;
    c=bind(s,(struct sockaddr *)&a,sizeof(a));
    if(c==-1){
        printf("erreur bind\n");
        return 1;
    }
    else{
        printf("port 5000 reserve \n");
    }
    l=listen(s,5);
    if(l==-1){
        printf("erreur listen\n");
        return 1;
    }
    while(1){
    printf("en attente d'un client...\n");
    client=accept(s,NULL,NULL);
    if(client==-1){
        printf("erreur accept\n");
        continue;
    }
    printf("client connecte \n");
    while(1){
        n=recv(client,buf,sizeof(buf)-1,0);
        if(n==0 || n==-1){
            printf("client deconnecte\n");
            break;
        }
        buf[n]='\0';
        printf("message recu : %s",buf);
        send(client,buf,n,0);
    }
    close(client);}
    close(s);
    return 0;
}

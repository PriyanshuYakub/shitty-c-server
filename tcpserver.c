#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>

char ip4[INET_ADDRSTRLEN]; //holds ip string of local host in this program


int main(int argc, char *argv[]){
    struct addrinfo hints, *res;
    
    int status;

    if(argc != 1){
        fprintf(stderr,"usage: showip hostname\n");
        return 1;
    }

    int sockfd = -1, binder, listener;

    memset(&hints, 0, sizeof hints);

    hints.ai_family  = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if((status = getaddrinfo(NULL, "3490", &hints, &res))!= 0){
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
        return 2;
    }
    
    struct addrinfo* itr;
    
    for(itr = res; itr != NULL; itr = itr->ai_next){
        //check for hostname
        if(itr->ai_canonname !=NULL){
            printf("\nHostname of current server is %s", itr -> ai_canonname);
        }


        //check for ip address set
        struct sockaddr_in *ipv4 = (struct sockaddr_in*)itr->ai_addr;
        inet_ntop(res->ai_family, &(ipv4->sin_addr), ip4, INET_ADDRSTRLEN);
        printf("The IPv4 address is: %s\n", ip4);

        sockfd = socket(itr->ai_family, itr->ai_socktype, itr->ai_protocol);

        //exit for the first valid socket we find
        if(sockfd != -1){
            break;
        }
    }

    if(sockfd == -1){
        fprintf(stderr, "\ncould not find vaild socket descriptor to use %d", sockfd);
        return -1;
    }

    if((binder = bind(sockfd, itr->ai_addr, itr->ai_addrlen)) == -1){
        fprintf(stderr, "\nbinding to socket and given address %s failed", ip4);
        return -1;
    }

    int backlog = 2; //number of connections to listen for
    //listner
    listen(sockfd, backlog);

    
}
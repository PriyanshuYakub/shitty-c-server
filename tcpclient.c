#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>

char ip4[INET_ADDRSTRLEN]; //holds ip string


// struct sockaddr_in sa;   // IPv4
// struct sockaddr_in6 sa6; // IPv6

// inet_pton(AF_INET, "10.12.110.57", &(sa.sin_addr)); presentation to network layer translation, so given IP in string is converted to network layer code, so in byte code or machine code?


int main(int argc, char *argv[]){
    
    if(argc > 2){

        printf("only input 1 item, argc is %d", argc);
        return -1;
    }
    


    int status; //stats of respons/socket connection?

    struct addrinfo hints;



    struct addrinfo *server_info; //to be used as the ponters in response? location of the response
        
    //go to the address of hint
    memset(&hints, 0, sizeof hints); //empty the struct

    hints.ai_family = AF_INET; //address family IpV4 inet6 for ip6
    hints.ai_socktype = SOCK_STREAM; //we are looking for a stream of responses, not a single datagram
    hints.ai_flags = AI_CANONNAME; // fill in my IP for me
    
    //response is a number -1 if failed         
    status = getaddrinfo(argv[1], "80", 
        &hints, // its a struc *addrinfo we are passing to, we are passing address of hints to be accessed for function
        &server_info); // its addrinfo **response, so we are sending the address of the pointer to be used in responses stream

    if (status != 0) //successful response
    {
        printf("getaddrinfo error");
        return -1;
    }
    int socket_descrioptor = -1; /* in linux / unix everything is a file, so they have descriptors, or values assinged which show kind of like what their in game status is, -1 is an error as in this doesn't exist or something else, 3+ means we have a file or pipeline open for access*/
    //need pointer to loop through linked list, assigning the next node can cause segmentation faults sigsev if null.
    // we are string initial address from server info   
    struct addrinfo* res; 
    for(res = server_info; res!= NULL; res = res->ai_next){
        // Check if canonname exists before printing to avoid crashes
        if (res->ai_canonname != NULL) {
            printf("Hostname: %s\n", res->ai_canonname);
        }

        //looking at the ip address  //cast from sockaddr to ipv4 compatible
        struct sockaddr_in *ipv4 = (struct sockaddr_in *)res->ai_addr;
        char ipstr[INET_ADDRSTRLEN]; //
        inet_ntop(res->ai_family, &(ipv4->sin_addr), ipstr, sizeof ipstr); //network to presentation
        printf("  IP address: %s\n", ipstr);

        //now to check if we can form a socket
        socket_descrioptor = socket(res->ai_family, //address family
            res->ai_socktype, //socket type
            res->ai_protocol //protocol to use
        );

        //check if socket is valid
        if(socket_descrioptor == -1){
            continue; //so continue to next one if error
        }
        else {
            printf("found descriptor %d", socket_descrioptor);

            if(socket_descrioptor == 3){
                printf("\nas we can see we found 3 which means we are about to handle a file, here it is the network");
            }

            break; // we have a new socket descriptor we can use
        }
    }
    if(socket_descrioptor == -1){
        return -1;
    }
    
    int connection = connect(socket_descrioptor, res->ai_addr, res->ai_addrlen);

    printf("\nconnection info %d", connection);
    freeaddrinfo(server_info); // Always clean up!
    return status;


}
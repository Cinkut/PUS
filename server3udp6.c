#include <arpa/inet.h>
#include <stdint.h>
#include<sys/socket.h>
#include<string.h>
#include<netinet/in.h>
#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>
extern int is_palindrome(char* buff, int buff_len);

int main(int argc, char* argv[])
{
  int sock = socket(AF_INET6, SOCK_DGRAM, 0);
  if(sock<0)
  {
    perror("Błąd otwarcia socketu");
    exit(1);
  }
  struct sockaddr_in6 server_addr;
  memset(&server_addr, 0, sizeof(server_addr));

  server_addr.sin6_family = AF_INET6;
  int port = atoi(argv[1]);
  server_addr.sin6_port = htons(port);
  server_addr.sin6_addr = in6addr_any;

  if(bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr))<0)
  {
     perror("Błąd binda");
     exit(1);
  }
  
  char buffer[1024];
  struct sockaddr_in6 client_addr;
  socklen_t len = sizeof(client_addr);
  

  while(1)
  {
    len = sizeof(client_addr);
    int n = recvfrom(sock, buffer, sizeof(buffer)-1, 0, (struct sockaddr*)&client_addr, &len);
    
    if (n<0)
    {
      perror("recvfrom error");
      continue;
    }

    if ( n == 0)
    {
      printf("Pusty msg, zamkniecie serwera\n");
      break;
    }
    
    char client_ip[INET6_ADDRSTRLEN];
    
    inet_ntop(AF_INET6, &client_addr.sin6_addr, client_ip, INET6_ADDRSTRLEN);

    buffer[n] = '\0';
    
    uint16_t port = ntohs(client_addr.sin6_port);

    printf("Klient [%s:%u] wyslal: %s\n", client_ip, port, buffer);

    int wynik = is_palindrome(buffer, n);
    char* odpowiedz;

    if(wynik == 1)
    {
      odpowiedz = "Palidrom";
    }
    else if( wynik == 0)
    {
      odpowiedz = "nie palindrom";
    }
    else 
    {
      odpowiedz = "niedozowolone znaki"; 
    }

    if( sendto(sock, odpowiedz, strlen(odpowiedz), 0, (struct sockaddr*)&client_addr, len)<0)
    {
      perror("Blad sendto");
    }

  }
  if(close(sock)<0) perror("blad zamykania socketu");

}

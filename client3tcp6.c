#include<sys/socket.h>
#include<string.h>
#include<netinet/in.h>
#include<stdlib.h>
#include<arpa/inet.h>
#include<stdio.h>
#include<unistd.h>

int main(int argc, char* argv[])
{
  int sock = socket(AF_INET6, SOCK_STREAM, 0);
  struct sockaddr_in6 server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  
  server_addr.sin6_family = AF_INET6;
  int port = atoi(argv[2]);
  server_addr.sin6_port = htons(port);
  inet_pton(AF_INET6, argv[1], &server_addr.sin6_addr);

  if(connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr))<0) perror("connect error");
  
 
  char wiadomosc[1024];

  while(1)
  {
    printf("wpisz liczbe(pusty enter konczy)\n");

    if(fgets(wiadomosc, sizeof(wiadomosc), stdin) == NULL ) break;


    wiadomosc[strcspn(wiadomosc, "\n")]  =0;

    if (strlen(wiadomosc)==0)
    {
      printf("wysylam sygnal zakonczenia\n");
      if(send(sock, "",0,0) <0 ) perror("blad wysylania");
      break;
    }

    if( send(sock, wiadomosc, strlen(wiadomosc), 0)<0) perror("Blad wysylania");

    int n = recv(sock, wiadomosc, sizeof(wiadomosc) -1, 0);
    
    if(n<0) perror("blad recv");
    else if(n>0)
    {
      wiadomosc[n] = '\0';
      printf("odpowiedz:%s\n", wiadomosc);
    }
  }
  
  if(close(sock)<0) perror("blad zamykania gniazda");
}

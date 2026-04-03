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
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if(sock<0)
  {
    perror("Błąd otwarcia socketu");
    exit(1);
  }
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));

  server_addr.sin_family = AF_INET;
  int port = atoi(argv[1]);
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  if(bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr))<0)
  {
     perror("Błąd binda");
     exit(1);
  }

  if(listen(sock,5)<0) perror("listen error");
  
  char buffer[1024];
  struct sockaddr_in client_addr;
  socklen_t len = sizeof(client_addr);
  

  while(1)
  {
    len = sizeof(client_addr); 
    int client_sock = accept(sock, (struct sockaddr*)&client_addr,&len);
    if(client_sock<0)
    {
      perror("accept error");
      continue;
    }

    //int n =  recvfrom(sock, buffer, sizeof(buffer)-1, 0, (struct sockaddr*)&client_addr, &len);
    int n = recv(client_sock, buffer, sizeof(buffer)-1,0);
    if (n<0)
    {
      perror("recv error");
      continue;
    }

    if ( n == 0)
    {
      close(client_sock);
      continue;
    }
    
    char client_ip[INET_ADDRSTRLEN];
    
    inet_ntop(AF_INET, &client_addr.sin_addr ,client_ip, INET_ADDRSTRLEN);

    buffer[n] = '\0';
    
    uint16_t port = ntohs(client_addr.sin_port);

    printf("Klient [%s:%u] wyslal: %s\n",client_ip, port, buffer);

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
/*
    if( sendto(sock, odpowiedz, strlen(odpowiedz), 0, (struct sockaddr*)&client_addr, len)<0)
    {
      perror("Blad sendto");
    }
*/
    if(send(client_sock,odpowiedz,strlen(odpowiedz),0)<0) perror("send error");

    if(close(client_sock)<0) perror("blad zamykania socketu");   
  }
  if(close(sock)<0) perror("blad zamykania socketu");

}

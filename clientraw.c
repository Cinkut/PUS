#include<sys/socket.h>
#include<netinet/ip.h>
#include<netinet/udp.h>
#include<arpa/inet.h>
#include<string.h>
#include<stdlib.h>
#include<stdio.h>
#include<unistd.h>


#define PCKT_LEN 1024

unsigned short checksum(unsigned short *ptr, int nbytes)
{
  long sum = 0;
  unsigned short  oddbyte;
  unsigned short  answer;

  while (nbytes > 1 )
  {
    sum+=*ptr++;
    nbytes-=2;

  }
  if(nbytes == 1)
  {
    oddbyte = 0;
    *(unsigned char*)&oddbyte = *(unsigned char*)ptr;
    sum+=oddbyte;
  }
  sum = (sum>>16) + (sum & 0xffff);
  sum = sum + (sum>>16);

  answer = (unsigned short)~sum;
  return answer;
}

int main(int argc, char *argv[])
{
  char buffer[PCKT_LEN];
  
  memset(buffer, 0, PCKT_LEN);

  struct iphdr *ip = (struct iphdr *) buffer;
  struct udphdr *udp = (struct udphdr *) (buffer + sizeof(struct iphdr));

  int sock = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);

  ip->ihl = 5;
  ip->version = 4;
  ip->tos = 0;
  ip->id = htons(54321);
  ip->frag_off = 0;
  ip->ttl = 64;
  ip->protocol = IPPROTO_UDP;
  ip->saddr = inet_addr("127.0.0.1");
  ip->daddr = inet_addr(argv[1]);
  
  udp->source = htons(12345);
  udp->dest = htons(atoi(argv[2]));
  
  char *data = buffer + sizeof(struct iphdr) + sizeof(struct udphdr);
  strcpy(data,"Komunikat");
  int data_len = strlen(data);
  
  udp->len = htons(sizeof(struct udphdr)+data_len);

  ip->tot_len = htons(sizeof(struct iphdr) + sizeof(struct udphdr)+data_len);
  udp->check = 0;
  ip->check = 0;
  ip->check = checksum((unsigned short*)buffer, sizeof(struct iphdr));

  struct sockaddr_in sin;

  sin.sin_family = AF_INET;
  sin.sin_port = udp->dest;
  sin.sin_addr.s_addr = ip->daddr;

  if(sendto(sock,buffer, ntohs(ip->tot_len),0,(struct sockaddr*)&sin, sizeof(sin))<0) perror("sendto error");

  close(sock);

}

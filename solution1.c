#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
		return 1;
	}
	
	struct hostent *he;
	struct in_addr **addr_list;
	int i;
	char ip[INET_ADDRSTRLEN];
	
	// Получаем информацию о хосте
	if ((he = gethostbyname(argv[1])) == NULL) {
		herror("gethostbyname");
		return 1;
	}
	
	// Проверяем, что это IPv4
	if (he->h_addrtype != AF_INET) {
		fprintf(stderr, "Not an IPv4 address\n");
		return 1;
	}
	
	// Получаем список IP-адресов
	addr_list = (struct in_addr **)he->h_addr_list;
	
	// Выводим все IP-адреса
	for (i = 0; addr_list[i] != NULL; i++) {
		// Преобразуем в строку
		inet_ntop(AF_INET, addr_list[i], ip, sizeof(ip));
		printf("%s\n", ip);
	}
	
	return 0;
}

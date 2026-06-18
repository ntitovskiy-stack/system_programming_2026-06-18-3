/*Разработайте UDP сервер для логирования (сбора и записи) сообщений. Сервер при запуске принимает параметр -- номер порта, на котором будут приниматься запросы. 
Каждый запрос приходящий к серверу - строка, не превышающая размер 5K.  Задача сервера -- выводить приходящие строки в стандартный поток ввода-вывода, завершающиеся символом конца строки.
Сервер завершает работу, когда получает строку содержащую только текст 'OFF', и заканчивающуюся символом перевода строки '\n'. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 5120

int main(int argc, char *argv[]) {
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <port>\n", argv[0]);
		return 1;
	}
	
	int port = atoi(argv[1]);
	if (port <= 0 || port > 65535) {
		fprintf(stderr, "Invalid port number\n");
		return 1;
	}
	
	int sockfd;
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_len = sizeof(client_addr);
	char buffer[BUFFER_SIZE];
	ssize_t n;
	
	sockfd = socket(AF_INET, SOCK_DGRAM, 0);
	if (sockfd < 0) {
		perror("socket");
		return 1;
	}
	
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	server_addr.sin_port = htons(port);
	
	if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
		perror("bind");
		close(sockfd);
		return 1;
	}
	
	while (1) {
		n = recvfrom(sockfd, buffer, BUFFER_SIZE - 1, 0,
			(struct sockaddr *)&client_addr, &client_len);
		if (n < 0) {
			perror("recvfrom");
			continue;
		}
		
		buffer[n] = '\0';
		
		// Проверка на OFF
		if (n == 4 && strcmp(buffer, "OFF\n") == 0) {
			break;
		}
		
		// Выводим сообщение с переводом строки
		// Если сообщение уже заканчивается на \n, добавляем еще один \n для пустой строки
		if (n > 0 && buffer[n-1] == '\n') {
			write(STDOUT_FILENO, buffer, n);
			write(STDOUT_FILENO, "\n", 1);
		} else {
			// Если нет \n, добавляем два \n (один для завершения строки, второй для пустой)
			write(STDOUT_FILENO, buffer, n);
			write(STDOUT_FILENO, "\n\n", 2);
		}
	}
	
	close(sockfd);
	return 0;
}

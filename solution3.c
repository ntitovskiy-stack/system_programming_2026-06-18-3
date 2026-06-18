/*Разработайте TCP сервер, предназначенный для сортировки символов в строке. Сервер получает на вход строки, оканчивающиеся символом '\0', 
сортирует в них символы в порядке убывания ASCII-кодов и отсылает обратно на клиент, в виде строки заканчивающейся '\0'. 
Завершение работы сервера происходит после получения строки, содержащей только 'OFF'.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define BUFFER_SIZE 4096

// Функция сортировки символов в порядке убывания ASCII-кодов
void sort_string(char *str) {
	int i, j;
	int len = strlen(str);
	// Сортировка пузырьком по убыванию
	for (i = 0; i < len - 1; i++) {
		for (j = 0; j < len - i - 1; j++) {
			if (str[j] < str[j + 1]) {
				char temp = str[j];
				str[j] = str[j + 1];
				str[j + 1] = temp;
			}
		}
	}
}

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
	
	// Игнорируем SIGPIPE
	signal(SIGPIPE, SIG_IGN);
	
	int server_fd, client_fd;
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_len = sizeof(client_addr);
	char buffer[BUFFER_SIZE];
	ssize_t n;
	
	// Создаем TCP сокет
	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (server_fd < 0) {
		perror("socket");
		return 1;
	}
	
	// Разрешаем переиспользование адреса
	int opt = 1;
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
		perror("setsockopt");
		close(server_fd);
		return 1;
	}
	
	// Настраиваем адрес сервера
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	server_addr.sin_port = htons(port);
	
	// Привязываем сокет
	if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
		perror("bind");
		close(server_fd);
		return 1;
	}
	
	// Начинаем прослушивание
	if (listen(server_fd, 5) < 0) {
		perror("listen");
		close(server_fd);
		return 1;
	}
	
	// Основной цикл сервера
	while (1) {
		// Принимаем подключение
		client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
		if (client_fd < 0) {
			perror("accept");
			continue;
		}
		
		// Обрабатываем клиента
		while (1) {
			n = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);
			if (n <= 0) {
				break;
			}
			
			buffer[n] = '\0';
			
			// Проверяем команду OFF - завершаем сервер
			if (strcmp(buffer, "OFF") == 0) {
				close(client_fd);
				close(server_fd);
				return 0;  // Завершаем программу
			}
			
			// Сортируем строку
			sort_string(buffer);
			
			// Отправляем отсортированную строку обратно
			send(client_fd, buffer, strlen(buffer), 0);
		}
		
		close(client_fd);
	}
	
	close(server_fd);
	return 0;
}

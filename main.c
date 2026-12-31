
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    char buffer[1024] = {0};

    char *port_env = getenv("PORT");
    int port = port_env ? atoi(port_env) : 5000;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    bind(server_fd, (struct sockaddr *)&address,
         sizeof(address));

    listen(server_fd, 10);

    printf("Server running on port %d\n", port);

    while (1) {
        client_fd = accept(server_fd, NULL, NULL);

        read(client_fd, buffer, sizeof(buffer) - 1);

        char *response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n\r\n"
            "<html><body style='text-align:center;"
            "background:#101827;color:white;"
            "font-family:Arial;padding-top:100px;'>"
            "<h1 style='color:gold;'>"
            "HAPPY NEW YEAR 2027!</h1>"
            "<h2>Welcome to the New Year!</h2>"
            "<p>Wishing you joy, success and happiness!</p>"
            "</body></html>";

        write(client_fd, response, strlen(response));
        close(client_fd);
    }

    close(server_fd);
    return 0;
}

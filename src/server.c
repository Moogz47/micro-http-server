#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <winsock2.h>
    #pragma comment(lib, "ws2_32.lib")
    #define CLOSESOCKET closesocket
#else
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #define CLOSESOCKET close
#endif

#define PORT 8080
#define BUFFER_SIZE 4096

char *read_file(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);

    char *content = (char *)malloc(file_size + 1);
    if (content == NULL) {
        fclose(file);
        return NULL;
    }

    fread(content, 1, file_size, file);
    content[file_size] = '\0';

    fclose(file);
    return content;
}

const char* get_content_type(const char *path) {
    if (strstr(path, ".html")) return "text/html";
    if (strstr(path, ".css")) return "text/css";
    if (strstr(path, ".js")) return "application/javascript";
    if (strstr(path, ".png")) return "image/png";
    if (strstr(path, ".jpg")) return "image/jpeg";
    return "text/plain";
}

int main() {
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed.\n");
        return 1;
    }
#endif

    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    int client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        CLOSESOCKET(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        CLOSESOCKET(server_fd);
        return 1;
    }

    printf("Server is running on http://localhost:%d\n", PORT);
    printf("Waiting for a connection...\n");

while (1) {
    printf("\nWaiting for a connection...\n");

    client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
    if (client_fd < 0) {
        perror("Accept failed");
        continue;
    }

    int bytes_received = recv(client_fd, buffer, BUFFER_SIZE - 1, 0);

    char method[10], path[100];

    sscanf(buffer, "%s %s", method, path);

    char full_path[200];

    if (strcmp(path, "/") == 0) {
        strcpy(full_path, "www/index.html");
    } else {
        sprintf(full_path, "www%s", path);
    }

    printf("Serving file: %s\n", full_path);

    printf("Method: %s, Path: %s\n", method, path);

    if (bytes_received > 0) {
        buffer[bytes_received] = '\0';
        printf("Received request:\n%s\n", buffer);
    }

    char *html = read_file(full_path);

if (html != NULL) {
    char response[BUFFER_SIZE];

    sprintf(response,
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "\r\n",
        get_content_type(full_path),
        (int)strlen(html)
);

    send(client_fd, response, strlen(response), 0);
    send(client_fd, html, strlen(html), 0);

    free(html);
} else {
    const char *html_404 = "<html><body><h1>404 Not Found</h1></body></html>";

    char response_404[BUFFER_SIZE];

    sprintf(response_404,
        "HTTP/1.1 404 Not Found\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: %d\r\n"
        "\r\n"
        "%s",
        (int)strlen(html_404),
        html_404
    );

    send(client_fd, response_404, strlen(response_404), 0);
}

    CLOSESOCKET(client_fd);
}
    CLOSESOCKET(server_fd);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}
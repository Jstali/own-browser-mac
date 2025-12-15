#include <iostream>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

std::string extractTitle(const std::string& html) {
    size_t start = html.find("<title>");
    if (start == std::string::npos) return "";
    start += 7; // Length of "<title>"
    size_t end = html.find("</title>", start);
    if (end == std::string::npos) return "";
    return html.substr(start, end - start);
}

int main() {
    const std::string domain = "example.com";
    const int port = 80;

    // Resolve domain name
    struct hostent* host = gethostbyname(domain.c_str());
    if (!host) {
        std::cerr << "Cannot resolve domain: " << domain << std::endl;
        return 1;
    }

    // Create socket
    int socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        std::cerr << "Could not create socket" << std::endl;
        return 1;
    }

    // Set up server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr = *((struct in_addr*)host->h_addr);

    // Connect to server
    if (connect(socket_desc, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "Connection Error" << std::endl;
        close(socket_desc);
        return 1;
    }

    // Create HTTP GET request
    std::string request = "GET / HTTP/1.1\r\nHost: " + domain + "\r\nConnection: close\r\n\r\n";

    // Send request
    if (send(socket_desc, request.c_str(), request.length(), 0) < 0) {
        std::cerr << "Send Failed" << std::endl;
        close(socket_desc);
        return 1;
    }

    // Receive response
    char buffer[4096];
    std::string response;
    ssize_t bytes_received;
    while ((bytes_received = recv(socket_desc, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[bytes_received] = '\0';
        response += buffer;
    }

    if (bytes_received < 0) {
        std::cerr << "Receive Failed" << std::endl;
        close(socket_desc);
        return 1;
    }

    // Extract the HTML content from the response (crude extraction)
    size_t body_start = response.find("\r\n\r\n");
    if (body_start != std::string::npos) {
        body_start += 4; // Skip the "\r\n\r\n"
        std::string html_content = response.substr(body_start);

        // Extract title
        std::string title = extractTitle(html_content);

        // Display title
        std::cout << "Title: " << title << std::endl;
    } else {
        std::cout << "Could not find HTML content in the response." << std::endl;
    }

    // Close socket
    close(socket_desc);

    return 0;
}
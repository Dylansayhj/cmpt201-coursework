
/*
Questions:

1. What is the address of the server it is trying to connect to?
   IP address: 127.0.0.1
   Port number: 8000

2. Is it UDP or TCP? How do you know?
   It is TCP because socket() uses SOCK_STREAM.

3. Where does the client get the data it sends?
   It gets data from standard input (STDIN_FILENO),
   meaning the user types messages in the terminal.
   We can see this in the read() call.

4. How does the client program end?
   The client reads input from stdin in a while loop.
   The loop continues while read() returns more than 1 byte.
   When read() returns 0 (EOF), or 1, the loop ends.
   If read() returns -1, an error is reported.
   Finally, close(sfd) closes the socket and exit()
   terminates the program.
*/

#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8000
#define BUF_SIZE 64
#define ADDR "127.0.0.1"

#define handle_error(msg)                                                                          \
  do {                                                                                             \
    perror(msg);                                                                                   \
    exit(EXIT_FAILURE);                                                                            \
  } while (0)

int main() {
  struct sockaddr_in addr;
  int sfd;
  ssize_t num_read;
  char buf[BUF_SIZE];

  sfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sfd == -1) {
    handle_error("socket");
  }

  memset(&addr, 0, sizeof(struct sockaddr_in));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);

  if (inet_pton(AF_INET, ADDR, &addr.sin_addr) <= 0) {
    handle_error("inet_pton");
  }

  int res = connect(sfd, (struct sockaddr *)&addr, sizeof(struct sockaddr_in));

  if (res == -1) {
    handle_error("connect");
  }

  while ((num_read = read(STDIN_FILENO, buf, BUF_SIZE)) > 1) {
    if (write(sfd, buf, num_read) != num_read) {
      handle_error("write");
    }

    printf("Just sent %zd bytes.\n", num_read);
  }

  if (num_read == -1) {
    handle_error("read");
  }

  close(sfd);
  exit(EXIT_SUCCESS);
}

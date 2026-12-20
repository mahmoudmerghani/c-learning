#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <wait.h>

int main(void) {
    // int fd = open("out.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    int pipe_fds[2];
    pipe(pipe_fds);

    int pid1 = fork();

    if (pid1 < 0) {
        fprintf(stderr, "Error forking first child process\n");
        exit(EXIT_FAILURE);
    } else if (pid1 == 0) {
        // write(fd, "child", 5);
        
        close(pipe_fds[1]);
        char buf[10];
        
        ssize_t num_of_bytes_read;

        while ((num_of_bytes_read = read(pipe_fds[0], buf, sizeof buf)) > 0) {
            printf("Data read: %.*s\n", (int)num_of_bytes_read, buf);
        }

        if (num_of_bytes_read < 0) {
            fprintf(stderr, "reading error\n");
            exit(EXIT_FAILURE);
        } else if (num_of_bytes_read == 0) {
            printf("End of pipe\n");
            close(pipe_fds[0]);
            exit(EXIT_SUCCESS);
        }
    } else {
        int pid2 = fork();

        if (pid2 < 0) {
            fprintf(stderr, "Error forking second child process\n");
            exit(EXIT_FAILURE);
        } else if (pid2 == 0) {
            close(pipe_fds[0]);
            ssize_t num_of_bytes_written = write(pipe_fds[1], "hello", 5);
            if (num_of_bytes_written < 0) {
                fprintf(stderr, "reading error\n");
                exit(EXIT_FAILURE);
            } else {
                printf("Number of written bytes: %ld\n", num_of_bytes_written);
                close(pipe_fds[1]);
                exit(EXIT_SUCCESS);
            }
        } else {

            close(pipe_fds[0]);
            close(pipe_fds[1]);

            wait(NULL);
            wait(NULL);

        }
    }



}
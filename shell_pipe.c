#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <wait.h>

int main(void) {
    char *cmd1[] = {"ls", ".", NULL};
    char *cmd2[] = {"grep", "temp", NULL};

    
    int pipe_fds[2];
    pipe(pipe_fds);

    int pid1 = fork();

    if (pid1 < 0) {
        fprintf(stderr, "Error forking first child process\n");
        exit(EXIT_FAILURE);
    } else if (pid1 == 0) {
        // write(fd, "child", 5);
        
        close(pipe_fds[1]);
        close(0);
        dup(pipe_fds[0]);
        close(pipe_fds[0]);

        execvp(cmd2[0], cmd2);
        
    } else {
        int pid2 = fork();

        if (pid2 < 0) {
            fprintf(stderr, "Error forking second child process\n");
            exit(EXIT_FAILURE);
        } else if (pid2 == 0) {
            close(pipe_fds[0]);
            close(1);
            dup(pipe_fds[1]);
            close(pipe_fds[1]);

            execvp(cmd1[0], cmd1);
        } else {

            close(pipe_fds[0]);
            close(pipe_fds[1]);

            wait(NULL);
            wait(NULL);

        }
    }



}
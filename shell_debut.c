#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/wait.h>


int main(void){
    //char *line = malloc(1024); peut faire de cette façon aussi mais on evite psk c'est long

    char line [1024 * 4] = {0}; // on initiallise a 0
    char *argv[] = {"ls", "-la", NULL};
    char *env[] = {NULL};
    int pid = -1;

    while (true) {
        printf("?>");
        fgets(line, 1024 * 4, stdin);
        printf("%s\n", line);
        pid = fork();
        printf("pid: %d", pid);
        if (pid == 0){
            execve("/bin/ls", argv, env);

            exit(-1);
        }
        waitpid(pid, NULL, 0);
        //printf("yolo"); 
        
    }    
    return 0;
}
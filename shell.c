#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <stdlib.h>


int main(void){
    

    char line [1024 * 4] = {0}; // on initiallise a 0
    char *argv[64]; //initie les pointer a null 
    int pid;

    while (true) {
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd))) { // recupere le repertoire et l'affiche 
            printf("%s ?>", cwd);
        } else {
            perror("getcwd");
        };

        if (!fgets(line, sizeof(line), stdin)) //on lit la ligne 
            break;
        
        line[strcspn(line, "\n")] = '\0'; // permet de terminer la ligne 
        if (line[0] == '\0')
            continue;

        //initialise les arguments et separe la commande des arguments  
        int argc = 0;
        char *token = strtok(line, " ");
        while (token && argc < 63){ 
            argv[argc++] = token;
            token = strtok(NULL, " ");
        }
        //arrete le tableau 
        argv[argc] = NULL;

        if (argv[0] == NULL)
            continue;

        //gestion des commandes internes et compare les chaine de caractere
        if (strcmp(argv[0], "exit") == 0)
            break;

        if (strcmp(argv[0], "pwd") == 0){
            printf("%s\n", cwd);
            continue;
        }
        //permet de changer de repertoire si pas de chemin specifier on va dans le home si sa n'existe pas erreur 
        if (strcmp(argv[0], "cd") == 0){
            char *path = argv[1];
            if (!path || strcmp(path, "~") == 0)
                chemin = getenv("HOME");

            if (chdir(path) != 0){ 
                perror("cd");

            continue;
        }

        if (strcmp(argv[0], "env") == 0)
        {
            for (char **e = environ; *e; e++)
                printf("%s\n", *e);
            continue;
        }

if (pid == 0)
        {
            if (strchr(argv[0], '/'))
            {
                execve(argv[0], argv, environ);
                perror("nanoshell");
                exit(EXIT_FAILURE);
            }

            char *path_env = getenv("PATH");
            if (!path_env)
                exit(EXIT_FAILURE);

            char *path_copy = strdup(path_env);
            char *dir = strtok(path_copy, ":");

            while (dir)
            {
                char fullpath[PATH_MAX];
                snprintf(fullpath, sizeof(fullpath), "%s/%s", dir, argv[0]);
                execve(fullpath, argv, environ);
                dir = strtok(NULL, ":");
            }

            free(path_copy);
            printf("nanoshell: weird, %s is not here... :/\n", argv[0]);
            exit(EXIT_FAILURE);
        }
        else
        {
            waitpid(pid, NULL, 0);
        }
    }

    return 0;
}
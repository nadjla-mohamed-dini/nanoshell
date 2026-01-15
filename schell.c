#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <stdlib.h>


int main(void){
    

    char line [1024 * 4] = {0}; // on initiallise a 0
    char *argv[64] = {NULL}; //initie les pointer a null 
    int pid = -1;

    while (true) {
        char cwd[1024];
        if (getcwd(cwd, sizeof(cwd)) != NULL) { // recupere le repertoire et l'affiche 
            printf("%s ?>", cwd);
        } else {
            perror("getcwd() error");
        };

        if (!fgets(line, sizeof(line), stdin) ){ //on lit la ligne 
            break;
        }
        
        
        line[strcspn(line, "\n")] = '\0'; // permet de terminer la ligne 


        //initialise les arguments et separe la commande des arguments  
        int i = 0;
        char *cmd = strtok(line, " ");
        while (cmd != NULL && i < 63){ 
            argv[i++] = cmd;
            cmd = strtok(NULL, " ");
        }
        //arrete le tableau 
        argv[i] = NULL;

        //gestion des commandes internes et compare les chaine de caractere
        if (strcmp(argv[0], "exit") == 0){ 
            break;
        }
        if (strcmp(argv[0], "pwd") == 0){
            printf("%s\n", cwd);
            continue;
        }
        //permet de changer de repertoire si pas de chemin specifier on va dans le home si sa n'existe pas erreur 
        if (strcmp(argv[0], "cd") == 0){
            char *chemin = argv[1];
            if (chemin == NULL){
                chemin = getenv("HOME");
            }
            if (chdir(chemin) == -1){ 
                perror("cd");
            }
            continue;
        }
        pid = fork();
        if (execvp(argv[0], argv) == -1){
            perror("commande inconnue");
            exit(EXIT_FAILURE);

        }
        waitpid(pid, NULL, 0);
    }
    return 0;
}
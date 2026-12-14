#include "../include/config.h"
#include "../include/arquivo.h"

int CreateFile(List *l, int c, char *filename){
    FILE *file = NULL;
    char name[64];
    char path[128];

    strcpy(name, filename);

    char *dot = strrchr(name, '.');
    if (dot == NULL) strcat(name, ".md");

    char *slash = strrchr(name, '/');
    if (slash == NULL) {
        snprintf(path, sizeof(path), "created-files/%s", name);
    } else {
        snprintf(path, sizeof(path), "%s", name);
    }

    printf("filename: %s\n", path);
    
    file = fopen(path, "w");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    fprintf(file, "To-do-list\n");
    
    for (int i = 0; i < c; i++){
        char *box_x = l->cbx_status[i] ? "x" : " ";
        char *strike = l->cbx_status[i] ? "~~" : "";
        fprintf(file, "\n[%s] %s%s%s", box_x, strike, l->itens[i], strike);
    }
    fclose(file);

    return 0;
}
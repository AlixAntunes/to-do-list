#include "../include/config.h"
#include "../include/arquivo.h"

int CreateFile(List *l, int c, char *filename){
    FILE *file = NULL;

    char *dot = strrchr(filename, '.');
    if (dot == NULL) strcat(filename, ".md");

    printf("filename: %s\n", filename);
    file = fopen(filename, "w");

    if(!file) {
        puts("Error opening file");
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
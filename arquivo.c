#include "config.h"
#include "arquivo.h"

int CreateFile(List *l, int c, char *filename){
    FILE *file = NULL;

    // nome de arquivo personalizado
    //char filename[20] = "";

     // abre janela pedindo pra inserir o nome do arquivo
    /*InitWindow(200, 50, "Nome do arquivo");
    SetTargetFPS(60);
    bool open = true;

    while (!WindowShouldClose() && open){
        BeginDrawing();
            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
            GuiSetStyle(DEFAULT, TEXT_SIZE, 20); 
            
            GuiTextBox((Rectangle){10, 10, 180, 30}, filename, 16, true);
            
            if ((IsKeyPressed(KEY_ENTER))|| (IsKeyPressed(KEY_KP_ENTER))){
               if(filename[0] != '\0') open = 0;
            }

        EndDrawing();
    }
    CloseWindow(); */

    char *dot = strrchr(filename, '.');
    if (dot == NULL) strcat(filename, ".md");

    printf("filename: %s\n", filename);
    file = fopen(filename, "w");

    if(!file) {
        puts("Error opening file");
    }

    // char title[20];
    // size_t pos = (size_t)(dot - filename - 1);

    // strncpy(title, filename, pos);
    fprintf(file, "To-do-list\n");
    
    for (int i = 0; i < c; i++){
        char *box_x = l->cbx_status[i] ? "x" : " ";
        char *strike = l->cbx_status[i] ? "~~" : "";
        fprintf(file, "\n[%s] %s%s%s", box_x, strike, l->itens[i], strike);
    }
    fclose(file);

    return 0;
}
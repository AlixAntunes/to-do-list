/*
melhorias
- suporte para caracteres especiais
- nomear arquivo
- carregar arquivo para a interface do bloco
- permitir alterações
- apagar itens tchados (com botão)
*/

#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "styles/candy/style_candy.h"

#define NUM_ITENS   6
#define TEXT_LENGHT 16

#define REDISH (Color){179, 72, 72, 255}

typedef struct {
    bool cbx_status[NUM_ITENS]; 
    bool enter_status[NUM_ITENS]; 
    char itens[NUM_ITENS][TEXT_LENGHT];
}List;

int WriteIten(List *l, char *text, int *c){
    strcpy(l->itens[*c],text);
    strcpy(text, "");               
    l->enter_status[*c] = true;
    *c = *c + 1;
}

int CreateFile(List *l, int c){
    FILE *file;

    /* nome de arquivo personalizado
    char filename[16];
    int c;

     // abre janela pedindo pra inserir o nome do arquivo
         ........ 
    */

    file = fopen("to-do-list.md", "w");
    
    fprintf(file, "To-do-list");

    for (int i = 0; i < c; i++){
        char *box_x = l->cbx_status[i] ? "x" : " ";
        char *strike = l->cbx_status[i] ? "~~" : "";
        fprintf(file, "\n[%s] %s%s%s", box_x, strike, l->itens[i], strike);
    }
    fclose(file); 

    return false;
}

int main()
{
    const int size_with_btn = NUM_ITENS+1;
    const int screenWidth = 300;
    const int font = screenWidth/10;
    const int spacing = screenWidth/5;
    const int pos = screenWidth/10;
    const int screenHeight = size_with_btn*font*2+spacing;
    const int lst_h = screenWidth/8;
    const int lst_w = screenWidth/1.56;
    const int btn_h = lst_h;
    const int btn_w = lst_w;
    bool btn_status = false;

    InitWindow(screenWidth, screenHeight, "Bloquinho >-<");
    GuiLoadStyleCandy();
    SetTargetFPS(60);

    int line = 0; 
    int temp = 0;

    bool tbx_edit = true;
    char tbx_text[TEXT_LENGHT] = "";

    bool open = true;

    List list = {
        .cbx_status   = {false},
        .enter_status = {false},
    };

    while (!WindowShouldClose() && open)   
    {
        BeginDrawing();

            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
            GuiSetStyle(DEFAULT, TEXT_SIZE, font); 
            
            for(int i=0;i<=temp; i++){

                // checkbox
                GuiCheckBox((Rectangle){ pos, pos + i*spacing, lst_h, lst_h }, NULL, &list.cbx_status[i]);

                // caixa de texto
                if(line<NUM_ITENS){
                    GuiTextBox((Rectangle){pos + screenWidth*0.15, pos+line*spacing, lst_w, lst_h }, tbx_text, TEXT_LENGHT, tbx_edit);
                    temp = line;
                }

                // mostra o item escrito
                if(list.enter_status[i] && i<line){
                    GuiLabel((Rectangle){ pos + screenWidth*0.15, pos + i*spacing, lst_w, lst_h }, list.itens[i]);
                }

                // tachado
                if(list.cbx_status[i] && list.enter_status[i]){
                    int strike_lenght = font*2 + (strlen(list.itens[i])-1)*font/2;          
                    DrawLine(pos+screenWidth*0.15, (pos+i*spacing)+lst_h/1.75, pos+strike_lenght,  (pos+i*spacing)+lst_h/1.75, REDISH);
                }
            }

            // escreve o item
            if ((IsKeyPressed(KEY_ENTER))|| (IsKeyPressed(KEY_KP_ENTER)) && (line < NUM_ITENS))
                WriteIten(&list, &tbx_text, &line);

            btn_status = GuiButton((Rectangle){screenWidth/2-btn_w/2, pos + NUM_ITENS*spacing,btn_w, btn_h}, "Criar arquivo");
            if (btn_status) open = CreateFile(&list, line);

        EndDrawing();
        
    }

    CloseWindow();    

    return 0;
}
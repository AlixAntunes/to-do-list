/*
melhorias
- suporte para caracteres especiais
- ~~nomear arquivo~~
- carregar arquivo para a interface do bloco
- permitir alterações
- apagar itens tchados (com botão)
*/

#define RAYGUI_IMPLEMENTATION
#include "config.h"
#include "styles/candy/style_candy.h"
#include "arquivo.h"

int WriteIten(List *l, char *text, int *c){
    strcpy(l->itens[*c],text);
    strcpy(text, "");               
    l->enter_status[*c] = true;
    *c = *c + 1;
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

    bool janela_1 = true;
    bool janela_2 = false;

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
                WriteIten(&list, tbx_text, &line);

            btn_status = GuiButton((Rectangle){screenWidth/2-btn_w/2, pos + NUM_ITENS*spacing,btn_w, btn_h}, "Criar arquivo");
            //printf("\n\nbnt_status = %d\n", btn_status);
            if(btn_status) janela_2 = true;

            if (janela_2){ 
                // Desenha um fundo semitransparente opcional
                tbx_edit = false;
                DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.4f));
                char filename[20];
                int btnAtivo = -1;
                
                // Janela flutuante com caixa de texto embutida
                GuiSetStyle(DEFAULT, TEXT_SIZE, font-6); 
                int open_2 = GuiTextInputBox(
                    (Rectangle){ screenWidth*0.105, screenHeight*0.2, screenWidth-spacing, 150 },
                    "Novo Arquivo",
                    "Digite o nome do arquivo:",
                    filename,         
                    20,                
                    "Criar;Cancelar",  
                    &btnAtivo,         
                    NULL   
                );
            
               if(btnAtivo == 1) {
                printf("Open_2: %d\n", open_2);
                open = CreateFile(&list, line, filename);
               }
            }

        EndDrawing();
    }
    CloseWindow();    

    

    return 0;
}
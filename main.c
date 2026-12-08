#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "styles/candy/style_candy.h"

#define NUM_ITENS   4
#define TEXT_LENGHT 12

#define REDISH (Color){179, 72, 72, 255}

typedef struct {
    bool cbx_status[NUM_ITENS]; // declarar falses na main  
    bool enter_status[NUM_ITENS]; // declarar falses na main
    char itens[NUM_ITENS][TEXT_LENGHT];
}List;


int main()
{
    const int screenWidth = 200;
    const int font_size = screenWidth/10;

    const int spacing = screenWidth/5;
    const int position = screenWidth/10;

    const int screenHeight = NUM_ITENS*font_size*2+spacing;

    InitWindow(screenWidth, screenHeight, "Bloquinho >-<");
    GuiLoadStyleCandy();
    SetTargetFPS(60);

    const int list_h = screenWidth/8;
    const int list_w = screenWidth/2.6;

    int cbx_count = 0; 
    
    bool tbx_edit = true;
    char tbx_text[TEXT_LENGHT] = "";

    int temp = 0;

    List list = {
        .cbx_status   = {false},
        .enter_status = {false}
    };

    while (!WindowShouldClose())   
    {
        
        BeginDrawing();

            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
            GuiSetStyle(DEFAULT, TEXT_SIZE, font_size); 
            
            for(int i=0;i<=temp; i++){
                GuiCheckBox((Rectangle){ position, position + i*spacing, list_h, list_h }, NULL, &list.cbx_status[i]);
                if(cbx_count<NUM_ITENS){
                    GuiTextBox((Rectangle){position + screenWidth*0.15, position+cbx_count*spacing, screenWidth/1.56, list_h }, tbx_text, TEXT_LENGHT, tbx_edit);
                    temp = cbx_count;
                }

                if(list.enter_status[i] && i<cbx_count){
                    GuiLabel((Rectangle){ position + screenWidth*0.15, position + i*spacing, list_w, list_h }, list.itens[i]);
                }

                if(list.cbx_status[i] && list.enter_status[i]){
                    // desenha o tachado

                    /*   PA 
                    int a_1 = font_size*2;
                    int r = font_size/2;
                    int n = strlen(list.itens[i]);
                    int a_strlen = a_1 + (n-1)*r;
                    int strike_lenght = a_strlen;*/

                    int strike_lenght = font_size*2 + (strlen(list.itens[i])-1)*font_size/2;
                
                    DrawLine(position+screenWidth*0.15, (position+i*spacing)+list_h/1.75, position+strike_lenght,  (position+i*spacing)+list_h/1.75, REDISH);
                }
            }
            
            if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) && cbx_count < NUM_ITENS){
                strcpy(list.itens[cbx_count],tbx_text);
                strcpy(tbx_text, "");               
                list.enter_status[cbx_count] = true; 
                cbx_count++;                         
            }

        EndDrawing();
        
    }

    CloseWindow();    

    return 0;
}
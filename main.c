#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "styles/candy/style_candy.h"

#define NUM_ITENS   6
#define TEXT_LENGHT 12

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

int main()
{
    const int screenWidth = 200;
    const int font = screenWidth/10;
    const int spacing = screenWidth/5;
    const int pos = screenWidth/10;
    const int screenHeight = NUM_ITENS*font*2+spacing;
    const int list_h = screenWidth/8;
    const int list_w = screenWidth/2.6;

    InitWindow(screenWidth, screenHeight, "Bloquinho >-<");
    GuiLoadStyleCandy();
    SetTargetFPS(60);

    int line = 0; 
    int temp = 0;

    bool tbx_edit = true;
    char tbx_text[TEXT_LENGHT] = "";

    List list = {
        .cbx_status   = {false},
        .enter_status = {false}
    };

    while (!WindowShouldClose())   
    {
        BeginDrawing();

            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
            GuiSetStyle(DEFAULT, TEXT_SIZE, font); 
            
            for(int i=0;i<=temp; i++){
                GuiCheckBox((Rectangle){ pos, pos + i*spacing, list_h, list_h }, NULL, &list.cbx_status[i]);

                if(line<NUM_ITENS){
                    GuiTextBox((Rectangle){pos + screenWidth*0.15, pos+line*spacing, screenWidth/1.56, list_h }, tbx_text, TEXT_LENGHT, tbx_edit);
                    temp = line;
                }

                if(list.enter_status[i] && i<line){
                    GuiLabel((Rectangle){ pos + screenWidth*0.15, pos + i*spacing, list_w, list_h }, list.itens[i]);
                }

                if(list.cbx_status[i] && list.enter_status[i]){
                    int strike_lenght = font*2 + (strlen(list.itens[i])-1)*font/2;          
                    DrawLine(pos+screenWidth*0.15, (pos+i*spacing)+list_h/1.75, pos+strike_lenght,  (pos+i*spacing)+list_h/1.75, REDISH);
                }
            }

            if ((IsKeyPressed(KEY_ENTER))|| (IsKeyPressed(KEY_KP_ENTER)) && (line < NUM_ITENS))
                WriteIten(&list, &tbx_text, &line);

        EndDrawing();
        
    }

    CloseWindow();    

    return 0;
}
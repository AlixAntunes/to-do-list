//gcc main.c -o bloco -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

/*
Falta fazer:
[] fazer um struct para organizar os lista e seus índices
    typedef struct{
        int num;
        char value[20][64];
    }Lista;

    ...
[] arrumar os nomes das variáveis
[] dependencia das medidas e tamanho da tela <--
[] fazer em funções
*/


#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#include "styles/candy/style_candy.h"

#define NUM_ITENS   4
#define TEXT_LENGHT 64

int main()
{
    const int screenWidth = 200;
    const int screenHeight = 200;

    InitWindow(screenWidth, screenHeight, "Bloquinho >-<");
    GuiLoadStyleCandy();
    SetTargetFPS(60);

    const int spacing = screenWidth/5;
    const int position = screenWidth/10;

    const int list_h = screenWidth/8;
    const int list_w = screenWidth/2.6;

    int cbx_count = 0; 
    bool cbx_status[NUM_ITENS] = {false};

    bool tbx_edit = true;
    char tbx_text[TEXT_LENGHT] = "";

    char lista[NUM_ITENS][TEXT_LENGHT];
    bool written[NUM_ITENS] = {false};


    int x = 0;

    
    while (!WindowShouldClose())   
    {
        
        BeginDrawing();

            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR))); 
            
            for(int i=0;i<=x; i++){
                GuiCheckBox((Rectangle){ position, position+i*spacing, list_h, list_h }, NULL, &cbx_status[i]);
                if(cbx_count<NUM_ITENS){
                    //if (GuiTextBox((Rectangle){position+30, position+cbx_count*spacing, 128, list_h }, tbx_text, 128, tbx_edit)) tbx_edit = !tbx_edit;
                    GuiTextBox((Rectangle){position+30, position+cbx_count*spacing, 128, list_h }, tbx_text, 128, tbx_edit);
                    x = cbx_count;
                }
                    if(written[cbx_count] == true && i<cbx_count){
                    GuiLabel((Rectangle){ position+30, position+i*spacing, list_w, list_h }, lista[i]);
                }
            }
            
            if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) && cbx_count < 20){
                strcpy(lista[cbx_count],tbx_text);
                strcpy(tbx_text, "");
                if (cbx_count<NUM_ITENS) cbx_count++;                // se eu trocar
                written[cbx_count] = true;  // essas linhas ele não funciona (não passa no laço if(written[])) e eu não entendi o porq             
            }

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}

//------------------------------------------------------------------------------------
// Controls Functions Definitions (local)
//------------------------------------------------------------------------------------
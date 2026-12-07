#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

int main()
{
    // Initialization
    //---------------------------------------------------------------------------------------
    int screenWidth = 200;
    int screenHeight = 200;

    InitWindow(screenWidth, screenHeight, "Bloquinho >-<");

    bool CheckBoxChecked[20] = {false};

    bool tbx_edit = false;
    char tbx_nota[64] = "";
    char itens[20][64];

    bool is_nota[20] = {false};

    int cbx_count = 0; //checbxox counter
    const int cbx_size = 25;
    int cbx_x = 25;
    int cbx_y = 25;
 
    const int fix_spacing = 40;

    SetTargetFPS(60);
    
    while (!WindowShouldClose())   
    {
        
        BeginDrawing();

            ClearBackground(GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR))); 

            // raygui: controls drawing
            //----------------------------------------------------------------------------------
            for(int i=0;i<=cbx_count; i++){
                GuiCheckBox((Rectangle){ cbx_x, cbx_y+i*fix_spacing, cbx_size, cbx_size }, NULL, &CheckBoxChecked[i]);
                if(is_nota[cbx_count] == true && i<cbx_count){
                    GuiLabel((Rectangle){ cbx_x+30, cbx_y+i*fix_spacing, 64, cbx_size }, itens[i]);
                }
            }
            
            if (GuiTextBox((Rectangle){cbx_x+30, cbx_y+cbx_count*fix_spacing, 128, cbx_size }, tbx_nota, 128, tbx_edit)) tbx_edit = !tbx_edit;
            
            if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) && cbx_count < 20){
                strcpy(itens[cbx_count],tbx_nota);
                strcpy(tbx_nota, "");
                cbx_count++;                // se eu trocar
                is_nota[cbx_count] = true;  // essas linhas ele não funciona (não passa no laço if(is_nota[])) e eu não entendi o porq             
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


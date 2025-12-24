#include "raylib.h"

int main() {
    InitWindow(1280, 720, "Primeiros Passos");


    Texture sprite, bg;
    bg = LoadTexture("./bg.png");
    sprite = LoadTexture("./sprite.png");
    float posx = -sprite.width;

    while (!WindowShouldClose())
    {

        posx +=0.6f;
        
        if(posx >= 1280){
            posx = -sprite.width;
        };

        BeginDrawing();

        // 1. Limpa a tela com uma cor (ex: Preto ou Azul Escuro)
        ClearBackground(BLACK); 

        // 2. Desenha o que você quer
        DrawText("Hello World", 50, 100, 30, WHITE);
  
        DrawTexture(bg,0,0,WHITE);
        DrawTexture(sprite,posx,530 - sprite.height,WHITE);
      

        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}
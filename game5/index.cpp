#include "raylib.h"
#include <vector>
#include <string>
#include <iostream>
using namespace std;


class Player{
    public:
    Vector2 vel = {0,0};
    Rectangle corpo;
    int direcao = 1;
    bool noChao = false;
    float dashTime = 0;
    float dashCooldown = 0.0f;

    //ANIMAÇÃO
    Texture2D skinIdle;
    Texture2D skinRun;
    Texture2D skinAttack_1;
    Texture2D skinJump;
    Rectangle frameRec;

    Texture2D* skinAtual;


    float escala = 2.5f;
    int frameAtual = 0;
    float tempoAnimacao = 0.0f;
    int totalFrames = 6;


    
    void Carregar() {
        skinIdle = LoadTexture("./assets/samurai/idle.png");
        skinRun = LoadTexture("./assets/samurai/run.png");
        skinAttack_1 = LoadTexture("./assets/samurai/attack_1.png");
        skinJump = LoadTexture("./assets/samurai/run.png");
        skinAtual = &skinIdle;
        frameRec = { 0.0f, 0.0f, (float)skinIdle.width / 6, (float)skinIdle.height };
    }

    void Textura(){
        corpo = { 512, 500, 40, 40 };
    }

    void Atualizar(){
        int movendo = 0;
        //MOVIMENTAÇÃO

      
            if(dashTime <= 0 ){
                if(IsKeyDown(KEY_D)){
                    corpo.x += 6;
                    direcao =1;
                      if(noChao){movendo = 1;}
                    
                }else if(IsKeyDown(KEY_A)){
                    corpo.x -= 6;
                    direcao = -1;
                   if(noChao){movendo = 1;}
                }else if(noChao){
                    movendo = 0;
                    
                }
            }
        
        

        if (IsKeyDown(KEY_W) && noChao)
        {
            vel.y += -15;
            noChao = false;
           
        }
        
        if(!noChao){
             movendo = 2;
            vel.y += 0.8f;
        }

        corpo.y += vel.y;



        //DASH
        if(IsKeyDown(KEY_LEFT_SHIFT) && dashCooldown <= 0){
            
            dashTime = 0.2f;
            dashCooldown = 1.5f;
            vel.y = 0;
        }

        if(dashTime > 0){
            corpo.x += 15 * direcao;
            dashTime -= GetFrameTime();
            
        }
        cout << dashTime;
        //SKIN

        if(movendo == 1){
            skinAtual = &skinRun;
            totalFrames = 8;
        }else if(movendo == 0){
              skinAtual = &skinIdle;
               totalFrames = 6;
        }else if(movendo == 2){
            skinAtual = &skinJump;
            totalFrames = 8;
        }

        float larguraDoBoneco = (float)skinAtual->width / totalFrames;
        tempoAnimacao += GetFrameTime();
        if (tempoAnimacao >= 0.18f) {
            tempoAnimacao = 0;
            frameAtual++;
            // Se o frame atual passar do limite da skin que estamos usando agora, volta pro zero
            if (frameAtual >= totalFrames) frameAtual = 0;
        }


        float alturaEscalonada = skinAtual->height * escala;
        if (corpo.y >= 540 - alturaEscalonada) { 
            corpo.y = 540 - alturaEscalonada; 
            vel.y = 0;
            noChao = true;
        }
  
    }

        void Desenhar() {
            float larguraFrame = (float)skinAtual->width / totalFrames;

            Rectangle source = { 
                (float)frameAtual * larguraFrame, 
                0, 
                larguraFrame * direcao, // Inverte aqui
                (float)skinAtual->height 
            };

            Rectangle dest = { 
                corpo.x, 
                corpo.y, 
                larguraFrame * escala, 
                (float)skinAtual->height * escala 
            };

            DrawTexturePro(*skinAtual, source, dest, { 0, 0 }, 0.0f, WHITE);
            DrawRectangleLinesEx(corpo, 2, LIME);
        }


    
}; 


int main(){
    InitWindow(1280,650,"SAMURIA 000.001");
    SetTargetFPS(60);

    Player samurai;
    samurai.Textura();
    samurai.Carregar();

    while (!WindowShouldClose())
    {
        samurai.Atualizar();

        //DESENHAR

        BeginDrawing();
        ClearBackground(WHITE);

        //CHao

             DrawRectangle(0, 540, 1024, 60, DARKGREEN);
            samurai.Desenhar();
            

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
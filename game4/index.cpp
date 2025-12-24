#include "raylib.h"
#include <vector>

using namespace std;


class Player{
    public:
    Vector2 vel = {0, 0}; // X é horizontal, Y é vertical
    Rectangle corpo;
    int direcao = 1;
    bool nochao = false;
    float dashTime = 0;
    float ataqueTime = 0;
    int xp = 0;
    
    //ANIMAÇÃO
    Texture2D skinIdle;
    Texture2D skinRun;
    Rectangle frameRec;

    Texture2D* skinAtual;

    float escala = 2.5f;
    int frameAtual = 0;
    float tempoAnimacao = 0.0f;
    int totalFrames = 6;

    void Carregar() {
        skinIdle = LoadTexture("./assets/samurai/idle.png");
        skinRun = LoadTexture("./assets/samurai/run.png");
        skinAtual = &skinIdle;
        frameRec = { 0.0f, 0.0f, (float)skinIdle.width / 6, (float)skinIdle.height };
    }

   void Textura(){
        corpo = { 512, 500, 40, 40 };
    }

    void Atualizar() {
    // 1. DESCOBRIR O ESTADO (Andando ou Parado)
    bool movendo = false; // Criamos essa variável para saber se alguma tecla está apertada

    if (dashTime <= 0) {
        if (IsKeyDown(KEY_D)) { 
            corpo.x += 6; 
            direcao = 1; 
            movendo = true; 
        }
        else if (IsKeyDown(KEY_A)) { 
            corpo.x -= 6; 
            direcao = -1; 
            movendo = true; 
        }
    }

    // 2. AJUSTAR A SKIN E O TOTAL DE FRAMES
    if (movendo) {
        skinAtual = &skinRun;
        totalFrames = 8; // <--- COLOQUE AQUI O NÚMERO EXATO DE BONECOS DA CORRIDA
    } else {
        skinAtual = &skinIdle;
        totalFrames = 6; // <--- COLOQUE AQUI O NÚMERO EXATO DE BONECOS PARADO
    }

    // 3. CALCULAR A LARGURA DE UM BONECO (DINÂMICO)
    float larguraDoBoneco = (float)skinAtual->width / totalFrames;

    // 4. RODAR O TIMER DA ANIMAÇÃO
    tempoAnimacao += GetFrameTime();
    if (tempoAnimacao >= 0.1f) {
        tempoAnimacao = 0;
        frameAtual++;
        // Se o frame atual passar do limite da skin que estamos usando agora, volta pro zero
        if (frameAtual >= totalFrames) frameAtual = 0;
    }

    // 5. AJUSTAR O PULO E GRAVIDADE (Sem mudar nada, apenas mantendo a ordem)
    if (IsKeyDown(KEY_W) && nochao) {
        vel.y = -15;
        nochao = false;
    }

    if (!nochao) vel.y += 0.8f;
    corpo.y += vel.y;

    // 6. CHÃO (Ajustado para o tamanho com escala)
    float alturaEscalonada = skinAtual->height * escala;
    if (corpo.y >= 540 - alturaEscalonada) { 
        corpo.y = 540 - alturaEscalonada; 
        vel.y = 0;
        nochao = true;
    }
};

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
}

};




int main(){
    InitWindow(1280,650,"NinjaGO");
    SetTargetFPS(60);
    
    Player jogador;
    jogador.Textura();
    jogador.Carregar();
    while (!WindowShouldClose())
    {
        jogador.Atualizar();
        
        BeginDrawing();
            ClearBackground(GRAY);

         // Chão
            DrawRectangle(0, 540, 1024, 60, DARKGREEN);
            jogador.Desenhar();


        EndDrawing();

    }

    CloseWindow();
    return 0;
    
}
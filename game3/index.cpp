#include "raylib.h"
#include <vector>

using namespace std;

// --- ESTRUTURAS ---
class Inimigo {
public:
    Rectangle rect;
    bool ativo = true;

    Inimigo(float x, float y) {
        rect = { x, y, 40, 40 };
    }

    void Atualizar(Vector2 posJogador) {
        if (rect.x < posJogador.x) rect.x += 2.0f;
        else rect.x -= 2.0f;
    }
};

class Ninja {
public:
    Rectangle corpo;
    Vector2 vel = {0, 0};
    int direcao = 1; 
    bool noChao = false;
    float dashTimer = 0;
    float ataqueTimer = 0;
    int pontos = 0;

    Ninja() {
        corpo = { 512, 500, 40, 40 };
    }

    void Atualizar() {
        // Movimento Horizontal
        if (dashTimer <= 0) {
            if (IsKeyDown(KEY_D)) { corpo.x += 6; direcao = 1; }
            else if (IsKeyDown(KEY_A)) { corpo.x -= 6; direcao = -1; }
        }

        // Pulo (W)
        if (IsKeyPressed(KEY_W) && noChao) {
            vel.y = -13;
            noChao = false;
    
        }

        // Dash (SHIFT)
        if (IsKeyPressed(KEY_LEFT_SHIFT) && dashTimer <= 0) {
            dashTimer = 0.2f;
            vel.y = 0;
        }

        if (dashTimer > 0) {
            corpo.x += 15 * direcao;
            dashTimer -= GetFrameTime();
        } else {
            vel.y += 0.6f; // Gravidade
        }

        // Ataque (Botão Esquerdo Mouse)
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) ataqueTimer = 0.2f;
        if (ataqueTimer > 0) ataqueTimer -= GetFrameTime();

        corpo.y += vel.y;

        // Chão
        if (corpo.y >= 500) {
            corpo.y = 500;
            vel.y = 0;
            noChao = true;
        }
    }

    void Desenhar() {
        // Corpo do Ninja (SKYBLUE se estiver no dash, BLACK se normal)
        DrawRectangleRec(corpo, (dashTimer > 0) ? SKYBLUE : BLACK);
        
        // Katana
        if (ataqueTimer > 0) {
            float katanaX = (direcao == 1) ? (corpo.x + 40) : (corpo.x - 40);
            DrawRectangle(katanaX, corpo.y + 10, 40, 10, GOLD);
        }
    }
};

// --- FUNÇÃO PARA O HUD DE TECLAS ---
void DesenharHUDTeclas() {
    // Função auxiliar interna para desenhar cada tecla
    auto DesenharBotao = [](int x, int y, int w, int h, const char* texto, bool ativo) {
        DrawRectangle(x, y, w, h, ativo ? YELLOW : DARKGRAY);
        DrawText(texto, x + (w/4), y + (h/4), 20, ativo ? BLACK : WHITE);
    };

    // Teclas de Movimento (WASD)
    DesenharBotao(100, 50,  40, 40, "W", IsKeyDown(KEY_W));
    DesenharBotao(50,  100, 40, 40, "A", IsKeyDown(KEY_A));
    DesenharBotao(100, 100, 40, 40, "S", IsKeyDown(KEY_S));
    DesenharBotao(150, 100, 40, 40, "D", IsKeyDown(KEY_D));

    // Tecla de Dash
    DesenharBotao(50, 150, 140, 40, "SHIFT (DASH)", IsKeyDown(KEY_LEFT_SHIFT));

    // Tecla de Ataque (Mouse)
    DrawCircle(240, 100, 30, IsMouseButtonDown(MOUSE_LEFT_BUTTON) ? YELLOW : DARKGRAY);
    DrawText("BATER", 215, 140, 15, WHITE);
}

int main() {
    InitWindow(1024, 600, "Ninja Teclas HUD");
    SetTargetFPS(60);

    Ninja jogador;
    vector<Inimigo> inimigos;
    float timerSpawn = 0;

    while (!WindowShouldClose()) {
        // Spawn de inimigos
        timerSpawn += GetFrameTime();
        if (timerSpawn > 2.0f) {
            inimigos.push_back(Inimigo(GetRandomValue(0, 1) == 0 ? -50 : 1050, 500));
            timerSpawn = 0;
        }

        jogador.Atualizar();

        // Lógica de colisão e atualização dos inimigos
        for (int i = 0; i < inimigos.size(); i++) {
            if (!inimigos[i].ativo) continue;
            inimigos[i].Atualizar({jogador.corpo.x, jogador.corpo.y});

            // Se o ninja atacar o inimigo
            if (jogador.ataqueTimer > 0) {
                float kX = (jogador.direcao == 1) ? (jogador.corpo.x + 40) : (jogador.corpo.x - 40);
                Rectangle hitboxKatana = { kX, jogador.corpo.y, 40, 40 };
                if (CheckCollisionRecs(hitboxKatana, inimigos[i].rect)) {
                    inimigos[i].ativo = false;
                    jogador.pontos++;
                }
            }
        }

        BeginDrawing();
            ClearBackground(GRAY);
            
            // Chão
            DrawRectangle(0, 540, 1024, 60, DARKGREEN);
            
            // Inimigos
            for (auto& inimigo : inimigos) {
                if (inimigo.ativo) DrawRectangleRec(inimigo.rect, MAROON);
            }

            jogador.Desenhar();
            DesenharHUDTeclas(); // <--- CHAMA O HUD DE TECLAS AQUI

            DrawText(TextFormat("SCORE: %i", jogador.pontos), 850, 50, 30, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
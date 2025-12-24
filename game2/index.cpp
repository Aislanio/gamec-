#include "raylib.h"
#include <conio.h>
#include <string>
#include <iostream> // Importante para entrada e saída
using namespace std;


class Jogador {
public:
    // Atributos (Dados)
    float x, y;
    float velocidade;
    Color cor;

    // Construtor (Função que nasce com o objeto para configurar os dados iniciais)
    Jogador(float posX, float posY, float vel, Color c) {
        x = posX;
        y = posY;
        velocidade = vel;
        cor = c;
    }

    // Métodos (Comportamentos)
    void Atualizar() {
        if (IsKeyDown(KEY_RIGHT)) x += velocidade;
        if (IsKeyDown(KEY_LEFT))  x -= velocidade;
        if (IsKeyDown(KEY_UP))    y -= velocidade;
        if (IsKeyDown(KEY_DOWN))  y += velocidade;
    }

    void Desenhar() {
        DrawCircle(x, y, 30, cor);
    }
};

//funções 
int texturas();
void detectarTecla();

int main(){
    InitWindow(1020,650,"Jogo 1");
    SetTargetFPS(60);


   Jogador heroi(510, 325, 5.0f, BLUE);
   Jogador inimigo(100, 100, 2.0f, RED);
    //TEXTURAS
    texturas();

    

    while (!WindowShouldClose()){
        heroi.Atualizar();


        BeginDrawing();
            ClearBackground(RAYWHITE);
            
            heroi.Desenhar();
            inimigo.Desenhar();
            
        EndDrawing();

    };
    return 0;
}


int texturas(){


    return 0;
}

void detectarTecla(){
   
     if (IsKeyPressed(KEY_A)){

            
    }
        
    
    
}





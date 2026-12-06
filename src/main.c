#include <stdio.h>
#include <raylib.h>
#include "car.h"
#include "pista.h"
#include <raymath.h>


typedef enum {
    INICIO,
    CORRENDO,
    SAIR
} ESTADO;

int main(void) {
    int larguraTela = 1280; // Inverti os nomes para ficar claro (1280 = largura, 768 = altura)
    int alturaTela = 768;

    carro car1;
    Pista pista1;

    InitWindow(larguraTela, alturaTela, "teste");
    SetTargetFPS(60);

    InicializarCarro(&car1, larguraTela, alturaTela);
    InicializarPista(&pista1, "Assets/PNG/pista.png", "Assets/PNG/pista_mascara.png", 2.0);
    Camera2D camera = {
                .offset = (Vector2){larguraTela / 2, alturaTela / 2},
                .target = (Vector2){car1.posx, car1.posy},
                .rotation = 0,
                .zoom = 1.0,
            };
    car1.rotacao_carro = -45.0f;

    ESTADO estadoatual = INICIO;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        
        if(estadoatual == CORRENDO){
        float oldX = car1.posx, oldY = car1.posy;
        AtualizarCarro(&car1, dt);
        AtualizarPista(&pista1, &car1, oldX, oldY, dt);
        camera.target = (Vector2){car1.posx, car1.posy};
        }

        BeginDrawing();

           if(estadoatual == INICIO){
                DrawText("Pressione ENTER para começar a correr", larguraTela/2, alturaTela/2, 20, WHITE);
                if(IsKeyPressed(KEY_ENTER)){
                    estadoatual = CORRENDO;
                if(IsKeyPressed(KEY_BACKSPACE)){
                    estadoatual == SAIR;
                }
                }
            }
            if(estadoatual == CORRENDO){
            ClearBackground(BLACK);
            BeginMode2D(camera);
            DesenharPista(pista1);
            DesenharCarro(car1);
            }
            if(estadoatual == SAIR){
                DrawText("Deseja mesmo sair do jogo?", larguraTela/2, alturaTela/2, 20, WHITE);
            // Draw start page buttons
                Rectangle backButtonRect = { larguraTela / 2 - 50, alturaTela - 60, 150, 40 };
                DrawRectangleRec(backButtonRect, BEIGE);
                
            }
        EndMode2D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
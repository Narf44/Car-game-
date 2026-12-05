#include <stdio.h>
#include <raylib.h>
#include "carro.h"

int main(void) {
    int larguraTela = 1280; // Inverti os nomes para ficar claro (1280 = largura, 768 = altura)
    int alturaTela = 768;

    carro car1;
    InicializarCarro(&car1, larguraTela, alturaTela);

    InitWindow(larguraTela, alturaTela, "teste");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // 1. Atualização
        AtualizarCarro(&car1, dt);

        // 2. Desenho
        BeginDrawing();
            ClearBackground(BLACK);
            DesenharCarro(car1);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
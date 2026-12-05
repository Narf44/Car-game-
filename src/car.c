#include "carro.h"

void InicializarCarro(carro *c, int larguraTela, int alturaTela) {
    c->xcarro = 60;
    c->ycarro = 100;
    c->posx = larguraTela / 2.0f - 30;
    c->posy = alturaTela / 2.0f - 50;
    c->speed = 0;
}

void AtualizarCarro(carro *c, float dt) {
    // Acelerar e frear
    if (IsKeyDown(KEY_W)) {
        c->speed += 30 * dt;
        if (c->speed > 200) {
            c->speed = 200;
        }
    } else if (IsKeyDown(KEY_S)) {
        c->speed -= 50 * dt;
        // Pequena correção: usar '<=' em vez de '==' para números decimais (float)
        if (c->speed <= -40) {
            c->speed = -40;
        }
    } else {
        // Desaceleração natural
        if (c->speed > 0) {
            c->speed -= 50 * dt;
            if (c->speed < 0) c->speed = 0;
        } else if (c->speed < 0) {
            c->speed += 50 * dt;
            if (c->speed > 0) c->speed = 0;
        }
    }

    c->posy -= c->speed * dt;

    // Movimento lateral (multiplicado por dt para ficar suave em qualquer PC)
    if (IsKeyDown(KEY_D)) {
        c->posx += 150 * dt;
    } else if (IsKeyDown(KEY_A)) {
        c->posx -= 150 * dt;
    }
}

void DesenharCarro(carro c) {
    DrawRectangle(c.posx, c.posy, c.xcarro, c.ycarro, WHITE);
}
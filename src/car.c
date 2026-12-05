#include "car.h"
#include <math.h>

void InicializarCarro(carro *c, int larguraTela, int alturaTela) {
    c->xcarro = 60;
    c->ycarro = 100;
    c->posx = larguraTela / 2.0f - 30;
    c->posy = alturaTela / 2.0f - 50;
    c->speed = 0;
    c->rotacao_carro = 0;
    c->aumentospeed = 100;
    c->diminuirspeed = 100;
}

void AtualizarCarro(carro *c, float dt) {
    // Acelerar e frear
    if (IsKeyDown(KEY_W)) {
        c->speed += c->aumentospeed * dt;
        if (c->speed > 200) {
            c->speed = 200;
        }
    } else if (IsKeyDown(KEY_S)) {
        c->speed -= c->diminuirspeed * dt;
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

    //c->posy -= c->speed * dt;

    // Movimento lateral (multiplicado por dt para ficar suave em qualquer PC)
    if (IsKeyDown(KEY_D)) {
        c->rotacao_carro += 80 * dt;
    } else if (IsKeyDown(KEY_A)) {
        c->rotacao_carro -= 80 * dt;
    }

    if( c->rotacao_carro == 360){
        c->rotacao_carro = 0;
    }

    float radianos = PI * c->rotacao_carro / 180; 
    c->posx += sinf(radianos) * c->speed * dt;
    c->posy -= cosf(radianos) * c->speed * dt;

}
   

void DesenharCarro(carro c) {
    Rectangle car_rec = {
        .x = c.posx,
        .y = c.posy,
        .width = c.xcarro,
        .height = c.ycarro,
    };
    Vector2 car_origin = {
        .x = c.xcarro/2,
        .y = c.ycarro/2
    };
    DrawRectanglePro(car_rec, car_origin, c.rotacao_carro, WHITE);
   // DrawRectangle(c.posx, c.posy, c.xcarro, c.ycarro, WHITE);
}
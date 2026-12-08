#include "car.h"
#include <math.h>

void InicializarCarro(carro *c, int larguraTela, int alturaTela) {
    c->xcarro = 60;
    c->ycarro = 100;
    c->posx = 5840;
    c->posy = 1770;
    c->speed = 0;
    c->rotacao_carro = 0;
    c->aumentospeed = 125;
    c->acelera_re = 40;
    c->diminuirspeed = 500;
    c->carro_textura = LoadTexture("Assets/PNG/Cars/car_black_2.png");
   
}

void AtualizarCarro(carro *c, float dt) {
    // Acelerar e frear
    if (IsKeyDown(KEY_W)) {
        c->speed += c->aumentospeed * dt;
        if (c->speed > 1000) {
            c->speed = 990;
        }
    } else if (IsKeyDown(KEY_S)) {
        if(c->speed > 0){
        c->speed -= c->diminuirspeed * dt;
        }else{
            c->speed -= c->acelera_re * dt;
            if (c->speed <= -150) {
                c->speed = -145;
        }
        }
        
    } else {
        // Desaceleração natural
        if (c->speed > 0) {
            c->speed -= 150 * dt;
            if (c->speed < 0) c->speed = 0;
        } else if (c->speed < 0) {
            c->speed += 300 * dt;
            if (c->speed > 0) c->speed = 0;
        }
    }

    //c->posy -= c->speed * dt;

    // Movimento lateral (multiplicado por dt para ficar suave em qualquer PC)
    if(c->speed > 15) {
    if (IsKeyDown(KEY_D)) {
        c->rotacao_carro += 80 * dt;
    } else if (IsKeyDown(KEY_A)) {
        c->rotacao_carro -= 80 * dt;
    }
}   
     if(c->speed < -15) {
         if (IsKeyDown(KEY_D)) {
            c->rotacao_carro -= 80 * dt;
    }    else if (IsKeyDown(KEY_A)) {
            c->rotacao_carro += 80 * dt;
    }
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
    Rectangle car_texture_rec = {
        .x = 0,
        .y = 0,
        .width = c.carro_textura.width,
        .height = c.carro_textura.height,
    };
    Vector2 car_origin = {
        .x = c.xcarro/2,
        .y = c.ycarro/2
    };
    DrawTexturePro(c.carro_textura, car_texture_rec, car_rec, car_origin, c.rotacao_carro, WHITE);
    //DrawRectanglePro(car_rec, car_origin, c.rotacao_carro, WHITE);
   // DrawRectangle(c.posx, c.posy, c.xcarro, c.ycarro, WHITE);
}
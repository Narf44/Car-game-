#include "car.h"
#include <math.h>
extern float largada;

void InicializarCarro(carro *c, char *caminhocarro, int largadax, int largaday, float angulo) {
    c->xcarro = 60;
    c->ycarro = 100;
    c->posx = largadax;
    c->posy = largaday;
    c->speed = 0;
    c->rotacao_carro = angulo;
    c->aumentospeed = 0;
    c->acelera_re = 40;
    c->diminuirspeed = 500;
    c->carro_textura = LoadTexture(caminhocarro);
    c->angulo_movimento = c-> rotacao_carro;
    c->drift = false;   
    
    c->indiceRastro = 0;
    c->totalRastros = 0;
    
    c->voltas = 1;
    c->checkpoint_atual = 0;
}

void AtualizarCarro(carro *c, float dt) {
    // Acelerar e frear  
    
    if (IsKeyDown(KEY_W)) {
        c->speed += c->aumentospeed * dt;
        if(c->speed<= 300){
            c->aumentospeed = 150;
        }else if(c->speed >= 200 && c->speed <= 700){
            c->aumentospeed = 100;
        }
        else if(c->speed >= 700 && c->speed < 900){
            c->aumentospeed = 60;
        }else if(c->speed >= 900){
            c->aumentospeed = 30;
        }
        if (c->speed > 1000) {
            c->speed = 995;
        }
        
    } else if (IsKeyDown(KEY_S)) {
        if(c->speed > 0){
        c->speed -= c->diminuirspeed * dt;
        }else{
            c->speed -= c->acelera_re * dt;
            if (c->speed <= -300) {
                c->speed = -295;
        }
        }
        
    } else {
        // Desaceleração natural
        if (c->speed > 0) {
            c->speed -= 50 * dt;
            if (c->speed < 0) c->speed = 0;
        } else if (c->speed < 0) {
            c->speed += 20 * dt;
            if (c->speed > 0) c->speed = 0;
        }
    }

    //c->posy -= c->speed * dt;

    //drift 
    float speedrotacao;
    float aux;
    
    if(IsKeyDown(KEY_SPACE)){
       speedrotacao = 130;
       aux = 2.1;
       float freiodemao = 5;
       if(c->speed > 0){
            c->speed -= freiodemao;  
          }
       }else{
        speedrotacao = 80;
        aux = 5.2;
        }
    // Movimento lateral (multiplicado por dt para ficar suave em qualquer PC)
    if(c->speed > 15 && largada <=0) {
    if (IsKeyDown(KEY_D)) {
        c->rotacao_carro += speedrotacao * dt;
    } else if (IsKeyDown(KEY_A)) {
        c->rotacao_carro -= speedrotacao * dt;
    }
}   
    if(c->speed < -15 && largada <=0) {
         if (IsKeyDown(KEY_D)) {
            c->rotacao_carro -= speedrotacao * dt;
    }    else if (IsKeyDown(KEY_A)) {
            c->rotacao_carro += speedrotacao * dt;
    }
}    
    if(c->speed <= 0 || largada > 0){
        c->angulo_movimento = c-> rotacao_carro;
    }else{
        c->angulo_movimento += (c->rotacao_carro - c-> angulo_movimento) * aux *dt;
    }if (largada > 0) {
            return;
        }

    float radianos = PI * c->angulo_movimento / 180.0; 
    c->posx += sinf(radianos) * c->speed * dt;
    c->posy -= cosf(radianos) * c->speed * dt;

    if ((IsKeyDown(KEY_SPACE)) && c->speed > 250) {

        float radRoda = PI * c->rotacao_carro / 180.;
        float s = sinf(radRoda);
        float cs = cosf(radRoda);


        c->rastroEsq[c->indiceRastro].x = c->posx - s * 35 - cs * 18;
        c->rastroEsq[c->indiceRastro].y = c->posy + cs * 35- s * 18;

        c->rastroDir[c->indiceRastro].x = c->posx - s * 35 + cs * 18;
        c->rastroDir[c->indiceRastro].y = c->posy + cs * 35 + s * 18;

        c->indiceRastro = (c->indiceRastro + 1) % 100;
        if (c->totalRastros < 100) {
            c->totalRastros++;
        }
    }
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
     for (int i = 0; i < c.totalRastros; i++) {
        DrawCircleV(c.rastroEsq[i], 4.5, Fade(BLACK, 0.45));
        DrawCircleV(c.rastroDir[i], 4.5, Fade(BLACK, 0.45));
    };

    DrawTexturePro(c.carro_textura, car_texture_rec, car_rec, car_origin, c.rotacao_carro, WHITE);
    //DrawRectanglePro(car_rec, car_origin, c.rotacao_carro, WHITE);
   // DrawRectangle(c.posx, c.posy, c.xcarro, c.ycarro, WHITE);
 
}

#include "car.h"
#include <raymath.h> // traz Vector2Distance, Vector2Subtract, Vector2Normalize, Vector2Scale

void ColidirCarros(carro *c1, carro *c2, Sound batida) {
    Vector2 p1 = { c1->posx, c1->posy };
    Vector2 p2 = { c2->posx, c2->posy };
    float raio = 35;

    if (CheckCollisionCircles(p1, raio, p2, raio)) {
        float dist = Vector2Distance(p1, p2);
        if (dist <= 0.1) return;

        // Toca o som da batida sempre que encostar
        if (batida.frameCount > 0 && !IsSoundPlaying(batida)) {
            PlaySound(batida);
        }

        // Empurra cada carro metade para fora para não grudar
        Vector2 direcao = Vector2Normalize(Vector2Subtract(p2, p1));
        float sobreposicao = (raio * 2) - dist;

        c1->posx -= direcao.x * (sobreposicao * 0.5);
        c1->posy -= direcao.y * (sobreposicao * 0.5);
        c2->posx += direcao.x * (sobreposicao * 0.5);
        c2->posy += direcao.y * (sobreposicao * 0.5);

        // Só iguala a velocidade se bater forte
        float dif = c1->speed - c2->speed;
        if (dif < 0) {
            dif = -dif;
        }

        if (dif > 150) {
            float media = (c1->speed + c2->speed) * 0.5;
            c1->speed = media;
            c2->speed = media;
        }
    }
}
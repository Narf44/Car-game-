#include "pista.h"
#include <math.h>

void InicializarPista(Pista *p, int numero_pista, float escala) {
  
    p->voltas = 1;
    p->totalVoltas = 3;
    p->tempoVoltaAtual = 0.0;
    p->melhorVolta = 0.0;
    p->escala = escala;
    p->numeroPista = numero_pista;

if (numero_pista == 1) {
        p->textura = LoadTexture("Assets/PNG/Circuito_pista.png");
        p->mascara = LoadImage("Assets/PNG/Circuito_mascara.png");

        p->largadaJogador = (Vector2){ 2589, 453 };
        p->anguloLargada = 90;
        p->largadaBots[0] = (Vector2){ 2479, 452 };
        p->largadaBots[1] = (Vector2){ 2543, 630 };
        p->largadaBots[2] = (Vector2){ 2421, 630 };

        p->linhaChegada = (Rectangle){ 2670, 350, 100, 450 };
        
        p->totalCheckpoints = 17;

        p->checkpoint[0] = (Rectangle){4897, 292, 100, 550};
        p->checkpoint[1] = (Rectangle){7085, 407, 100, 550};
        p->checkpoint[2] = (Rectangle){7376, 1325, 550, 100};
        p->checkpoint[3] = (Rectangle){7353, 2054, 550, 100};
        p->checkpoint[4] = (Rectangle){7062, 2580, 100, 550};
        p->checkpoint[5] = (Rectangle){6403, 2528, 100, 550};
        p->checkpoint[6] = (Rectangle){5249, 2522, 100, 550};
        p->checkpoint[7] = (Rectangle){4612, 3547, 550, 100};
        p->checkpoint[8] = (Rectangle){4879, 4428, 550, 100};
        p->checkpoint[9] = (Rectangle){3404, 5021, 100, 550};
        p->checkpoint[10] = (Rectangle){1747, 4710, 100, 550};
        p->checkpoint[11] = (Rectangle){725, 4128, 550, 100};
        p->checkpoint[12] = (Rectangle){1153, 3207, 550, 100};
        p->checkpoint[13] = (Rectangle){317, 2227, 550, 100};
        p->checkpoint[14] = (Rectangle){316, 1586, 550, 100};
        p->checkpoint[15] = (Rectangle){1258, 429, 100, 550};
        p->checkpoint[16] = (Rectangle){2017, 287, 100, 550};

    } else if (numero_pista == 2) {
        p->textura = LoadTexture("Assets/PNG/novapista_2.png");
        p->mascara = LoadImage("Assets/PNG/mascara_novapista2.png");
        p->escala = 1.5;
        

        p->largadaJogador = (Vector2){1275, 526};
        p->anguloLargada = -90;
        p->largadaBots[0] = (Vector2){ 1445, 526};
        p->largadaBots[1] = (Vector2){1275 , 625};
        p->largadaBots[2] = (Vector2){1445, 625};

        p->linhaChegada = (Rectangle){ 1170, 403, 100, 400 };
        p->totalCheckpoints = 15; 
        p->checkpoint[0] = (Rectangle){733, 454, 100, 300 };
        p->checkpoint[1] = (Rectangle){473, 742, 300, 100};
        p->checkpoint[2] = (Rectangle){494, 2530, 300, 100};
        p->checkpoint[3] = (Rectangle){811, 2568, 100, 300};
        p->checkpoint[4] = (Rectangle){3987, 2568, 100, 300};
        p->checkpoint[5] = (Rectangle){4093, 2513, 300, 100};
        p->checkpoint[6] = (Rectangle){4110, 766, 300, 100};
        p->checkpoint[7] = (Rectangle){4065, 447, 100, 300};
        p->checkpoint[8] = (Rectangle){3768, 727, 300, 100};
        p->checkpoint[9] = (Rectangle){3780, 1288, 300, 100};
        p->checkpoint[10] = (Rectangle){3732, 1390, 100, 300};
        p->checkpoint[11] = (Rectangle){2286, 1384, 100, 300};
        p->checkpoint[12] = (Rectangle){1952, 1363, 300, 100};
        p->checkpoint[13] = (Rectangle){1967, 765, 300, 100};
        p->checkpoint[14] = (Rectangle){1951, 447, 100, 300};
    }

}

void AtualizarPista(Pista *p, carro *c, float oldX, float oldY, float dt) {

    int imgX = (int)(c->posx / p->escala);
    int imgY = (int)(c->posy / p->escala);

    if (imgX < 0 || imgX >= p->mascara.width || imgY < 0 || imgY >= p->mascara.height) {
        c->posx = oldX;
        c->posy = oldY;
        c->speed = -c->speed * 0.3;
    } else {
        Color cor = GetImageColor(p->mascara, imgX, imgY);

        if (cor.r > 200 && cor.g < 50 && cor.b < 50) {
            c->posx = oldX;
            c->posy = oldY;
            c->speed = -c->speed * 0.3;
        } else if (cor.g > 200 && cor.r < 50 && cor.b < 50) {
            float desaceleracaoGrama = 400;

            if (c->speed > 130) {
                c->speed -= desaceleracaoGrama * dt;
                if (c->speed < 130) c->speed = 130;
            } else if (c->speed < -30) {
                c->speed += desaceleracaoGrama * dt;
                if (c->speed > -30) c->speed = -30;
            }
        }
    }

    Vector2 centroCarro = { c->posx, c->posy };

    if (c->checkpoint_atual < p->totalCheckpoints) {
        if (CheckCollisionPointRec(centroCarro, p->checkpoint[c->checkpoint_atual])) {
            c->checkpoint_atual += 1;
        }
    }

    if (c->checkpoint_atual == p->totalCheckpoints && CheckCollisionPointRec(centroCarro, p->linhaChegada)) {
        c->checkpoint_atual = 0;
        c->voltas++;
    }
}


void DesenharPista(Pista p, carro c) {
    DrawTextureEx(p.textura, (Vector2){ 0.0, 0.0 }, 0.0, p.escala, WHITE);

     DrawRectangleLinesEx(p.linhaChegada, 4.0, GREEN);
     DrawRectangleLinesEx(p.checkpoint[c.checkpoint_atual], 4.0, BLUE);

 
}

void DescarregarPista(Pista *p) {
    UnloadTexture(p->textura);
    UnloadImage(p->mascara);
}


void AtualizarBot(carro *bot, Pista p, float velocidade_bot, int desvio, float dt) {
    

    Rectangle alvo;
    if (bot->checkpoint_atual < p.totalCheckpoints) {
        alvo = p.checkpoint[bot->checkpoint_atual];
    } else {
        alvo = p.linhaChegada;
    }

    
    float dx = (alvo.x + alvo.width / 2 + desvio) - bot->posx;
    float dy = (alvo.y + alvo.height / 2 + desvio) - bot->posy;

   
    float anguloAlvo = atan2f(dy, dx) * RAD2DEG + 90;
    float diff = anguloAlvo - bot->rotacao_carro;
    while (diff > 180)  diff -= 360;
    while (diff < -180) diff += 360;

    
    bot->rotacao_carro += diff * 4 * dt;

    float speed_final = velocidade_bot;

    if(p.numeroPista == 1 ){

          if (diff > 40 || diff < -40) {
            speed_final = velocidade_bot * 0.92;
        }


        if (bot->speed < speed_final && bot->speed <= 200) {
            bot->speed += 150 * dt;
        }else if(bot->speed >= 200 && bot->speed <= 700){
            bot->speed += 100 * dt;    
        }else if(bot-> speed >= 700 && bot->speed < speed_final){
            bot->speed += 30 * dt;
        }else {
            bot->speed -= 250 * dt;
        }
    }

    if(p.numeroPista == 2){
  
        speed_final = GetRandomValue(800, 700);
        desvio = GetRandomValue(50, -50);
        
        if (diff > 10 || diff < -10) {
        speed_final = velocidade_bot * 0.1;
        }

        if (bot->speed < speed_final && bot->speed <= 200) {
            bot->speed += 130 * dt;
        }else if(bot->speed >= 200 && bot->speed <= 700){
            bot->speed += 70 * dt;    
        }else if(bot-> speed >= 700 && bot->speed < speed_final){
            bot->speed += 30 * dt;
        }else {
            bot->speed -= 1000 * dt;
        }
    }

    float rad = PI * bot->rotacao_carro / 180;
    bot->posx += sinf(rad) * bot->speed * dt;
    bot->posy -= cosf(rad) * bot->speed * dt;
}
#include "pista.h"
#include <math.h>

void InicializarPista(Pista *p, int numero_pista, float escala) {
  
    p->voltas = 1;
    p->totalVoltas = 3;
    p->tempoVoltaAtual = 0.0;
    p->melhorVolta = 0.0;
    p->escala = escala;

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
        p->textura = LoadTexture("Assets/PNG/pista2_rally.png");
        p->mascara = LoadImage("Assets/PNG/mascarapista2.png");

        p->largadaJogador = (Vector2){7264, 3472};
        p->anguloLargada = -199;
        p->largadaBots[0] = (Vector2){ 7225, 3358};
        p->largadaBots[1] = (Vector2){7044 , 3486};
        p->largadaBots[2] = (Vector2){7006, 3371};

        p->linhaChegada = (Rectangle){ 6938, 3686, 550, 100 };
        p->totalCheckpoints = 23; 
        p->checkpoint[0] = (Rectangle){7209, 4814, 550, 100 };
        p->checkpoint[1] = (Rectangle){6730, 5236, 100, 550};
        p->checkpoint[2] = (Rectangle){4937, 6387, 100, 550};
        p->checkpoint[3] = (Rectangle){3340, 6731, 100, 550};
        p->checkpoint[4] = (Rectangle){2063, 6197, 100, 550};
        p->checkpoint[5] = (Rectangle){1223, 5882, 550, 100};
        p->checkpoint[6] = (Rectangle){1512, 4250, 550, 100};
        p->checkpoint[7] = (Rectangle){1803, 3587, 550, 100};
        p->checkpoint[8] = (Rectangle){1916, 3452, 550, 100};
        p->checkpoint[9] = (Rectangle){2050, 3119, 100, 550};
        p->checkpoint[10] = (Rectangle){1909, 3091, 100, 550};
        p->checkpoint[11] = (Rectangle){917, 3039, 100, 550};
        p->checkpoint[12] = (Rectangle){753, 2989, 100, 550};
        p->checkpoint[13] = (Rectangle){361, 2931, 550, 100};
        p->checkpoint[14] = (Rectangle){875, 2226, 100, 550};
        p->checkpoint[15] = (Rectangle){2735, 518, 100, 550};
        p->checkpoint[16] = (Rectangle){3607, 335, 100, 550};
        p->checkpoint[17] = (Rectangle){7255, 1268, 100, 550};
        p->checkpoint[18] = (Rectangle){7706, 1453, 100, 550};
        p->checkpoint[19] = (Rectangle){7469, 1714, 550, 100};
        p->checkpoint[20] = (Rectangle){6979, 2064, 100, 550};
        p->checkpoint[21] = (Rectangle){6731, 2371, 550, 100};
        p->checkpoint[22] = (Rectangle){6867, 3323, 550, 100};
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

    // DrawRectangleLinesEx(p.linhaChegada, 4.0, GREEN);
    // DrawRectangleLinesEx(p.checkpoint[c.checkpoint_atual], 4.0, BLUE);

 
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
    if (diff > 40 || diff < -40) {
        speed_final = velocidade_bot * 0.6;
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

   
    float rad = PI * bot->rotacao_carro / 180;
    bot->posx += sinf(rad) * bot->speed * dt;
    bot->posy -= cosf(rad) * bot->speed * dt;
}
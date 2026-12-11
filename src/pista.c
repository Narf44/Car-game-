#include "pista.h"
#include <math.h>

void InicializarPista(Pista *p, char *caminhoVisual, char *caminhoMascara, float escala) {
    p->textura = LoadTexture(caminhoVisual);
    p->mascara = LoadImage(caminhoMascara);
    p->escala = escala;

    float w = p->textura.width * escala;
    float h = p->textura.height * escala;

    p->linhaChegada = (Rectangle){2670, 350, 100, 450};
    p->checkpoint[0] = (Rectangle){7038, 475, 200, 400};
    p->checkpoint[1] = (Rectangle){7446, 1295, 600, 200};
    p->checkpoint[2] = (Rectangle){7384, 2048, 600, 200};
    p->checkpoint[3] = (Rectangle){7039, 2672, 200, 600};
    p->checkpoint[4] = (Rectangle){6239, 2557, 200, 600};
    p->checkpoint[5] = (Rectangle){5082, 2556, 200, 600};
    p->checkpoint[6] = (Rectangle){4642, 3529, 600, 200};
    p->checkpoint[7] = (Rectangle){4924, 4380, 600, 200};
    p->checkpoint[8] = (Rectangle){4306, 4932, 200, 600};
    p->checkpoint[9] = (Rectangle){1678, 4790, 200, 600};
    p->checkpoint[10] = (Rectangle){800, 4110, 600, 200};
    p->checkpoint[11] = (Rectangle){1201, 3163, 600, 100};
    p->checkpoint[12] = (Rectangle){348, 2229, 500, 100};
      p->checkpoint[13] = (Rectangle){364, 1422, 600, 200};
    p->checkpoint[14] = (Rectangle){977, 612, 200, 600};
    p->checkpoint[15] = (Rectangle){1092, 544, 200, 600};
    p->checkpoint[16] = (Rectangle){2173, 354, 200, 600};

    p->voltas = 1;
    p->totalVoltas = 3;
    p->tempoVoltaAtual = 0.0;
    p->melhorVolta = 0.0;
}

void AtualizarPista(Pista *p, carro *c, float oldX, float oldY, float dt) {

    int imgX = (int)(c->posx / p->escala);
    int imgY = (int)(c->posy / p->escala);

    if (imgX < 0 || imgX >= p->mascara.width || imgY < 0 || imgY >= p->mascara.height) {
        c->posx = oldX;
        c->posy = oldY;
        c->speed = -c->speed * 0.3f;
    } else {
        Color cor = GetImageColor(p->mascara, imgX, imgY);

        if (cor.r > 200 && cor.g < 50 && cor.b < 50) {
            c->posx = oldX;
            c->posy = oldY;
            c->speed = -c->speed * 0.3f;
        } else if (cor.g > 200 && cor.r < 50 && cor.b < 50) {
            float desaceleracaoGrama = 400.0f;

            if (c->speed > 130.0f) {
                c->speed -= desaceleracaoGrama * dt;
                if (c->speed < 130.0f) c->speed = 130.0f;
            } else if (c->speed < -30.0f) {
                c->speed += desaceleracaoGrama * dt;
                if (c->speed > -30.0f) c->speed = -30.0f;
            }
        }
    }

    Vector2 centroCarro = { c->posx, c->posy };
    int totalcheckpoints = 17;

    if (c->checkpoint_atual < totalcheckpoints) {
        if (CheckCollisionPointRec(centroCarro, p->checkpoint[c->checkpoint_atual])) {
            c->checkpoint_atual += 1;
        }
    }

    if (c->checkpoint_atual == totalcheckpoints && CheckCollisionPointRec(centroCarro, p->linhaChegada)) {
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


void AtualizarBot(carro *bot, Pista p, float velMaxima, int desvio, float dt) {
    // 1. Escolhe o alvo (checkpoint atual ou linha de chegada)
    Rectangle alvo;
    if (bot->checkpoint_atual < 17) {
        alvo = p.checkpoint[bot->checkpoint_atual];
    } else {
        alvo = p.linhaChegada;
    }

    // Mira no centro + um desvio diferente para cada bot não andar no mesmo trilho
    float dx = (alvo.x + alvo.width / 2 + desvio) - bot->posx;
    float dy = (alvo.y + alvo.height / 2 + desvio) - bot->posy;

    // 2. Ângulo até o alvo e diferença para a rotação atual (-180 a 180)
    float anguloAlvo = atan2f(dy, dx) * RAD2DEG + 90;
    float diff = anguloAlvo - bot->rotacao_carro;
    while (diff > 180)  diff -= 360;
    while (diff < -180) diff += 360;

    // 3. Vira suavemente
    bot->rotacao_carro += diff * 4 * dt;

    // 4. Acelera (e reduz um pouco se a curva for muito fechada)
    float velAlvo = velMaxima;
    if (diff > 40 || diff < -40) {
        velAlvo = velMaxima * 0.6;
    }

    if (bot->speed < velAlvo) {
        bot->speed += 200 * dt;
    } else {
        bot->speed -= 250 * dt;
    }

    // 5. Anda para frente
    float rad = PI * bot->rotacao_carro / 180;
    bot->posx += sinf(rad) * bot->speed * dt;
    bot->posy -= cosf(rad) * bot->speed * dt;
}
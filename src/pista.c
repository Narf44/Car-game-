#include "pista.h"

void InicializarPista(Pista *p, char *caminhoVisual, char *caminhoMascara, float escala) {
    p->textura = LoadTexture(caminhoVisual);
    p->mascara = LoadImage(caminhoMascara);
    p->escala = escala;

    float w = p->textura.width * escala;
    float h = p->textura.height * escala;

    p->linhaChegada = (Rectangle){1970, 270, 100, 450};
    p->checkpoint[0] = (Rectangle){3400, 800, 200, 400};
    p->checkpoint[1] = (Rectangle){2743, 1576, 300, 600};

    p->checkpoint_atual = 0;
    p->voltas = 1;
    p->totalVoltas = 3;
    p->tempoVoltaAtual = 0.0;
    p->melhorVolta = 0.0;
}

void AtualizarPista(Pista *p, carro *c, float oldX, float oldY, float dt) {
    p->tempoVoltaAtual += dt;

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
            float desaceleracaoGrama = 400.0f; // Quanto maior, mais rápido ele freia na grama

        if (c->speed > 130.0f) {
            c->speed -= desaceleracaoGrama * dt;
        if (c->speed < 130.0f) c->speed = 130.0f; // Garante que não passe do limite mínimo da grama
    } 
        else if (c->speed < -30.0f) {
            c->speed += desaceleracaoGrama * dt;
        if (c->speed > -30.0f) c->speed = -30.0f;
    }
}
    }

    Vector2 centroCarro = { c->posx, c->posy };

    int totalcheckpoints = 2;

    if(p->checkpoint_atual < totalcheckpoints){
        if (CheckCollisionPointRec(centroCarro, p->checkpoint[p->checkpoint_atual])) {
            p->checkpoint_atual += 1 ;
        }
    }
    if (p->checkpoint_atual == totalcheckpoints && CheckCollisionPointRec(centroCarro, p->linhaChegada)) {
        if (p->melhorVolta == 0.0 || p->tempoVoltaAtual < p->melhorVolta) {
                p->melhorVolta = p->tempoVoltaAtual;
            }

            p->tempoVoltaAtual = 0.0;
            p->checkpoint_atual = 0;
            p->voltas++;
        }
    }

void DesenharPista(Pista p) {
    DrawTextureEx(p.textura, (Vector2){ 0.0, 0.0 }, 0.0, p.escala, WHITE);

    // DrawRectangleLinesEx(p.linhaChegada, 4.0, GREEN);
    // DrawRectangleLinesEx(p.checkpoint[1], 4.0, BLUE);   //aqui são os retangulos da chegada
}

void DescarregarPista(Pista *p) {
    UnloadTexture(p->textura);
    UnloadImage(p->mascara);
}

#include "pista.h"

void InicializarPista(Pista *p, char *caminhoVisual, char *caminhoMascara, float escala) {
    p->textura = LoadTexture(caminhoVisual);
    p->mascara = LoadImage(caminhoMascara);
    p->escala = escala;

    float w = p->textura.width * escala;
    float h = p->textura.height * escala;

    p->linhaChegada = (Rectangle){ w * 0.85, h * 0.55, w * 0.12, h * 0.16 };
    p->checkpoint   = (Rectangle){ w * 0.03, h * 0.35, w * 0.14, h * 0.30 };

    p->passouCheckpoint = false;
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
            if (c->speed > 130.0) c->speed = 130.0;
            else if (c->speed < -30.0) c->speed = -30.0;
        }
    }

    Vector2 centroCarro = { c->posx, c->posy };

    if (CheckCollisionPointRec(centroCarro, p->checkpoint)) {
        p->passouCheckpoint = true;
    }

    if (p->passouCheckpoint && CheckCollisionPointRec(centroCarro, p->linhaChegada)) {
        if (p->melhorVolta == 0.0 || p->tempoVoltaAtual < p->melhorVolta) {
            p->melhorVolta = p->tempoVoltaAtual;
        }

        p->tempoVoltaAtual = 0.0;
        p->passouCheckpoint = false;
        p->voltas++;
    }
}

void DesenharPista(Pista p) {
    DrawTextureEx(p.textura, (Vector2){ 0.0, 0.0 }, 0.0, p.escala, WHITE);

    // DrawRectangleLinesEx(p.linhaChegada, 4.0, GREEN);
    // DrawRectangleLinesEx(p.checkpoint, 4.0, BLUE);
}

void DescarregarPista(Pista *p) {
    UnloadTexture(p->textura);
    UnloadImage(p->mascara);
}
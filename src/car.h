#ifndef CARRO_H
#define CARRO_H

#include <raylib.h>

typedef struct {
    int xcarro;
    int ycarro;
    float posx;
    float posy;
    float speed;
} carro;

void InicializarCarro(carro *c, int larguraTela, int alturaTela);
void AtualizarCarro(carro *c, float dt);
void DesenharCarro(carro c);

#endif
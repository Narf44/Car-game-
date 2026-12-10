#ifndef PISTA_H
#define PISTA_H

#include <raylib.h>
#include <stdbool.h>
#include "car.h"

typedef struct {
    Texture2D textura;
    Image mascara;
    float escala;

    Rectangle linhaChegada;
    Rectangle checkpoint[5];
    int checkpoint_atual;

    int voltas;
    int totalVoltas;
    float tempoVoltaAtual;
    float melhorVolta;
} Pista;

void InicializarPista(Pista *p, char *caminhoVisual, char *caminhoMascara, float escala);
void AtualizarPista(Pista *p, carro *c, float oldX, float oldY, float dt);
void DesenharPista(Pista p);
void DescarregarPista(Pista *p);

#endif
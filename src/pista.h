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
    Rectangle checkpoint[17];

    int voltas;
    int totalVoltas;
    float tempoVoltaAtual;
    float melhorVolta;
} Pista;

void InicializarPista(Pista *p, char *caminhoVisual, char *caminhoMascara, float escala);
void AtualizarPista(Pista *p, carro *c, float oldX, float oldY, float dt);
void DesenharPista(Pista p, carro c);
void DescarregarPista(Pista *p);

void AtualizarBot(carro *bot, Pista p, float velMaxima,int desvio, float dt);

#endif
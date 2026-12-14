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
    Rectangle checkpoint[25];
    int totalCheckpoints;

    int voltas;
    int totalVoltas;
    float tempoVoltaAtual;
    float melhorVolta;
    int numeroPista;

    Vector2 largadaJogador;
    Vector2 largadaBots[3];
    float anguloLargada;
} Pista;

void InicializarPista(Pista *p, int numeroPista, float escala);
void AtualizarPista(Pista *p, carro *c, float oldX, float oldY, float dt);
void DesenharPista(Pista p, carro c);
void DescarregarPista(Pista *p);

void AtualizarBot(carro *bot, Pista p, float velMaxima, int desvio, float dt);

#endif
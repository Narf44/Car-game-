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
    Vector2 Largada_Jogador;
    Vector2 largada_bots[3];
    int angulo_largada;

} Pista;

void InicializarPista(Pista *p, int numero_pista, char *caminho, char *caminhoMascara, float escala);
void AtualizarPista(Pista *p, carro *c, float oldX, float oldY, float dt);
void DesenharPista(Pista p, carro c);
void DescarregarPista(Pista *p);

void AtualizarBot(carro *bot, Pista p, float velMaxima,int desvio, float dt);

#endif
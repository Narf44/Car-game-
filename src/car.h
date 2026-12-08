#ifndef CAR_H
#define CAR_H
#include <stdbool.h>

#include <raylib.h>

typedef struct {
    int xcarro;
    int ycarro;
    float posx;
    float posy;
    float speed;
    float rotacao_carro;
    float aumentospeed;
    float diminuirspeed;
    float acelera_re;
    Texture2D carro_textura;
    
    float angulo_movimento;
    bool drift;
    
   Vector2 rastroEsq[100];
    Vector2 rastroDir[100];
    int indiceRastro;
    int totalRastros;
} carro;

void InicializarCarro(carro *c, int larguraTela, int alturaTela);
void AtualizarCarro(carro *c, float dt);
void DesenharCarro(carro c);

#endif
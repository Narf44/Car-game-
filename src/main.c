#include <stdio.h>
#include <raylib.h>
#include "car.h"
#include "pista.h"
#include <raymath.h>

typedef enum {
    INICIO,
    CORRENDO,
    PAUSADO,
    FIM_CORRIDA,
    SAIR
} ESTADO;

float largada = 3;

int main(void) {
    int larguraTela = 1280; 
    int alturaTela = 768;

    carro car1;
    Pista pista1;

    InitWindow(larguraTela, alturaTela, "teste");
    SetTargetFPS(60);
    InitAudioDevice();
    Sound sommotor = LoadSound("Assets/Sons/engine_heavy_loop.wav");

    InicializarCarro(&car1, larguraTela, alturaTela);
    InicializarPista(&pista1, "Assets/PNG/pista1.png", "Assets/PNG/mascarapista.png", 2.0);
    

    //carro tá bugado na largada, apontando pra cima 
    float largadaX = 1865;      
    float largadaY = 412;      
    float largadaAngulo = 89;  

     
    car1.posx = largadaX;
    car1.posy = largadaY;
    car1.rotacao_carro = largadaAngulo;
    
    Camera2D camera = {
                .offset = (Vector2){larguraTela / 2, alturaTela / 2},
                .target = (Vector2){car1.posx, car1.posy},
                .rotation = 0,
                .zoom = 1.0,
            };

    ESTADO estadoatual = INICIO;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        
        if(estadoatual == CORRENDO){
        
        //som do carro n mexer
       if(!IsSoundPlaying(sommotor)){
        PlaySound(sommotor);
       }
        float vel = car1.speed;
        if(vel < 0){
            vel = -vel;
        }
        float pitch = (0.75 + vel / 1000) * 1.25;
        SetSoundPitch(sommotor, pitch);
        float oldX = car1.posx, oldY = car1.posy;
    
        AtualizarCarro(&car1, dt);
        if (largada > 0) {
                largada -= dt;
                if(car1.speed > 100){
                    car1.speed = 0;
                }
            }else {
                AtualizarPista(&pista1, &car1, oldX, oldY, dt);
            }
        //camera do carro n mexer, tá pronta
        float larguraMapa = pista1.textura.width * pista1.escala;
        float alturaMapa  = pista1.textura.height * pista1.escala;

        float minX = larguraTela / 2;
        float maxX = larguraMapa - (larguraTela / 2);

        float minY = alturaTela / 2;
        float maxY = alturaMapa - (alturaTela / 2);

        if (larguraMapa <= larguraTela) {
            camera.target.x = larguraMapa / 2;
        } else {
        camera.target.x = Clamp(car1.posx, minX, maxX); //clamp função da raylib pra travar a camera
        }

        if (alturaMapa <= alturaTela) {
            camera.target.y = alturaMapa / 2;
        } else {
            camera.target.y = Clamp(car1.posy, minY, maxY);
        }
        }

        BeginDrawing();
           ClearBackground(BLACK);
           if(IsKeyPressed(KEY_BACKSPACE)){
                    estadoatual = SAIR;
           }
           if(estadoatual == INICIO){
                StopSound(sommotor);
                DrawText("Pressione ENTER para começar a correr", larguraTela/2, alturaTela/2, 20, WHITE);
                if(IsKeyPressed(KEY_ENTER)){
                    estadoatual = CORRENDO;
                }
            }
            if(estadoatual == CORRENDO){
                BeginMode2D(camera);
                DesenharPista(pista1);
                DesenharCarro(car1);
                EndMode2D();

                if(IsKeyPressed(KEY_P)){
                    estadoatual = PAUSADO;
                }
                
                if(largada > 0){
                    int numero = (int)largada + 1;
                    DrawText(TextFormat("%d", numero), larguraTela /2 - 20, alturaTela / 2 -50, 100, YELLOW);
                }
             //  DrawText(TextFormat("X: %.0f  Y: %.0f  Angulo: %.0f", car1.posx, car1.posy, car1.rotacao_carro), 20, 140, 25, GREEN);

               // Converte car1.speed para uma escala de km/h (ajuste o 0.45f para calibrar o topo de velocidade)
                int kmh = car1.speed * 0.243;
                if(car1.speed < 0){ 
                    kmh = -car1.speed * 0.243;
                }if(largada > 0){
                    kmh = 0;
                }
                DrawRectangle(larguraTela - 190, alturaTela - 90, 170, 70, Fade(BLACK, 0.6f));
                DrawText(TextFormat("%03d", kmh), larguraTela - 175, alturaTela - 78, 42, WHITE);
                DrawText("KM/H", larguraTela - 80, alturaTela - 62, 20, YELLOW);
                //estatíticas na tela
                DrawRectangle(10, 10, 240, 110, BLACK);
                DrawText(TextFormat("Volta: %d / %d", pista1.voltas, pista1.totalVoltas), 20, 20, 22, WHITE);
                DrawText(TextFormat("Tempo da Volta: %.2f", pista1.tempoVoltaAtual), 20, 52, 22, WHITE);
                DrawText(TextFormat("Melhor Volta: %.2f", pista1.melhorVolta), 20, 82, 22, WHITE);

                if(pista1.voltas > pista1.totalVoltas){
                    estadoatual = FIM_CORRIDA;
                }
            }else if(estadoatual == FIM_CORRIDA){
                        StopSound(sommotor);
                        DrawText("Fim de Corrida!", larguraTela /2 - 180, 220, 40, YELLOW);
                        DrawText(TextFormat("Melhor Volta: %.2f s", pista1.melhorVolta, pista1.totalVoltas), larguraTela/2 -140, 290, 26, WHITE);
                        DrawText("Pressione 'R' para reiniciar a corrida",larguraTela/4, alturaTela/4, 20, WHITE);
                        
                        if(IsKeyPressed(KEY_R)){
                            car1.posx = largadaX;
                            car1.posy = largadaY;
                            car1.rotacao_carro = largadaAngulo;
                            car1.speed = 0.0;
                            car1.angulo_movimento = car1.rotacao_carro;

                            pista1.voltas = 1;
                            pista1.tempoVoltaAtual = 0;
                            pista1.checkpoint_atual = 0;
                            car1.totalRastros = 0;
                            car1.indiceRastro = 0;
                            largada = 3;

                            estadoatual = CORRENDO;
                        }
                    }
            else if(estadoatual == SAIR){
                StopSound(sommotor);
                DrawText("Deseja mesmo sair do jogo?", larguraTela/2 - 140, alturaTela/2, 20, WHITE);
            // Draw start page buttons
                Rectangle backButtonRect = { larguraTela / 2 - 50, alturaTela - 60, 150, 40 };
                DrawRectangleRec(backButtonRect, BEIGE);
                
            }
       
            if(estadoatual == PAUSADO){
                    StopSound(sommotor);
                    DrawText("PAUSE!", larguraTela /2 - 180, 220, 40, YELLOW);
                    DrawText("Pressione 'ENTER' para retomar a corrida ou 'R' para reiniciar",larguraTela/4, alturaTela/4, 20, WHITE);
                        
                    if(IsKeyPressed(KEY_ENTER)){
                         estadoatual = CORRENDO;
                        }

                    if(IsKeyPressed(KEY_R)){
                        car1.posx = largadaX;
                        car1.posy = largadaY;
                        car1.rotacao_carro = largadaAngulo;
                        car1.speed = 0.0;
                        car1.angulo_movimento = car1.rotacao_carro;

                        pista1.voltas = 1;
                        pista1.tempoVoltaAtual = 0;
                        pista1.checkpoint_atual = 0;
                        car1.totalRastros = 0;
                        car1.indiceRastro = 0;
                        largada = 3;

                        estadoatual = CORRENDO;
                        }
                }
    

            EndDrawing();
        }

    CloseWindow();
    return 0;
}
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

    float largada_x = 2589;
    float largada_y = 453;
    float angulo = 90;

    InicializarCarro(&car1,"Assets/PNG/Cars/car_black_2.png", 2589, 453, 90);
    InicializarPista(&pista1, "Assets/PNG/Circuito_pista.png", "Assets/PNG/Circuito_mascara.png", 4.0);
   
    carro bots[3];
    InicializarCarro(&bots[0], "Assets/PNG/Cars/car_blue_1.png",   2650, 450, 90);
    InicializarCarro(&bots[1], "Assets/PNG/Cars/car_green_small_5.png",  2650, 580, 90);
    InicializarCarro(&bots[2], "Assets/PNG/Cars/car_yellow_3.png", 2550, 515, 90);
    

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
                pista1.tempoVoltaAtual += dt; 
                int voltaAnterior = car1.voltas;
                AtualizarPista(&pista1, &car1, oldX, oldY, dt);
                
                if (car1.voltas > voltaAnterior) {
                if (pista1.melhorVolta == 0.0f || pista1.tempoVoltaAtual < pista1.melhorVolta) {
                    pista1.melhorVolta = pista1.tempoVoltaAtual;
                }
                pista1.tempoVoltaAtual = 0.0f;
            }

                float velocidadesBots[3] = { 800, 800, 800 };
                int desviosBots[3] = { -70, 0, 70 };

                for (int i = 0; i < 3; i++) {
                    float oldBotX = bots[i].posx;
                    float oldBotY = bots[i].posy;

                    AtualizarBot(&bots[i], pista1, velocidadesBots[i], desviosBots[i], dt);
   
                    AtualizarPista(&pista1, &bots[i], oldBotX, oldBotY, dt);
            }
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
                DesenharPista(pista1, car1);
                DesenharCarro(car1);
                for (int i = 0; i < 3; i++) {
                   DesenharCarro(bots[i]);
                }


                EndMode2D();

                if(IsKeyPressed(KEY_P)){
                    estadoatual = PAUSADO;
                }
                
                if(largada > 0){
                    int numero = (int)largada + 1;
                    DrawText(TextFormat("%d", numero), larguraTela /2 - 20, alturaTela / 2 -50, 100, YELLOW);
                }
              DrawText(TextFormat("X: %.0f  Y: %.0f  Angulo: %.0f", car1.posx, car1.posy, car1.rotacao_carro), 20, 140, 25, GREEN);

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
                DrawText(TextFormat("Volta: %d / %d", car1.voltas, pista1.totalVoltas), 20, 20, 22, WHITE);
                DrawText(TextFormat("Tempo da Volta: %.2f", pista1.tempoVoltaAtual), 20, 52, 22, WHITE);
                DrawText(TextFormat("Melhor Volta: %.2f", pista1.melhorVolta), 20, 82, 22, WHITE);

                if(car1.voltas > pista1.totalVoltas){
                    estadoatual = FIM_CORRIDA;
                }
            }else if(estadoatual == FIM_CORRIDA){
                        StopSound(sommotor);
                        DrawText("Fim de Corrida!", larguraTela /2 - 180, 220, 40, YELLOW);
                        DrawText(TextFormat("Melhor Volta: %.2f s", pista1.melhorVolta, pista1.totalVoltas), larguraTela/2 -140, 290, 26, WHITE);
                        DrawText("Pressione 'R' para reiniciar a corrida",larguraTela/4, alturaTela/4, 20, WHITE);
                        
                        if(IsKeyPressed(KEY_R)){
                            car1.posx = largada_x;
                            car1.posy = largada_y;
                            car1.rotacao_carro = angulo;
                            car1.speed = 0.0;
                            car1.angulo_movimento = car1.rotacao_carro;
                            
                            float posBotsX[3] = { 2650, 2650, 2550 };
                            float posBotsY[3] = { 450,  580,  515  };
                            for (int i = 0; i < 3; i++) {
                                bots[i].posx = posBotsX[i];
                                bots[i].posy = posBotsY[i];
                                bots[i].rotacao_carro = 90;
                                bots[i].speed = 0;
                                bots[i].voltas = 1;
                                bots[i].checkpoint_atual = 0;
                            }

                            car1.voltas = 1;
                            pista1.tempoVoltaAtual = 0;
                            car1.checkpoint_atual = 0;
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
                        car1.posx = largada_x;
                        car1.posy = largada_y;
                        car1.rotacao_carro = angulo;
                        car1.speed = 0.0;
                        car1.angulo_movimento = car1.rotacao_carro;
                        
                        float posBotsX[3] = { 2650, 2650, 2550 };
                        float posBotsY[3] = { 450,  580,  515  };
                        for (int i = 0; i < 3; i++) {
                            bots[i].posx = posBotsX[i];
                            bots[i].posy = posBotsY[i];
                            bots[i].rotacao_carro = 90;
                            bots[i].speed = 0;
                            bots[i].voltas = 1;
                            bots[i].checkpoint_atual = 0;
                        }

                        car1.voltas = 1;
                        pista1.tempoVoltaAtual = 0;
                        car1.checkpoint_atual = 0;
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
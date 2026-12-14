#include <stdio.h>
#include <raylib.h>
#include "car.h"
#include "pista.h"
#include <raymath.h>

typedef enum {
    INICIO,
    CORRENDO,
    SELECAO,
    PAUSADO,
    FIM_CORRIDA,
    SAIR
} ESTADO;

struct resultados {
    char *nome;
    Color cor;
    float melhorVolta;
    float tempoTotal;
    int voltas;
    int checkpoint;
};

float largada = 3;

int main() {
    int larguraTela = 1280; 
    int alturaTela = 768;

    carro car1;
    Pista pista1;

    InitWindow(larguraTela, alturaTela, "teste");
    SetTargetFPS(60);

    //Sons do jogo
    InitAudioDevice();
    Sound sommotor = LoadSound("Assets/Sons/engine_heavy_loop.wav");
    Sound batida = LoadSound("Assets/Sons/592388__magnuswaker__car-crash-with-glass.wav");
    Sound drift = LoadSound("Assets/Sons/737192__sadiquecat__distant-car-tire-screetch.wav");
    Sound contador = LoadSound("Assets/Sons/countdown.ogg");
    Sound semsom = { 0 };
    
    bool som_da_largada = false;

    SetSoundVolume(sommotor, 0.2); 
    SetSoundVolume(batida, 0.1);   
    SetSoundVolume(drift, 1.0);

    //Músicas 
    Music musicamenu = LoadMusicStream("Assets/Sons/739064__neko_4444__race-song-loop.wav");
    Music musicacorrida = LoadMusicStream("Assets/Sons/2012_november_fakeAwake04 back to A minor.wav");
  
    musicamenu.looping = true;
    musicacorrida.looping = true;

    SetMusicVolume(musicamenu, 0.05);
    SetMusicVolume(musicacorrida, 0.35);

    PlayMusicStream(musicamenu);

    Texture2D painelpista1 = LoadTexture("Assets/PNG/Circuito_pista.png");
    Texture2D painelpista2 = LoadTexture("Assets/PNG/pista2_rally.png"); 

    InicializarPista(&pista1, 1, 4.0);

    int largada_x = pista1.largadaJogador.x;
    int largada_y = pista1.largadaJogador.y;
    float angulo = pista1.anguloLargada;

    InicializarCarro(&car1, "Assets/PNG/Cars/car_black_2.png", largada_x, largada_y, angulo);
    
    float tempo_jogador = 0;
    float tempo_volta_bot[3] = { 0, 0, 0 };
    float melhor_volta_bot[3] = { 0, 0, 0 };
    float tempo_bot[3] = { 0, 0, 0 };

    int largada_bot_x[3];
    int largada_bot_y[3];

    for (int i = 0; i < 3; i++) {
        largada_bot_x[i] = pista1.largadaBots[i].x;
        largada_bot_y[i] = pista1.largadaBots[i].y;
    }

    carro bots[3];
    InicializarCarro(&bots[0], "Assets/PNG/Cars/car_blue_1.png",        largada_bot_x[0], largada_bot_y[0], 90);
    InicializarCarro(&bots[1], "Assets/PNG/Cars/car_green_small_5.png", largada_bot_x[1], largada_bot_y[1], 90);
    InicializarCarro(&bots[2], "Assets/PNG/Cars/car_yellow_3.png",      largada_bot_x[2], largada_bot_y[2], 90);
    
    int desvio_bot[3];
    int checkpoint_anterios_dos_bot[3] = { 0, 0, 0 };
    float velocidade_bot[3] = { 0, 0, 0 };

    for (int i = 0; i < 3; i++) {
        desvio_bot[i] = GetRandomValue(-110, 110);
        velocidade_bot[i] = GetRandomValue(1000, 1000);
    }

    struct resultados resultados[4];

    Camera2D camera = {
        .offset = (Vector2){larguraTela / 2, alturaTela / 2},
        .target = (Vector2){car1.posx, car1.posy},
        .rotation = 0,
        .zoom = 1.0,
    };

    ESTADO estadoatual = INICIO;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        Vector2 mouse = GetMousePosition();

        if (estadoatual == CORRENDO) {
           
            StopMusicStream(musicamenu);
            if (!IsMusicStreamPlaying(musicacorrida)) {
                PlayMusicStream(musicacorrida);
            }
            UpdateMusicStream(musicacorrida);

            // Som do carro
            if (!IsSoundPlaying(sommotor)) {
                PlaySound(sommotor);
            }
            if ((IsKeyDown(KEY_SPACE)) && car1.speed > 250) {
                if (!IsSoundPlaying(drift)) {
                    PlaySound(drift);  
                }
            } else {
                StopSound(drift);
            }
            
            float vel = car1.speed;
            if (vel < 0) {
                vel = -vel;
            }
            float pitch = (0.75 + vel / 1000) * 1.25;
            SetSoundPitch(sommotor, pitch);
            float oldX = car1.posx, oldY = car1.posy;
        
            AtualizarCarro(&car1, dt);
            
            if (largada > 0) {
                if(!IsSoundPlaying(contador)){
                    PlaySound(contador);
                    som_da_largada = true;
                }
                largada -= dt;
                if (car1.speed > 100) {
                    car1.speed = 0;
                }
            } else {
                pista1.tempoVoltaAtual += dt; 
                tempo_jogador += dt;
                int voltaAnterior = car1.voltas;
                AtualizarPista(&pista1, &car1, oldX, oldY, dt);

                if (car1.voltas > voltaAnterior) {
                    if (pista1.melhorVolta == 0.0 || pista1.tempoVoltaAtual < pista1.melhorVolta) {
                        pista1.melhorVolta = pista1.tempoVoltaAtual;
                    }
                    pista1.tempoVoltaAtual = 0.0;
                }

                for (int i = 0; i < 3; i++) {
                    float oldBotX = bots[i].posx;
                    float oldBotY = bots[i].posy;
                    int voltaAnteriorBot = bots[i].voltas;

                if(bots[i].voltas <= pista1.totalVoltas) {
                    tempo_volta_bot[i] += dt;
                    tempo_bot[i] += dt;
                }

                    if (bots[i].checkpoint_atual != checkpoint_anterios_dos_bot[i]) {
                        velocidade_bot[i] = GetRandomValue(1000, 1200);
                        desvio_bot[i] = GetRandomValue(-70, 70);
                        checkpoint_anterios_dos_bot[i] = bots[i].checkpoint_atual;
                    }

                    AtualizarBot(&bots[i], pista1, velocidade_bot[i], desvio_bot[i], dt);
                    AtualizarPista(&pista1, &bots[i], oldBotX, oldBotY, dt);
                    
                    if (bots[i].voltas > voltaAnteriorBot) {
                        if (melhor_volta_bot[i] == 0 || tempo_volta_bot[i] < melhor_volta_bot[i]) {
                            melhor_volta_bot[i] = tempo_volta_bot[i];
                        } 
                        tempo_volta_bot[i] = 0;
                    }
                }

                
                for (int i = 0; i < 3; i++) {
                    ColidirCarros(&car1, &bots[i], batida);
                }

                ColidirCarros(&bots[0], &bots[1], semsom);
                ColidirCarros(&bots[0], &bots[2], semsom);
                ColidirCarros(&bots[1], &bots[2], semsom);
            }

            float larguraMapa = pista1.textura.width * pista1.escala;
            float alturaMapa  = pista1.textura.height * pista1.escala;

            float minX = larguraTela / 2;
            float maxX = larguraMapa - (larguraTela / 2);

            float minY = alturaTela / 2;
            float maxY = alturaMapa - (alturaTela / 2);

            if (larguraMapa <= larguraTela) {
                camera.target.x = larguraMapa / 2;
            } else {
                camera.target.x = Clamp(car1.posx, minX, maxX);
            }

            if (alturaMapa <= alturaTela) {
                camera.target.y = alturaMapa / 2;
            } else {
                camera.target.y = Clamp(car1.posy, minY, maxY);
            }
        }

        BeginDrawing();
            ClearBackground(BLACK);
            DrawTextureEx(painelpista1, (Vector2){-150, -100}, 0.0, 1.4, WHITE);
            DrawRectangle(0, 0, larguraTela, alturaTela, Fade(BLACK, 0.7));
            
            if (IsKeyPressed(KEY_BACKSPACE)) {
                estadoatual = SAIR;
            }

            if (estadoatual == INICIO) {
                StopSound(sommotor);
              
                Rectangle botao_jogar = {490, 360, 300, 55};
                bool mouse_por_cima = CheckCollisionPointRec(mouse, botao_jogar);

                Rectangle botao_sair = {490, 425, 300, 55};
                bool mouse_botao_sair = CheckCollisionPointRec(mouse, botao_sair);

                StopMusicStream(musicacorrida);
                if (!IsMusicStreamPlaying(musicamenu)) {
                    PlayMusicStream(musicamenu);
                }
                UpdateMusicStream(musicamenu);

                DrawText("BABY SPEED", 434, 224, 65, BLACK);
                DrawText("BABY SPEED", 430, 220, 65, YELLOW);

                DrawRectangleRec(botao_jogar, mouse_por_cima ? GOLD : YELLOW);
                DrawRectangleLinesEx(botao_jogar, 3, WHITE);               
                DrawText("JOGAR (ENTER)", 538, 375, 26, BLACK);
                
                DrawRectangleRec(botao_sair, mouse_botao_sair ? GOLD : YELLOW);
                DrawRectangleLinesEx(botao_sair, 3, WHITE);
                DrawText("SAIR (ESC)", 568, 440, 26, BLACK);
                
                float y_do_carrinho = mouse_botao_sair ? 452 : 387;
                DrawTexturePro(car1.carro_textura,
                (Rectangle){0, 0, car1.carro_textura.width, car1.carro_textura.height},
                (Rectangle){445, y_do_carrinho, 34, 58},
                (Vector2){17, 29}, 90, WHITE);

                DrawText("W/A/S/D: Dirigir  |  ESPACO: Drift  |  P: Pausar", 390, 700, 20, LIGHTGRAY);

                if (mouse_por_cima && IsMouseButtonPressed(MOUSE_LEFT_BUTTON) || IsKeyPressed(KEY_ENTER)) {
                    estadoatual = SELECAO;
                }
                
                if(mouse_botao_sair && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                    estadoatual = SAIR;
                }
            }

            if (estadoatual == SELECAO) {
                ShowCursor();
                UpdateMusicStream(musicamenu);

                Rectangle mapa1 = {240, 220, 340, 320};
                Rectangle mapa2 = {700, 220, 340, 320};
                Rectangle botao_voltar = {515, 610, 250, 50};

                bool mapa1_mouse = CheckCollisionPointRec(mouse, mapa1);
                bool mapa2_mouse = CheckCollisionPointRec(mouse, mapa2);
                bool botao_voltar2 = CheckCollisionPointRec(mouse, botao_voltar);

                DrawText("SELECIONE A PISTA", 414, 114, 45, BLACK);
                DrawText("SELECIONE A PISTA", 410, 110, 45, YELLOW);

                DrawRectangleRec(mapa1, mapa1_mouse ? GOLD : YELLOW);
                DrawRectangleLinesEx(mapa1, 3, WHITE);
                DrawTextureEx(painelpista1, (Vector2){265, 240}, 0.0, 0.14, WHITE);
                DrawText("PISTA 1", 358, 485, 28, BLACK);

                DrawRectangleRec(mapa2, mapa2_mouse ? GOLD : YELLOW);
                DrawRectangleLinesEx(mapa2, 3, WHITE);
                DrawTexturePro(
                    painelpista2,
                    (Rectangle){ 0, 0, (float)painelpista2.width, (float)painelpista2.height },
                    (Rectangle){ 726, 240, 287, 201 },
                    (Vector2){ 0, 0 },
                    0.0,
                    WHITE
                    );
                
                DrawText("PISTA 2", 815, 485, 28, BLACK);

                
                DrawRectangleRec(botao_voltar, botao_voltar2 ? GOLD : YELLOW);
                DrawRectangleLinesEx(botao_voltar, 3, WHITE);
                DrawText("VOLTAR", 588, 622, 26, BLACK);

                if (mapa1_mouse && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    DescarregarPista(&pista1);
                    InicializarPista(&pista1, 1, 4.0);

                    largada_x = pista1.largadaJogador.x;
                    largada_y = pista1.largadaJogador.y;
                    angulo = pista1.anguloLargada;

                    car1.posx = largada_x;
                    car1.posy = largada_y;
                    car1.rotacao_carro = angulo;
                    car1.angulo_movimento = angulo;
                    car1.speed = 0;
                    car1.voltas = 1;
                    car1.checkpoint_atual = 0;
                    car1.totalRastros = 0;
                    car1.indiceRastro = 0;

                    tempo_jogador = 0;

                    for (int i = 0; i < 3; i++) {
                        largada_bot_x[i] = pista1.largadaBots[i].x;
                        largada_bot_y[i] = pista1.largadaBots[i].y;
                        bots[i].posx = largada_bot_x[i];
                        bots[i].posy = largada_bot_y[i];
                        bots[i].rotacao_carro = angulo;
                        bots[i].speed = 0;
                        bots[i].voltas = 1;
                        bots[i].checkpoint_atual = 0;
                        checkpoint_anterios_dos_bot[i] = 0;
                        tempo_volta_bot[i] = 0;
                        melhor_volta_bot[i] = 0;
                        tempo_bot[i] = 0;
                    }

                    largada = 3;
                    som_da_largada = false;
                    estadoatual = CORRENDO;
                }

               
            if (mapa1_mouse) {
                    DrawTexturePro(car1.carro_textura,
                    (Rectangle){0, 0, car1.carro_textura.width, car1.carro_textura.height},
                    (Rectangle){200, 380, 34, 58},
                    (Vector2){17, 29}, 90, WHITE);
                }   
            if (mapa2_mouse) {
                DrawTexturePro(car1.carro_textura,
                (Rectangle){0, 0, car1.carro_textura.width, car1.carro_textura.height},
                (Rectangle){660, 380, 34, 58},
                (Vector2){17, 29}, 90, WHITE);
            }
               
                if (mapa2_mouse && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    DescarregarPista(&pista1);
                    InicializarPista(&pista1, 2, 4.0);

                    largada_x = pista1.largadaJogador.x;
                    largada_y = pista1.largadaJogador.y;
                    angulo = pista1.anguloLargada;

                    car1.posx = largada_x;
                    car1.posy = largada_y;
                    car1.rotacao_carro = angulo;
                    car1.angulo_movimento = angulo;
                    car1.speed = 0;
                    car1.voltas = 1;
                    car1.checkpoint_atual = 0;
                    car1.totalRastros = 0;
                    car1.indiceRastro = 0;

                    tempo_jogador = 0;

                    for (int i = 0; i < 3; i++) {
                        largada_bot_x[i] = pista1.largadaBots[i].x;
                        largada_bot_y[i] = pista1.largadaBots[i].y;
                        bots[i].posx = largada_bot_x[i];
                        bots[i].posy = largada_bot_y[i];
                        bots[i].rotacao_carro = angulo;
                        bots[i].speed = 0;
                        bots[i].voltas = 1;
                        bots[i].checkpoint_atual = 0;
                        checkpoint_anterios_dos_bot[i] = 0;
                        tempo_volta_bot[i] = 0;
                        melhor_volta_bot[i] = 0;
                        tempo_bot[i] = 0;
                    }

                    largada = 3;
                    som_da_largada = false;
                    estadoatual = CORRENDO;
                }

                if ((botao_voltar2 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) || IsKeyPressed(KEY_BACKSPACE)) {
                    estadoatual = INICIO;
                }
            }
            
            if (estadoatual == CORRENDO) {
                if (!IsCursorHidden()) {
                    HideCursor();
                }
                BeginMode2D(camera);
                    DesenharPista(pista1, car1);
                    DesenharCarro(car1);
                    for (int i = 0; i < 3; i++) {
                        DesenharCarro(bots[i]);
                    }
                EndMode2D();

                //Vector2 minimap = { 0, 590 };
                //DrawTextureEx(pista1.textura, minimap, 0.0, 0.13, WHITE);
                
                //DrawCircle(minimap.x + car1.posx * 0.13 / 4, minimap.y + car1.posy * 0.13 / 4, 4, RED);
                //DrawCircle(minimap.x + bots[0].posx * 0.13 / 4, minimap.y + bots[0].posy * 0.13 / 4, 3, BLUE);
                //DrawCircle(minimap.x + bots[1].posx * 0.13 / 4, minimap.y + bots[1].posy * 0.13 / 4, 3, GREEN);
                //DrawCircle(minimap.x + bots[2].posx * 0.13 / 4, minimap.y + bots[2].posy * 0.13 / 4, 3, YELLOW);

                if (IsKeyPressed(KEY_P)) {
                    estadoatual = PAUSADO;
                }
                
                if (largada > 0) {
                    int numero = (int)largada + 1;
                    DrawText(TextFormat("%d", numero), larguraTela / 2 - 20, alturaTela / 2 - 50, 100, YELLOW);
                }

                //DrawText(TextFormat("X: %.0f  Y: %.0f  Angulo: %.0f", car1.posx, car1.posy, car1.rotacao_carro), 20, 140, 25, GREEN);

                int kmh = car1.speed * 0.243;
                if (car1.speed < 0) { 
                    kmh = -car1.speed * 0.243;
                }
                if (largada > 0) {
                    kmh = 0;
                }

                DrawRectangle(larguraTela - 190, alturaTela - 90, 170, 70, Fade(BLACK, 0.6));
                DrawText(TextFormat("%03d", kmh), larguraTela - 175, alturaTela - 78, 42, WHITE);
                DrawText("KM/H", larguraTela - 80, alturaTela - 62, 20, YELLOW);

            
                DrawRectangle(10, 10, 240, 110, BLACK);
                DrawText(TextFormat("Volta: %d / %d", car1.voltas, pista1.totalVoltas), 20, 20, 22, WHITE);
                DrawText(TextFormat("Tempo da Volta: %.2f", pista1.tempoVoltaAtual), 20, 52, 22, WHITE);
                DrawText(TextFormat("Melhor Volta: %.2f", pista1.melhorVolta), 20, 82, 22, WHITE);

                if (car1.voltas > pista1.totalVoltas) {
                    resultados[0].nome = "JOGADOR";
                    resultados[0].cor = WHITE;
                    resultados[0].melhorVolta = pista1.melhorVolta;
                    resultados[0].tempoTotal = tempo_jogador;
                    resultados[0].voltas = car1.voltas;
                    resultados[0].checkpoint = car1.checkpoint_atual;

                    char *nomesBots[3] = { "Azul", "Verde", "Amarelo" };
                    Color coresBots[3] = { SKYBLUE, GREEN, YELLOW };

                    for (int i = 0; i < 3; i++) {
                        resultados[i + 1].nome = nomesBots[i];
                        resultados[i + 1].cor = coresBots[i];
                        resultados[i + 1].melhorVolta = melhor_volta_bot[i];
                        resultados[i + 1].tempoTotal = tempo_bot[i];
                        resultados[i + 1].voltas = bots[i].voltas;
                        resultados[i + 1].checkpoint = bots[i].checkpoint_atual;
                    }

                    for (int i = 0; i < 3; i++) {
                        for (int j = i + 1; j < 4; j++) {
                            if (resultados[j].voltas > resultados[i].voltas ||
                               (resultados[j].voltas == resultados[i].voltas && resultados[j].checkpoint > resultados[i].checkpoint)) {
                                struct resultados temp = resultados[i];
                                resultados[i] = resultados[j];
                                resultados[j] = temp;
                            }
                        }
                    }
                    estadoatual = FIM_CORRIDA;
                }
            } else if (estadoatual == FIM_CORRIDA) {
                StopSound(sommotor);
                ShowCursor();

                Rectangle botao_reinicio = {350, 520, 260, 50};
                Rectangle botao_menu2 = {670, 520, 260, 50};

                bool botao_reinicio1 = CheckCollisionPointRec(mouse, botao_reinicio);
                bool botao_menu3 = CheckCollisionPointRec(mouse, botao_menu2);

                DrawText("Resultados da corrida", 440, 120, 40, YELLOW);
                DrawText("Corredor",     250, 210, 26, YELLOW);
                DrawText("Melhor Volta", 620, 210, 26, YELLOW);
                DrawText("Tempo Total",  900, 210, 26, YELLOW);

                int y = 270;
                for (int i = 0; i < 4; i++) {
                    DrawText(TextFormat("%d. %s", i + 1, resultados[i].nome), 250, y, 24, resultados[i].cor);

                    if (resultados[i].melhorVolta > 0) {
                        DrawText(TextFormat("%.2f s", resultados[i].melhorVolta), 620, y, 24, WHITE);
                    } else {
                        DrawText("--", 620, y, 24, GRAY);
                    }

                if (resultados[i].voltas > pista1.totalVoltas) {
                    DrawText(TextFormat("%.2f s", resultados[i].tempoTotal), 900, y, 24, WHITE);
                } else {
                      DrawText("--", 900, y, 24, GRAY);
                }
                    y += 50;
                }

                DrawRectangleRec(botao_reinicio, botao_reinicio1 ? GOLD : YELLOW);
                DrawRectangleLinesEx(botao_reinicio, 3, WHITE);
                DrawText("REINICIAR (R)", 392, 533, 24, BLACK);
                
                DrawRectangleRec(botao_menu2, botao_menu3 ? GOLD : YELLOW);
                DrawRectangleLinesEx(botao_menu2, 3, WHITE);
                DrawText("MENU (M)", 745, 533, 24, BLACK);

                if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_M) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && (botao_reinicio1 || botao_menu3)) {
                    car1.posx = largada_x;
                    car1.posy = largada_y;
                    car1.rotacao_carro = angulo;
                    car1.speed = 0;
                    car1.angulo_movimento = car1.rotacao_carro;
                    car1.voltas = 1;
                    car1.checkpoint_atual = 0;
                    car1.totalRastros = 0;
                    car1.indiceRastro = 0;

                    som_da_largada = false;

                    pista1.tempoVoltaAtual = 0;
                    pista1.melhorVolta = 0;
                    tempo_jogador = 0;

                    for (int i = 0; i < 3; i++) {
                        bots[i].posx = largada_bot_x[i];
                        bots[i].posy = largada_bot_y[i];
                        bots[i].rotacao_carro = angulo;
                        bots[i].speed = 0;
                        bots[i].voltas = 1;
                        bots[i].checkpoint_atual = 0;
                        checkpoint_anterios_dos_bot[i] = 0;
                        tempo_volta_bot[i] = 0;
                        melhor_volta_bot[i] = 0;
                        tempo_bot[i] = 0;
                    }

                    largada = 3;

                    if (IsKeyPressed(KEY_R) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && botao_reinicio1) {
                        estadoatual = CORRENDO;
                    } else {
                        estadoatual = INICIO;
                    }
                }
            } else if (estadoatual == SAIR) {
                ShowCursor();
                StopSound(sommotor);
                DrawText("Deseja mesmo sair do jogo?", 455, 340, 28, WHITE);

                Rectangle botao_nao = { 670, 430, 160, 50 };
                Rectangle botao_sim = {450, 430, 160, 50 };

                bool botao_fechar = CheckCollisionPointRec(mouse, botao_sim);
                bool botao_continuar = CheckCollisionPointRec(mouse, botao_nao);

                DrawRectangleRec(botao_sim, botao_fechar ? GOLD : YELLOW);
                DrawRectangleLinesEx(botao_sim, 3, WHITE);
                DrawText("SIM", 508, 442, 26, BLACK);

                DrawRectangleRec(botao_nao, botao_continuar ? GOLD : YELLOW);
                DrawRectangleLinesEx(botao_nao, 3, WHITE);
                DrawText("NAO", 724, 442, 26, BLACK);

                if(CheckCollisionPointRec(mouse, botao_sim) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                    CloseWindow();
                }
                if(CheckCollisionPointRec(mouse, botao_nao) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                    estadoatual = INICIO;
                }
            }
       
            if (estadoatual == PAUSADO) {
                ShowCursor();
                
                StopSound(sommotor);
                
                BeginMode2D(camera);
                DesenharPista(pista1, car1);
                DesenharCarro(car1);
                for (int i = 0; i < 3; i++) {
                        DesenharCarro(bots[i]);
                    }
                EndMode2D();
                DrawRectangle(0, 0, larguraTela, alturaTela, Fade(BLACK, 0.65));
                
                Rectangle continua = {490, 320, 300, 50};
                Rectangle reinicia = {490, 385, 300 , 50};
                Rectangle botao_menu = {490, 450, 300, 50};

                bool continua1 = CheckCollisionPointRec(mouse, continua);
                bool reinicia1 = CheckCollisionPointRec(mouse, reinicia);
                bool botao_menu1 = CheckCollisionPointRec(mouse, botao_menu);

                DrawRectangleRec(continua, continua1 ? GOLD : YELLOW);
                DrawRectangleRec(reinicia, reinicia1 ? GOLD : YELLOW);
                DrawRectangleRec(botao_menu, botao_menu1 ? GOLD : YELLOW);

                DrawText("PAUSADO", 550, 260, 40, YELLOW);
                DrawText("CONTINUAR(ENTER)", 568, 333, 24, BLACK);
                DrawText("REINICIA(R)", 576, 398, 24, BLACK);
                DrawText("MENU(M)", 605, 463, 24, BLACK);
                    
                if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && continua1) {
                    estadoatual = CORRENDO;
                }

                if(IsKeyPressed(KEY_M) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && botao_menu1){
                    estadoatual = INICIO;
                    car1.posx = largada_x;
                    car1.posy = largada_y;
                    car1.rotacao_carro = angulo;
                    car1.speed = 0.0;
                    car1.angulo_movimento = car1.rotacao_carro;
                    car1.voltas = 1;
                    car1.checkpoint_atual = 0;
                    car1.totalRastros = 0;
                    car1.indiceRastro = 0;

                    som_da_largada = false;

                    pista1.tempoVoltaAtual = 0;
                    pista1.melhorVolta = 0;
                    tempo_jogador = 0;

                    for (int i = 0; i < 3; i++) {
                        bots[i].posx = largada_bot_x[i];
                        bots[i].posy = largada_bot_y[i];
                        bots[i].rotacao_carro = angulo;
                        bots[i].speed = 0;
                        bots[i].voltas = 1;
                        bots[i].checkpoint_atual = 0;
                        checkpoint_anterios_dos_bot[i] = 0;
                        tempo_volta_bot[i] = 0;
                        melhor_volta_bot[i] = 0;
                        tempo_bot[i] = 0;
                    }

                    largada = 3;
                }

                if (IsKeyPressed(KEY_R) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && reinicia1) {
                    car1.posx = largada_x;
                    car1.posy = largada_y;
                    car1.rotacao_carro = angulo;
                    car1.speed = 0.0;
                    car1.angulo_movimento = car1.rotacao_carro;
                    car1.voltas = 1;
                    car1.checkpoint_atual = 0;
                    car1.totalRastros = 0;
                    car1.indiceRastro = 0;

                    som_da_largada = false;

                    pista1.tempoVoltaAtual = 0;
                    pista1.melhorVolta = 0;
                    tempo_jogador = 0;

                    for (int i = 0; i < 3; i++) {
                        bots[i].posx = largada_bot_x[i];
                        bots[i].posy = largada_bot_y[i];
                        bots[i].rotacao_carro = angulo;
                        bots[i].speed = 0;
                        bots[i].voltas = 1;
                        bots[i].checkpoint_atual = 0;
                        checkpoint_anterios_dos_bot[i] = 0;
                        tempo_volta_bot[i] = 0;
                        melhor_volta_bot[i] = 0;
                        tempo_bot[i] = 0;
                    }

                    largada = 3;
                    estadoatual = CORRENDO;
                }
            }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

/*
=========================================================================
COLA DE REFERÊNCIA - RAYLIB E RAYMATH (JOGO DE CORRIDA)
=========================================================================

-------------------------------------------------------------------------
1. JANELA, LOOP E TEMPO (Você já usa)
-------------------------------------------------------------------------
InitWindow(1280, 768, "titulo");   // Cria a janela do jogo
SetTargetFPS(60);                  // Trava o jogo em 60 quadros por segundo
WindowShouldClose();               // Retorna true se clicar no X ou apertar ESC
GetFrameTime();                    // Retorna o dt (tempo de 1 frame, ~0.016s)
BeginDrawing();                    // Inicia o desenho do frame na tela
EndDrawing();                      // Finaliza e mostra o frame na tela
ClearBackground(BLACK);            // Limpa a tela com uma cor antes de desenhar
CloseWindow();                     // Fecha a janela ao sair

-------------------------------------------------------------------------
2. IMAGENS E TEXTURAS (Você já usa + vai usar no mini-mapa)
-------------------------------------------------------------------------
LoadTexture("caminho.png");        // Carrega imagem direto na placa de vídeo (para desenhar)
LoadImage("caminho.png");          // Carrega imagem na RAM (você usa na máscara da pista)
GetImageColor(mascara, x, y);      // Lê a cor RGB de um pixel da máscara (asfalto/grama/parede)
DrawTextureEx(tex, pos, rot, esc, WHITE); // Desenha textura com posição, rotação e escala
                                          // -> Você já usa na pista e VAI USAR no mini-mapa (escala 0.04)
DrawTexturePro(...);               // Desenha textura girando pelo centro (você usa no carro)
UnloadTexture(tex);                // Libera textura da memória no final
UnloadImage(img);                  // Libera imagem da memória no final

-------------------------------------------------------------------------
3. CÂMERA 2D (Você já usa + vai usar para tremor de batida)
-------------------------------------------------------------------------
Camera2D camera;                   // Struct com offset (centro na tela), target (quem segue) e zoom
BeginMode2D(camera);               // Tudo desenhado aqui dentro se move com a câmera (pista e carros)
EndMode2D();                       // Tudo desenhado depois fica fixo na tela (HUD, KM/H, mini-mapa)

// Dica para tremor leve na batida:
// Alterar camera.offset por alguns décimos de segundo e depois voltar para {larguraTela/2, alturaTela/2}

-------------------------------------------------------------------------
4. COLISÕES (Você já usa + vai usar entre carros e nos botões)
-------------------------------------------------------------------------
// Você já usa nos checkpoints e linha de chegada:
CheckCollisionPointRec(centroCarro, retangulo);

// Você VAI USAR para colisão entre os carros (não trava quando o carro gira):
CheckCollisionCircles(posCarro1, 35, posCarro2, 35);

// Você VAI USAR para clicar com o mouse no botão da tela SAIR ou INICIO:
CheckCollisionPointRec(GetMousePosition(), retanguloBotao);

-------------------------------------------------------------------------
5. VETORES E MATEMÁTICA - raymath.h (Você já usa + vai usar na colisão e ranking)
-------------------------------------------------------------------------
Vector2 pos = { x, y };            // Struct da Raylib que guarda x e y juntos (pos.x e pos.y)
Clamp(valor, min, max);            // Você já usa para travar a câmera nas bordas do mapa

// Você VAI USAR na colisão entre carros e para desempatar o ranking (1º a 4º):
Vector2Distance(pos1, pos2);       // Calcula a distância exata entre dois pontos
Vector2Subtract(pos2, pos1);       // Calcula a diferença (pos2 - pos1)
Vector2Normalize(vetor);           // Deixa o vetor com tamanho 1 (só a direção do empurrão)
Vector2Scale(vetor, tamanho);      // Multiplica a direção pela força do empurrão

-------------------------------------------------------------------------
6. TECLADO E MOUSE (Você já usa + vai usar no botão SAIR)
-------------------------------------------------------------------------
IsKeyDown(KEY_W);                  // Verdadeiro ENQUANTO a tecla estiver segurada (acelerar/virar)
IsKeyPressed(KEY_ENTER);           // Verdadeiro APENAS NO INSTANTE em que aperta (menus, pause, R)

// Você VAI USAR para o botão da tela SAIR funcionar com o mouse:
GetMousePosition();                      // Retorna o Vector2 (x, y) da seta do mouse
IsMouseButtonPressed(MOUSE_LEFT_BUTTON); // Verdadeiro no clique esquerdo do mouse

-------------------------------------------------------------------------
7. DESENHO DE FORMAS E TEXTO - HUD, Semáforo e Mini-mapa
-------------------------------------------------------------------------
DrawText("Texto", x, y, tam, COR); // Você já usa para escrever na tela
TextFormat("Volta: %d", v);        // Você já usa para juntar texto com variáveis
DrawRectangle(x, y, w, h, COR);    // Você já usa nas caixas do HUD (velocímetro e voltas)
DrawRectangleRec(rect, COR);       // Você já usa no botão BEIGE da tela SAIR
DrawRectangleLinesEx(rect, 4, COR);// Você já usa no debug dos checkpoints (lembrar de tirar no final)
Fade(BLACK, 0.6f);                 // Você já usa para deixar o fundo do velocímetro transparente

// Você VAI USAR no semáforo de largada e nos pontinhos do mini-mapa:
DrawCircle(x, y, raio, COR);       // Desenha círculo preenchido (luzes do semáforo e carros no mini-mapa)
DrawCircleLines(x, y, raio, COR);  // Desenha contorno de círculo (ótimo para testar o raio da colisão)

-------------------------------------------------------------------------
8. ÁUDIO (Você já usa + vai usar para batida e bipe da largada)
-------------------------------------------------------------------------
InitAudioDevice();                 // Você já usa para ligar o som
LoadSound("arquivo.wav");          // Você já usa para carregar o motor
PlaySound(som);                    // Você já usa para tocar (vai usar também no som de batida e bipe)
StopSound(som);                    // Você já usa nos menus para parar o motor
IsSoundPlaying(som);               // Você já usa para manter o som do motor em loop
SetSoundPitch(som, pitch);         // Você já usa para acelerar o ronco do motor conforme a velocidade
UnloadSound(som);                  // Liberar os sons no final antes do CloseWindow()
CloseAudioDevice();                // Fechar o áudio no final antes do CloseWindow()

-------------------------------------------------------------------------
9. EXEMPLO PRONTO DE COLISÃO ENTRE CARROS (Para colocar no car.c)
-------------------------------------------------------------------------
void ColidirCarros(carro *c1, carro *c2) {
    Vector2 pos1 = { c1->posx, c1->posy };
    Vector2 pos2 = { c2->posx, c2->posy };
    float raio = 35;

    if (CheckCollisionCircles(pos1, raio, pos2, raio)) {
        float dist = Vector2Distance(pos1, pos2);

        if (dist > 0) {
            float empurrao = (raio * 2) - dist;
            Vector2 diferenca = Vector2Subtract(pos2, pos1);
            Vector2 direcao = Vector2Normalize(diferenca);
            Vector2 afastamento = Vector2Scale(direcao, empurrao / 2);

            c1->posx -= afastamento.x;
            c1->posy -= afastamento.y;
            c2->posx += afastamento.x;
            c2->posy += afastamento.y;

            c1->speed *= 0.85;
            c2->speed *= 0.85;
        }
    }
}
=========================================================================
*/
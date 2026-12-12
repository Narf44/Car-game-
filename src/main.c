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

int main() {
    int larguraTela = 1280; 
    int alturaTela = 768;

    carro car1;
    Pista pista1;

    InitWindow(larguraTela, alturaTela, "teste");
    SetTargetFPS(60);
    
    //sons do jogo
    InitAudioDevice();
    Sound sommotor = LoadSound("Assets/Sons/engine_heavy_loop.wav");
    Sound batida = LoadSound("Assets/Sons/592388__magnuswaker__car-crash-with-glass.wav");
    Sound drift = LoadSound("Assets/Sons/737192__sadiquecat__distant-car-tire-screetch.wav");
    Sound semsom = { 0 };

    SetSoundVolume(sommotor, 0.2); 
    SetSoundVolume(batida, 0.1);   
    SetSoundVolume(drift, 1.0);


    //músicas 
    Music musicamenu = LoadMusicStream("Assets/Sons/739064__neko_4444__race-song-loop.wav");
    Music musicacorrida = LoadMusicStream("Assets/Sons/2012_november_fakeAwake04 back to A minor.wav");
  
    musicamenu.looping = true;
    musicacorrida.looping = true;


    SetMusicVolume(musicamenu, 0.05);
    SetMusicVolume(musicacorrida, 0.35);

    PlayMusicStream(musicamenu);



    float largada_x = 2589;
    float largada_y = 453;
    float angulo = 90;

    InicializarCarro(&car1,"Assets/PNG/Cars/car_black_2.png", 2589, 453, 90);
    InicializarPista(&pista1, "Assets/PNG/Circuito_pista.png", "Assets/PNG/Circuito_mascara.png", 4.0);
   
    carro bots[3];
    InicializarCarro(&bots[0], "Assets/PNG/Cars/car_blue_1.png",   2479, 452, 90);
    InicializarCarro(&bots[1], "Assets/PNG/Cars/car_green_small_5.png",  2543, 630, 90);
    InicializarCarro(&bots[2], "Assets/PNG/Cars/car_yellow_3.png", 2421, 630, 90);
    
    int desvio_bot[3];
    int checkpoint_anterios_dos_bot[3] = { 0, 0, 0 };
    float velocidade_bot[3] = {0, 0, 0};

    for (int i = 0; i < 3; i++) {
        desvio_bot[i] = GetRandomValue(-110, 110);
        velocidade_bot[i] = GetRandomValue(800, 650);
    }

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
            
        StopMusicStream(musicamenu);
        if (!IsMusicStreamPlaying(musicacorrida)) {
            PlayMusicStream(musicacorrida);
        }
            UpdateMusicStream(musicacorrida);

        //som do carro n mexer
       if(!IsSoundPlaying(sommotor)){
        PlaySound(sommotor);
       }
       if ((IsKeyDown(KEY_SPACE)) && car1.speed > 250) {
            if(!IsSoundPlaying(drift)){
                 PlaySound(drift);  
            }
        }else {
           StopSound(drift);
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
                if (pista1.melhorVolta == 0.0 || pista1.tempoVoltaAtual < pista1.melhorVolta) {
                    pista1.melhorVolta = pista1.tempoVoltaAtual;
                }
                pista1.tempoVoltaAtual = 0.0;
            }
                

                for (int i = 0; i < 3; i++) {
                    float oldBotX = bots[i].posx;
                    float oldBotY = bots[i].posy;

                    if(bots[i].checkpoint_atual != checkpoint_anterios_dos_bot[i]){
                        velocidade_bot[i] = GetRandomValue(700, 900);
                        desvio_bot[i] = GetRandomValue(-110, 110);
                        checkpoint_anterios_dos_bot[i] = bots[i].checkpoint_atual;
                    }

                    AtualizarBot(&bots[i], pista1, velocidade_bot[i], desvio_bot[i], dt);
                    AtualizarPista(&pista1, &bots[i], oldBotX, oldBotY, dt);
                }
                    // Jogador batendo nos 3 bots
                    for (int i = 0; i < 3; i++) {
                         ColidirCarros(&car1, &bots[i], batida);
                    }

// Bots batendo entre si
                    ColidirCarros(&bots[0], &bots[1], semsom);
                    ColidirCarros(&bots[0], &bots[2], semsom);
                    ColidirCarros(&bots[1], &bots[2], semsom);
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
              
            StopMusicStream(musicacorrida);
            if (!IsMusicStreamPlaying(musicamenu)) {
                PlayMusicStream(musicamenu);
            }
            UpdateMusicStream(musicamenu);
            

                DrawText("Pressione ENTER para começar a correr", 450, 374, 20, WHITE);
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

                Vector2 minimap = { 0, 590 };
                DrawTextureEx(pista1.textura, minimap, 0.0, 0.13, WHITE);
                
                DrawCircle(minimap.x + car1.posx * 0.13 / 4, minimap.y + car1.posy * 0.13/4 , 4, RED);
                DrawCircle(minimap.x + bots[0].posx * 0.13 / 4, minimap.y + bots[0].posy * 0.13/4, 3, BLUE);
                DrawCircle(minimap.x + bots[1].posx * 0.13 / 4, minimap.y + bots[1].posy * 0.13/4, 3, GREEN);
                DrawCircle(minimap.x + bots[2].posx * 0.13 / 4, minimap.y + bots[2].posy * 0.13/4, 3, YELLOW);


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
                        DrawText("Fim de Corrida!", 490, 260, 40, YELLOW);
                        DrawText(TextFormat("Melhor Volta: %.2f s", pista1.melhorVolta, pista1.totalVoltas), 503, 330, 26, WHITE);
                        DrawText("Pressione 'R' para reiniciar a corrida", 445, 390, 20, WHITE);
                        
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
                DrawText("Deseja mesmo sair do jogo?", 510, 374, 20, WHITE);
            // Draw start page buttons
                Rectangle backButtonRect = { 565, 708, 150, 40 };
                DrawRectangleRec(backButtonRect, BEIGE);
                
            }
       
            if(estadoatual == PAUSADO){
                    StopSound(sommotor);
                    DrawText("PAUSE!", 580, 300, 40, YELLOW);
                    DrawText("Pressione 'ENTER' para retomar a corrida ou 'R' para reiniciar", 330, 370, 20, WHITE);
                        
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
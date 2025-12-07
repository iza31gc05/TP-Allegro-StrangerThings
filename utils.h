#ifndef _UTILS_H_
#define _UTILS_H_

#include <stdlib.h>
#include <stdio.h>
#include "structs.h"
#include "constants.h"
#include "renderer.h"
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>

int randInt(int min, int max);

void must_init(_Bool test, const char* description);

int NumToDigits(int n);

void ClearKeyboardKeys(unsigned char* keyboard_keys);

void ShuffleArrayCarta(Carta* array, int size);

void CriarBaralho(Jogador *jogador);

void CriarBaralhoInimigo(Inimigo *e);

void iniciarJogador(Jogador *j);

void CriarPilhaCompras(Combate *combate, Jogador *jogador);

void CriarMao(Combate *c);

void LimparMao(Combate *c);

void IniciarTurno(Combate *c, Jogador *j);

void criarInimigos(Combate *c);

void jogadaInimigo(Combate *c, Jogador *j, Inimigo *e);

void jogadaBoss(Combate *c, Jogador *j, Inimigo *e);

void ataqueJogador(Combate *c, Inimigo *inimigo);

void ataqueVampiro(Combate *c, Inimigo *inimigo, Jogador *j);

void defesaJogador(Jogador *jogador, Combate *c);

void iniciarCombate(Combate *c, Jogador *p, int rodada);

int VerificarCartaMao(Combate *c);

int VerificarMortes(Combate *c, Jogador *j);

void MudarMusica(Renderer* render, ALLEGRO_AUDIO_STREAM* novaMusica);
#endif
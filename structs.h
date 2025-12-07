#ifndef _STRUCTS_H_
#define _STRUCTS_H_

#include "constants.h"
//! Nesse arquivo está armazenado todas as structs do jogo 

//! --- Cartas ---
//Nessa parte tem quais são os tipos de carta e como a variável Carta é
typedef enum TipoCarta{
    cartaAtaque, //ataca
    cartaDefesa, //cria um escudo
    cartaEspecial, //troca a mão
    cartaNula, //vazio
    cartaVida, //da mais vida para o jogador
    cartaEnergia, //da mais energia para o jogador
    cartaVampiro, //ataca o inimigo e o dano do ataque retorna como escudo para o jogador
} TipoCarta;

typedef struct Carta{
    int custo;
    int efeito;
    TipoCarta tipo;
} Carta;


//! --- Personagens ----
//Nessa parte tem como a var Jogador é, quais são os tipos de inimigos e como a var Inimigo é

//? Struct do Jogador
typedef struct Jogador {
  int vida_atual;
  int vida_maxima;
  int escudo;
  int energia;
  Carta Baralho[TAMbaralho];
} Jogador;

typedef enum TipoInimigo{
    Fraco,
    Forte, 
    Boss,
} TipoInimigo;

typedef struct Inimigo{
    char nome[20];
    int vida_atual;
    int vida_maxima;
    int escudo;
    Carta Baralho[TAMbaralho];
    TipoInimigo tipo;
    int jogadaInimigo;
} Inimigo;


//! --- Jogo ---
//Nessa parte está armazenada as structs necessárias para o combate, ou seja quais são os tipos de turno possiveis, os possíveis 
//estados do jogo e como a var Combate é

typedef enum EstadoCombate{
    TurnoJogadorEscolhaCarta, //o jogador está escolhendo uma carta
    TurnoJogadorEscolhaInimigo, // o jogador está escolhendo qual inimigo atacar
    TurnoInimigo, //os inimigos fazem suas jogadas
    FimdeCombate, /*todos os inimigos morreram ou o jogador morreu*/
} EstadoCombate;

typedef enum EstadoJogo{
    EstadoInicio, //Tela de inicio
    EstadoJogando, //Onde ocorre o combate
    EstadoTransicaoRodada, //Tela de transição das jogadas
    EstadoGameOver, //Tela de fim de jogo
    EstadoVitoria, //Tela de venceu o jogo
} EstadoJogo;

typedef struct Combate{
    Inimigo inimigos[MAXInimigos];
    int indiceInimigo;
    Carta PilhaCompras[TAMPilhaCompras];
    Carta Mao[TAMmao];
    Carta PilhaDescarte[TAMPilhaCompras];
    int indiceMao;
    int indiceCartaDescartada;
    EstadoCombate combateEstado;
    int rodada;
    EstadoJogo jogoEstado;
} Combate;
#endif
#include "renderer.h"

#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "constants.h"
#include "utils.h"
#include "structs.h"

//! Função para renderizar textos
void DrawScaledText(ALLEGRO_FONT* font, ALLEGRO_COLOR color, float x, float y, float xscale, float yscale, int alignment, const char* text) {
  ALLEGRO_TRANSFORM transform;
  al_identity_transform(&transform);  // Start with an identity transform
  al_scale_transform(
      &transform, xscale,
      yscale);  // Apply scaling (e.g., sx=2.0, sy=2.0 for double size)
  al_use_transform(&transform);  // Use the transform for subsequent drawing

  al_draw_text(font, color, x, y, alignment, text);
  // al_draw_text(font, color, x, y, alignment, text);
  al_identity_transform(&transform);
  al_use_transform(&transform);  // Use the transform for subsequent drawing
}
void DrawCenteredScaledText(ALLEGRO_FONT* font, ALLEGRO_COLOR color, float x, float y, float xscale, float yscale, char* text) {
  DrawScaledText(font, color, x, y, xscale, yscale, ALLEGRO_ALIGN_CENTRE, text);
}

//! Função para preencher o struct renderer
//Nessa função, está sendo preenchido todas as informações necessárias para o struct renderer desse jogo (imagens, audio, etc...);
void FillRenderer(Renderer* renderer){
  al_set_new_display_option(ALLEGRO_SAMPLE_BUFFERS, 1, ALLEGRO_SUGGEST);
  al_set_new_display_option(ALLEGRO_SAMPLES, 8, ALLEGRO_SUGGEST);
  al_set_new_bitmap_flags(ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

  renderer->display = al_create_display(DISPLAY_WIDTH, DISPLAY_HEIGHT); //cria uma tela em branco no windows
  must_init(renderer->display, "display");

  renderer->display_buffer = al_create_bitmap(DISPLAY_BUFFER_WIDTH, DISPLAY_BUFFER_HEIGHT); //é o rascunho do allegro, primeiro ele desenha nessa parte para depois por na tela
  must_init(renderer->display_buffer, "display buffer");

  renderer->font = al_create_builtin_font(); //é uma caneta para escrever texto
  must_init(renderer->font, "font");

  //? Carregando todas as imagens do jogo
  renderer->img_background[0] = al_load_bitmap("Imagens/fundoJogo1.jpg");
  must_init(renderer->img_background[0], "fundoJogo1.jpg");
  renderer->img_background[1] = al_load_bitmap("Imagens/fundoJogo2.png");
  must_init(renderer->img_background[1], "fundoJogo2.png");
  renderer->img_background[2] = al_load_bitmap("Imagens/fundoInicio.png");
  must_init(renderer->img_background[2], "fundoInicio.jpg");
  renderer->img_background[3] = al_load_bitmap("Imagens/fundoGameOver.png");
  must_init(renderer->img_background[3], "fundoGameOver.png");
  renderer->img_background[4] = al_load_bitmap("Imagens/fundoVitoria.png");
  must_init(renderer->img_background[4], "fundoVitoria.jpg");

  renderer->img_cartaAtaque[0] = al_load_bitmap("Imagens/cartaAtaque1.png");
  must_init(renderer->img_cartaAtaque[0], "cartaAtaque1.png");
  renderer->img_cartaAtaque[1] = al_load_bitmap("Imagens/cartaAtaque2.png");
  must_init(renderer->img_cartaAtaque[1], "cartaAtaque2.png");
  renderer->img_cartaAtaque[2] = al_load_bitmap("Imagens/cartaAtaque3.png");
  must_init(renderer->img_cartaAtaque[2], "cartaAtaque3.png");
  renderer->img_cartaAtaque[3] = al_load_bitmap("Imagens/cartaAtaque4.png");
  must_init(renderer->img_cartaAtaque[3], "cartaAtaque4.png");
  renderer->img_cartaAtaque[4] = al_load_bitmap("Imagens/cartaAtaque5.png");
  must_init(renderer->img_cartaAtaque[4], "cartaAtaque5.png");
  renderer->img_cartaAtaque[5] = al_load_bitmap("Imagens/cartaAtaque6.png");
  must_init(renderer->img_cartaAtaque[5], "cartaAtaque6.png");

  renderer->img_cartaDefesa[0] = al_load_bitmap("Imagens/cartaDefesa1.png");
  must_init(renderer->img_cartaDefesa[0], "cartaDefesa1.png");
  renderer->img_cartaDefesa[1] = al_load_bitmap("Imagens/cartaDefesa2.png");
  must_init(renderer->img_cartaDefesa[1], "cartaDefesa2.png");
  renderer->img_cartaDefesa[2] = al_load_bitmap("Imagens/cartaDefesa3.png");
  must_init(renderer->img_cartaDefesa[2], "cartaDefesa3.png");
  renderer->img_cartaDefesa[3] = al_load_bitmap("Imagens/cartaDefesa4.png");
  must_init(renderer->img_cartaDefesa[3], "cartaDefesa4.png");
  renderer->img_cartaDefesa[4] = al_load_bitmap("Imagens/cartaDefesa5.png");
  must_init(renderer->img_cartaDefesa[4], "cartaDefesa5.png");
  renderer->img_cartaDefesa[5] = al_load_bitmap("Imagens/cartaDefesa6.png");
  must_init(renderer->img_cartaDefesa[5], "cartaDefesa6.png");

  renderer->img_cartaEspecial[0] = al_load_bitmap("Imagens/cartaEspecial1.png");
  must_init(renderer->img_cartaEspecial[0], "cartaEspecial1.png");
  renderer->img_cartaEspecial[1] = al_load_bitmap("Imagens/cartaEspecial2.png");
  must_init(renderer->img_cartaEspecial[1], "cartaEspecial2.png");
  renderer->img_cartaEspecial[2] = al_load_bitmap("Imagens/cartaEspecial3.png");
  must_init(renderer->img_cartaEspecial[2], "cartaEspecial3.png");
  renderer->img_cartaEspecial[3] = al_load_bitmap("Imagens/cartaEspecial4.png");
  must_init(renderer->img_cartaEspecial[3], "cartaEspecial4.png");
  
  renderer->img_inimigo_fraco[0] = al_load_bitmap("Imagens/demogorgon.png");
  must_init(renderer->img_inimigo_fraco[0], "demogorgon.png");
  renderer->img_inimigo_fraco[1] = al_load_bitmap("Imagens/demodog.png");
  must_init(renderer->img_inimigo_fraco[1], "demodog.png");

  renderer->img_inimigo_forte = al_load_bitmap("Imagens/mindflayer.png");
  must_init(renderer->img_inimigo_forte, "mindflayer.png");

  renderer->img_inimigo_final = al_load_bitmap("Imagens/vecna.png");
  must_init(renderer->img_inimigo_final, "vecna.png");

  renderer->img_jogador = al_load_bitmap("Imagens/eleven.png");
  must_init(renderer->img_jogador, "eleven.png");

  //? Carregando todas os audios do jogo
  renderer->musica_tocando_agora = NULL;
  renderer->musica_geral = al_load_audio_stream("Audio/StrangerThings.wav", 8, 2048*8);
  must_init(renderer->musica_geral, "StrangerThings.ogg");
  renderer->musica_transicaoFinal = al_load_audio_stream("Audio/vecnaTransicao.wav", 8, 2048*4);
  must_init(renderer->musica_transicaoFinal, "vecnaTransicao.ogg");
  renderer->musica_boss = al_load_audio_stream("Audio/vecnaMusica.wav", 8, 2048*8);
  must_init(renderer->musica_boss, "vecnaMusica.ogg");
}

//! Função para renderizar a tela inicial
//Nessa função, está sendo desenhado na tela a imagem que representa a tela inicial do jogo
void RenderInicio(Renderer* renderer, int x, int y){
  float largura_original = al_get_bitmap_width(renderer->img_background[2]);
  float altura_original = al_get_bitmap_height(renderer->img_background[2]);

  al_draw_scaled_bitmap(renderer->img_background[2], 0, 0, largura_original, altura_original, x, y, BACK_WIDTH, BACK_HEIGHT, 0);
}

//! Função para renderizar o fundo do jogo
//Nessa função, há dois momentos:
// - antes do boss final, ou seja, entre as rodadas 1 e 10 vai ser preenchido um fundo
// - quando chegar na rodada do boss final, será preenchido outro fundo
void RenderBackground(Renderer* renderer, int x, int y, int rodada){
  if(rodada <= 11){
    float largura_original = al_get_bitmap_width(renderer->img_background[0]);
    float altura_original = al_get_bitmap_height(renderer->img_background[0]);

    al_draw_scaled_bitmap(renderer->img_background[0], 0, 0, largura_original, altura_original, x, y, BACK_WIDTH, BACK_HEIGHT, 0);
  } else{
    float largura_original = al_get_bitmap_width(renderer->img_background[1]);
    float altura_original = al_get_bitmap_height(renderer->img_background[1]);

    al_draw_scaled_bitmap(renderer->img_background[1], 0, 0, largura_original, altura_original, x, y, BACK_WIDTH, BACK_HEIGHT, 0);
  }
}

//! Função para renderizar a tela de transição de rodada
//Nessa função, há dois momentos:
// - da rodada 1 até a 10, vai aparecer na tela um frase falando qual é a rodada, e uma instrução de que é necessário pressionar 
// espaço para avançar para a próxima rodada
// - na rodada 11, vai aparecer na tela um frase falando que é a rodada final, uma frase para o jogador se preparar enquanto
// vai passar um áudio específico para esse momento
void RenderTransicaoRodada(Renderer* renderer, int x, int y, int rodada){
  if(rodada < 11){
    //? Texto
    al_clear_to_color(al_map_rgb(0, 0, 0));
    char text[30] = "";
    sprintf(text, "RODADA %d", rodada);
    char txt[100] = "";
    sprintf(txt, "Pressione Espaço para avançar");
    
    // Configura a escala do texto
    float x_scale = 15.0;
    float y_scale = 15.0;

    float x_scale1 = 3.0;
    float y_scale1 = 3.0;

    DrawScaledText(renderer->font, al_map_rgb(255, 0, 0), (BACK_WIDTH / x_scale) / 2, (BACK_HEIGHT / y_scale) / 2, x_scale, y_scale, ALLEGRO_ALIGN_CENTRE, text);
    DrawScaledText(renderer->font, al_map_rgb(255, 255, 255), (BACK_WIDTH / x_scale1) / 2, ((BACK_HEIGHT / y_scale1) / 2) - 40, x_scale1, y_scale1, ALLEGRO_ALIGN_CENTRE, txt);
  } else {
    //? Texto
    al_clear_to_color(al_map_rgb(0, 0, 0));
    char text[50] = "";
    sprintf(text, "RODADA FINAL");
    char txt[50] = "";
    sprintf(txt, "PREPARE-SE");
    
    // Configura a escala do texto
    float x_scale = 15.0;
    float y_scale = 15.0;

    DrawScaledText(renderer->font, al_map_rgb(255, 0, 0), (BACK_WIDTH / x_scale) / 2, ((BACK_HEIGHT / y_scale) / 2) - 10, x_scale, y_scale, ALLEGRO_ALIGN_CENTRE, text);
    DrawScaledText(renderer->font, al_map_rgb(255, 255, 255), (BACK_WIDTH / x_scale) / 2, ((BACK_HEIGHT / y_scale) / 2) + 10, x_scale, y_scale, ALLEGRO_ALIGN_CENTRE, txt);
  }
}

//! Função para renderizar a tela de Game Over
//Nessa função, irá renderizar a imagem da tela de Game Over, que é quando o jogador morre
void RenderGameOver(Renderer* renderer, int x, int y){
  float largura_original = al_get_bitmap_width(renderer->img_background[3]);
  float altura_original = al_get_bitmap_height(renderer->img_background[3]);

  al_draw_scaled_bitmap(renderer->img_background[3], 0, 0, largura_original, altura_original, x, y, BACK_WIDTH, BACK_HEIGHT, 0);
}

//! Função para renderizar a tela de Vitória
//Nessa função, irá renderizar a imagem da tela de Vitória, que é quando o jogador derrota o boss final
void RenderVitoria(Renderer* renderer, int x, int y){
  float largura_original = al_get_bitmap_width(renderer->img_background[4]);
  float altura_original = al_get_bitmap_height(renderer->img_background[4]);

  al_draw_scaled_bitmap(renderer->img_background[4], 0, 0, largura_original, altura_original, x, y, BACK_WIDTH, BACK_HEIGHT, 0);
}

//! Função para renderizar a Pilha de Compras
//Nessa função, irá renderizar a pilha de compras (um quadrado cinza no conto inferior esquerdo da tela) e a quantidade 
//de cartas que tem na pilha;
void RenderPilhaCompras(Renderer* renderer, int x_left, int y_top, Combate *c){
  // Desenha o fundo da pilha (Laranja claro)
  al_draw_filled_rounded_rectangle(x_left, y_top, x_left + DECK_WIDTH, y_top + DECK_HEIGHT, 10, 10, al_map_rgb(255, 174, 105));
    
  // Borda da pilha
  al_draw_rounded_rectangle(x_left, y_top, x_left + DECK_WIDTH, y_top + DECK_HEIGHT, 10, 10, al_map_rgb(0, 0, 0), 2);

  //? Contando as cartas da pilha
  int qnt = 0;
  for(int i = 0; i < TAMPilhaCompras; i++){
    if(c->PilhaCompras[i].tipo != cartaNula) qnt++;
  }

  //? Texto
  char text[16] = "";
  sprintf(text, "%d", qnt);
    
  float escala = 2.0;

  // Calculando o CENTRO da pilha 
  float centro_x = x_left + (DECK_WIDTH / 2.0);
  float centro_y = y_top + (DECK_HEIGHT / 2.0) - 5; 

  // Escrevendo na tela o tamanho da pilha
  DrawScaledText(renderer->font, al_map_rgb(0, 0, 0), centro_x / escala, centro_y / escala, escala, escala, ALLEGRO_ALIGN_CENTRE, text);
}

//! Função para renderizar a Pilha de Descarte
//Nessa função, irá renderizar a pilha de descarte (um quadrado cinza no conto inferior direito da tela) e a quantidade 
//de cartas que tem na pilha;
void RenderPilhaDescarte(Renderer* renderer, int x_left, int y_top, Combate *c){
  // Desenha o fundo da pilha (Cinza)
  al_draw_filled_rounded_rectangle(x_left, y_top, x_left + DECK_WIDTH, y_top + DECK_HEIGHT, 10, 10, al_map_rgb(200, 200, 200));
  
  // Borda da pilha
  al_draw_rounded_rectangle(x_left, y_top, x_left + DECK_WIDTH, y_top + DECK_HEIGHT, 10, 10, al_map_rgb(0, 0, 0), 2);

  //? Contando as cartas da pilha
  char text[16] = "";
  sprintf(text, "%d", c->indiceCartaDescartada);
    
  float escala = 2.0;

  // Calculando o CENTRO da pilha 
  float centro_x = x_left + (DECK_WIDTH / 2.0);
  float centro_y = y_top + (DECK_HEIGHT / 2.0) - 5;

  // Escrevendo na tela o tamanho da pilha
  DrawScaledText(renderer->font, al_map_rgb(0, 0, 0), centro_x / escala, centro_y / escala, escala, escala, ALLEGRO_ALIGN_CENTRE, text);
}

//! Função para renderizar a Barra de Vida (inimigos e jogador)
//Nessa função, irá ser renderizado a barra de vida da criatura que chamou essa função; o tamanho da barra leva em 
//conta o tamanho da criatura que invocou ela para a barra ficar proporcional a ela;
void RenderHealthBar(float x_begin, float x_end, float y_down_left, ALLEGRO_FONT* font, int vidaAtual, int vidaMax){
  float mid_y = y_down_left - (HEALTH_BAR_HEIGHT * 0.78);
  float taxa = (float)vidaAtual/vidaMax;

  // Desenha o retagulo de fundo
  al_draw_filled_rounded_rectangle(x_begin - HEALTH_BAR_BACKGROUND_EXTRA - 15, y_down_left - HEALTH_BAR_BACKGROUND_EXTRA,
      x_end + HEALTH_BAR_BACKGROUND_EXTRA + 15,
      y_down_left - HEALTH_BAR_HEIGHT + HEALTH_BAR_BACKGROUND_EXTRA,
      HEALTH_BAR_RX, HEALTH_BAR_RY, al_map_rgb(255, 255, 255));

  // Desenho do Retângulo que vai variando de tamanho de acordo com a vida atual da criatura
  al_draw_filled_rounded_rectangle(x_begin - HEALTH_BAR_BACKGROUND_EXTRA - 15, y_down_left - HEALTH_BAR_BACKGROUND_EXTRA,
      x_begin + HEALTH_BAR_BACKGROUND_EXTRA + (x_end+ 15 - x_begin) * taxa,
      y_down_left - HEALTH_BAR_HEIGHT + HEALTH_BAR_BACKGROUND_EXTRA,
      HEALTH_BAR_RX, HEALTH_BAR_RY, al_map_rgb(255, 50, 0));
  
  //? Texto
  char text[100] = "";
  sprintf(text, "%d/%d", vidaAtual, vidaMax);
  float x_scale = 2.0, y_scale = 2.0;
  DrawScaledText(font, al_map_rgb(0, 0, 0), (x_begin + x_end) / 2.0 / x_scale, mid_y / y_scale, x_scale, y_scale, ALLEGRO_ALIGN_CENTRE, text);
}

//! Função para renderizar a Energia
//Nessa função, irá ser renderizado a energia do jogador atualmente e sinaliza o "máximo" de energia que ele pode ter
//*obs: com a carta especial o jogador pode chegar há um total de 11 na rodada, mas isso só na rodada final, por isso
//* não foi levado em consideração na hora de fazer o render;
void RenderEnergia(const Renderer* renderer, int energia){
    
    ALLEGRO_COLOR cor_fundo = al_map_rgb(255, 215, 0); // Dourado
    ALLEGRO_COLOR cor_borda = al_map_rgb(0, 0, 0);     // Preto

    // 1. Desenha o fundo (Círculo)
    al_draw_filled_circle(ENERGY_BEGIN_X, ENERGY_BEGIN_Y, ENERGY_WIDTH/2, cor_fundo);
    al_draw_circle(ENERGY_BEGIN_X, ENERGY_BEGIN_Y, ENERGY_WIDTH/2, cor_borda, 2);

    // 2. Desenha o Texto
    char text[16] = "";
    sprintf(text, "%d/3", energia); // Mostra "3/3"
    
    // Configura a escala do texto
    float x_scale = 2.0;
    float y_scale = 2.0;

    // Desenha o texto centralizado no X e Y
    DrawScaledText(renderer->font, cor_borda, ENERGY_BEGIN_X / x_scale, (ENERGY_BEGIN_Y - 5) / y_scale, x_scale, y_scale, ALLEGRO_ALIGN_CENTRE, text);
}

//! Função para renderizar o Escudo (inimigos e jogador)
//Nessa função, irá ser renderizado o escudo que aparecerá do lado direito da barra de vida da criatura que chamou essa 
//função
void RenderEscudo(const Renderer* renderer, float x, float y, int escudo){
  //Etapa de verificação: Se não tem escudo, não se deve desenhar ele
  if (escudo <= 0) return;

  int largura = 75;
  ALLEGRO_COLOR cor_fundo = al_map_rgb(0, 200, 255); // Cor Azul Ciano
  ALLEGRO_COLOR cor_borda = al_map_rgb(255, 255, 255); // Borda branca
  ALLEGRO_COLOR cor_texto = al_map_rgb(0, 0, 0);

  // Desenha o Retângulo que representa o escudo
  al_draw_filled_rounded_rectangle(x + 15, y, x + largura, y + HEALTH_BAR_HEIGHT, 5, 5, cor_fundo);
  al_draw_rounded_rectangle(x + 15, y, x + largura, y + HEALTH_BAR_HEIGHT, 5, 5, cor_borda, 2);

  //? Texto
  char text[16];
  sprintf(text, "%d", escudo);
    
  float escala = 2.0; 

  float centro_x = x + 7.5 + (largura / 2);
  float centro_y = y + 5;

  DrawScaledText(renderer->font, cor_texto, centro_x / escala, centro_y / escala, escala, escala, ALLEGRO_ALIGN_CENTRE, text);
}

//! Função para renderizar o Jogador
//Nessa função irá ser renderizado o jogador e tudo ligado a ele, ou seja, irá renderizar:
// - a imagem do jogador
// - a barra de vida dele
// - a energia dele
// - o escudo dele
void RenderJogador(const Renderer* renderer, int begin_x, int begin_y, int width, Jogador *j){
  int mid_y = begin_y + width;
  
  float largura_original = al_get_bitmap_width(renderer->img_jogador);
  float altura_original = al_get_bitmap_height(renderer->img_jogador);
  al_draw_scaled_bitmap(renderer->img_jogador, 0, 0, largura_original, altura_original, begin_x - 70, begin_y - 100, PLAYER_WIDTH, PLAYER_HEIGHT, 0);  
  
  float x_end = begin_x + width;
  float health_bar_y = mid_y + width + 20;
  RenderHealthBar(begin_x, x_end, health_bar_y, renderer->font, j->vida_atual, j->vida_maxima);
  RenderEnergia(renderer, j->energia);
  RenderEscudo(renderer, x_end + 5, health_bar_y - HEALTH_BAR_HEIGHT, j->escudo);
}

//! Função para renderizar uma Carta
//Nessa função, irá ser renderizado uma carta, levando em conta o seu tipo, o seu custo e seu efeito para renderizar 
//modelos diferentes de carta;
void RenderCarta(const Renderer* renderer, int x, int y, Carta carta){
  //tirei o bitmap (a cada segundo a carta era destruida e feita novamente, trava muito o jogo)
  //? Desenho da carta de Ataque
  if(carta.tipo == cartaAtaque){
    if(carta.custo == 0){
      float largura_original = al_get_bitmap_width(renderer->img_cartaAtaque[0]);
      float altura_original = al_get_bitmap_height(renderer->img_cartaAtaque[0]);

      al_draw_scaled_bitmap(renderer->img_cartaAtaque[0], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
    }
    if(carta.custo == 1){
      if(carta.efeito < 3){
        float largura_original = al_get_bitmap_width(renderer->img_cartaAtaque[1]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaAtaque[1]);

        al_draw_scaled_bitmap(renderer->img_cartaAtaque[1], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      }
        float largura_original = al_get_bitmap_width(renderer->img_cartaAtaque[2]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaAtaque[2]);

        al_draw_scaled_bitmap(renderer->img_cartaAtaque[2], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
    }
    if(carta.custo == 2){
      if(carta.efeito < 13){
        float largura_original = al_get_bitmap_width(renderer->img_cartaAtaque[2]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaAtaque[2]);

        al_draw_scaled_bitmap(renderer->img_cartaAtaque[2], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      } else {
        float largura_original = al_get_bitmap_width(renderer->img_cartaAtaque[3]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaAtaque[3]);

        al_draw_scaled_bitmap(renderer->img_cartaAtaque[3], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      }
      
    }
    if(carta.custo == 3){
      if(carta.efeito < 22){
        float largura_original = al_get_bitmap_width(renderer->img_cartaAtaque[4]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaAtaque[4]);

        al_draw_scaled_bitmap(renderer->img_cartaAtaque[4], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      } else{
        float largura_original = al_get_bitmap_width(renderer->img_cartaAtaque[5]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaAtaque[5]);

        al_draw_scaled_bitmap(renderer->img_cartaAtaque[5], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      }
    }
  } 
  //? Desenho da carta de Defesa
  else if(carta.tipo == cartaDefesa){
    if(carta.custo == 0){
      float largura_original = al_get_bitmap_width(renderer->img_cartaDefesa[0]);
      float altura_original = al_get_bitmap_height(renderer->img_cartaDefesa[0]);

      al_draw_scaled_bitmap(renderer->img_cartaDefesa[0], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
    }
    if(carta.custo == 1){
      if(carta.efeito < 3){
        float largura_original = al_get_bitmap_width(renderer->img_cartaDefesa[1]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaDefesa[1]);

        al_draw_scaled_bitmap(renderer->img_cartaDefesa[1], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      }
        float largura_original = al_get_bitmap_width(renderer->img_cartaDefesa[2]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaDefesa[2]);

        al_draw_scaled_bitmap(renderer->img_cartaDefesa[2], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
    }
    if(carta.custo == 2){
      if(carta.efeito < 13){
        float largura_original = al_get_bitmap_width(renderer->img_cartaDefesa[2]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaDefesa[2]);

        al_draw_scaled_bitmap(renderer->img_cartaDefesa[2], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      } else {
        float largura_original = al_get_bitmap_width(renderer->img_cartaDefesa[3]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaDefesa[3]);

        al_draw_scaled_bitmap(renderer->img_cartaDefesa[3], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      }
      
    }
    if(carta.custo == 3){
      if(carta.efeito < 22){
        float largura_original = al_get_bitmap_width(renderer->img_cartaDefesa[4]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaDefesa[4]);

        al_draw_scaled_bitmap(renderer->img_cartaDefesa[4], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      } else{
        float largura_original = al_get_bitmap_width(renderer->img_cartaDefesa[5]);
        float altura_original = al_get_bitmap_height(renderer->img_cartaDefesa[5]);

        al_draw_scaled_bitmap(renderer->img_cartaDefesa[5], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
      }
    }
  } 
  //? Desenho da carta Especial
  else if(carta.tipo == cartaEspecial){
    float largura_original = al_get_bitmap_width(renderer->img_cartaEspecial[0]);
    float altura_original = al_get_bitmap_height(renderer->img_cartaEspecial[0]);

    al_draw_scaled_bitmap(renderer->img_cartaEspecial[0], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
    return;
  } 
  //? Desenho da carta de Vida
  else if(carta.tipo == cartaVida){
    float largura_original = al_get_bitmap_width(renderer->img_cartaEspecial[1]);
    float altura_original = al_get_bitmap_height(renderer->img_cartaEspecial[1]);

    al_draw_scaled_bitmap(renderer->img_cartaEspecial[1], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
    return;
  } 
  //? Desenho da carta de Energia 
  else if(carta.tipo == cartaEnergia){
    float largura_original = al_get_bitmap_width(renderer->img_cartaEspecial[2]);
    float altura_original = al_get_bitmap_height(renderer->img_cartaEspecial[2]);

    al_draw_scaled_bitmap(renderer->img_cartaEspecial[2], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
    return;
  }
  //? Desenho da carta de Vampiro
  else if(carta.tipo == cartaVampiro){
    float largura_original = al_get_bitmap_width(renderer->img_cartaEspecial[3]);
    float altura_original = al_get_bitmap_height(renderer->img_cartaEspecial[3]);

    al_draw_scaled_bitmap(renderer->img_cartaEspecial[3], 0, 0, largura_original, altura_original, x, y, CARD_WIDTH, CARD_HEIGHT, 0);
  }
  
  //? Texto
  float xscale = 3, yscale = 3;

  ALLEGRO_COLOR color1 = al_map_rgb(0, 0, 0);
  ALLEGRO_COLOR color2 = al_map_rgb(255, 255, 255);

  char txtCusto[100];
  sprintf(txtCusto, "%d", carta.custo);
  
  char txtEfeito[100];
  sprintf(txtEfeito, "%d", carta.efeito);
  if(carta.tipo == cartaVampiro){
    DrawScaledText(renderer->font, color2, ((CARD_WIDTH * 0.81) + x) / xscale, ((CARD_HEIGHT * 0.85) + y) / yscale, xscale, yscale, ALLEGRO_ALIGN_CENTRE, txtEfeito);
  } else{
    DrawScaledText(renderer->font, color1, ((CARD_WIDTH * 0.21) + x) / xscale, ((CARD_HEIGHT * 0.09) + y) / yscale, xscale, yscale, ALLEGRO_ALIGN_CENTRE, txtCusto);
    DrawScaledText(renderer->font, color2, ((CARD_WIDTH * 0.81) + x) / xscale, ((CARD_HEIGHT * 0.85) + y) / yscale, xscale, yscale, ALLEGRO_ALIGN_CENTRE, txtEfeito);
  }
}

//! Função para renderizar a Mão do Jogador
//Nessa função, irá ser renderizado todas as cartas da mão do jogador; para isso a função de 'RenderCarta' será utilizada, 
//e será levado em conta o tamanho das cartas para elas não aparecerem uma em cima da outra e também que se uma carta já 
//foi utilizada, ela deve sumir do deck;
void RenderMaoJogador(Renderer* renderer, Combate *c){
  int a = 0;
  //? Loop para verificar quais cartas serão mostradas
  for(int i = 0; i < TAMmao; i++){
    if(c->Mao[i].tipo == cartaNula) continue;

    // Posicionando na tela as cartas
    int posX = HAND_BEGIN_X + (a*TAMEspacamento);
    int posY = HAND_BEGIN_Y;

    //Se a carta for selecionada, ela deve aparecer um pouco acima das outras
    if(i == c->indiceMao){
      posY -= 40;
    } 
    
    //? Chamando a função
    RenderCarta(renderer, posX, posY, c->Mao[i]);
    a++;
  }

}

//! Função para renderizar a Intenção do Inimigo (forte, fraco e boss)
//Nessa função, irá ser renderizado a intenção do inimigo, ou seja, irá receber quantas cartas ele irá jogar no seu 
//turno, pegar as informações dessas cartas e mostrar na tela por meio de círculos(vermelho para ataque e azul para 
//defesa) que no meio possue o número do efeito dessas cartas;
void RenderIntencaoInimigo(const Renderer* renderer, float x, float y, Inimigo* e) {
  // Procura a primeira carta não-nula no baralho do inimigo
  int aux = 0;
  int b = 0;
  float escala = 2.8;
  while(aux < e->jogadaInimigo){
    int proxima_carta_idx = -1;
    //* Procurando por uma carta válida
    for (int k = b; k < TAMbaralho; k++) {
      if (e->Baralho[k].tipo != cartaNula) {
        proxima_carta_idx = k;
        b++;
        break; 
      }
      b++;
    }
    int posX = x + (aux*60);

    //Achado essa carta, irá ser desenhado na tela:
    if (proxima_carta_idx != -1) {
        Carta prox = e->Baralho[proxima_carta_idx];
        // Desenha ícone baseada no tipo da carta
        if (prox.tipo == cartaAtaque) {
            //Ataque (Círculo Vermelho com valor)
            al_draw_filled_circle(posX, y, 30, al_map_rgb(200, 50, 50));
            al_draw_circle(posX, y, 30, al_map_rgb(0, 0, 0), 2);
            char text[16];
            sprintf(text, "%d", e->Baralho[proxima_carta_idx].efeito);
            DrawScaledText(renderer->font, al_map_rgb(255, 255, 255), posX/escala, (y - 9)/escala, escala, escala, ALLEGRO_ALIGN_CENTRE, text);
        } 
        else if (prox.tipo == cartaDefesa) {
            //Defesa (Círculo Azul)
            al_draw_filled_circle(posX, y, 30, al_map_rgb(50, 50, 200));
            al_draw_circle(posX, y, 30, al_map_rgb(0, 0, 0), 2);
            char text[16];
            sprintf(text, "%d", e->Baralho[proxima_carta_idx].efeito);
            DrawScaledText(renderer->font, al_map_rgb(255, 255, 255), posX / escala, (y - 9)/escala, escala, escala, ALLEGRO_ALIGN_CENTRE, text);
        }
    } else {
        // Se não tiver cartas:
        DrawScaledText(renderer->font, al_map_rgb(255, 255, 255), posX, y, 1.5, 1.5, ALLEGRO_ALIGN_CENTRE, "?");
    }
    aux++;
  }
}

//! Função para renderizar os Inimigos (forte, fraco e boss)
//Nessa função irá ser renderizado os inimigos e tudo ligados a ele, ou seja, irá renderizar:
// - a imagem dos inimigos
// - as barras de vida deles
// - as intenções de jogadas deles
// - os escudo deles
void RenderInimigos(const Renderer* renderer, int begin_x, int mid_y, int width, Combate *c) {
  float escala = 1.0;
  int i = 0;
  //? Da rodada 1 a 10;
  if(c->rodada < 12){
    while(i < 2){
      if(c->inimigos[i].vida_atual > 0){
        //* Desenhando os inimigos Fortes, levando em conta que se eles forem selecionado, ele devem aparecer um pouco mais a frente
        if(c->inimigos[i].tipo == Forte){
          if((i == c->indiceInimigo) && (c->combateEstado == TurnoJogadorEscolhaInimigo)){
            //Escalas
            escala = 1.5;
            float largura = (ENEMY_RADIUS * 2)*escala;
            float altura = (ENEMY_RADIUS * 2)*escala;
            
            //Posicionamento na tela
            int posX = begin_x + (i*TAMEspacamento) - 70;
            int posY = mid_y - (i*TAMEspacamento);

            float x = posX - (largura/2.0);
            float yChao = posY + 20;
            float y = yChao - altura; 

            //Pondo a imagem na tela com as  proporções certas
            float largura_original = al_get_bitmap_width(renderer->img_inimigo_forte);
            float altura_original = al_get_bitmap_height(renderer->img_inimigo_forte);
            al_draw_scaled_bitmap(renderer->img_inimigo_forte, 0, 0, largura_original, altura_original, x, y, largura, altura, 0);  
            
            //Desenhando as outras informações do inimigo
            float x_end = width - 10 - (i*15);
            float health_bar_y = posY + 27 + (i*10);
            RenderHealthBar(posX - (x_end/2), posX + (x_end/2), health_bar_y, renderer->font, c->inimigos[i].vida_atual, c->inimigos[i].vida_maxima);
            RenderEscudo(renderer, posX + (x_end/2) + 5, health_bar_y - HEALTH_BAR_HEIGHT, c->inimigos[i].escudo);
            RenderIntencaoInimigo(renderer, posX + ENEMY_RADIUS+ 30, posY - 200, &c->inimigos[i]);
          } else{
            //Escalas
            escala = 1.5;
            float largura = (ENEMY_RADIUS * 2)*escala;
            float altura = (ENEMY_RADIUS * 2)*escala;

            //Posicionamento na tela
            int posX = begin_x + (i*TAMEspacamento);
            float posY = (float)mid_y - (i*TAMEspacamento);

            float x = posX - (largura/2.0);
            float yChao = posY + 20;
            float y = yChao - altura;

            //Pondo a imagem na tela com as  proporções certas
            float largura_original = al_get_bitmap_width(renderer->img_inimigo_forte);
            float altura_original = al_get_bitmap_height(renderer->img_inimigo_forte);
            al_draw_scaled_bitmap(renderer->img_inimigo_forte, 0, 0, largura_original, altura_original, x, y, largura, altura, 0);  
            
            //Desenhando as outras informações do inimigo
            float x_end = width - 10 - (i*15);
            float health_bar_y = posY + 27 + (i*10);
            RenderHealthBar(posX - (x_end/2), posX + (x_end/2), health_bar_y,renderer->font, c->inimigos[i].vida_atual, c->inimigos[i].vida_maxima);
            RenderEscudo(renderer, posX + (x_end/2) + 5, health_bar_y - HEALTH_BAR_HEIGHT, c->inimigos[i].escudo);
            RenderIntencaoInimigo(renderer, posX + ENEMY_RADIUS + 30, posY - 200, &c->inimigos[i]);
          }
        }
        //* Desenhando os inimigos Fracos, levando em conta que se eles forem selecionado, ele devem aparecer um pouco mais a frente
        else if(c->inimigos[i].tipo == Fraco){
          if((i == c->indiceInimigo) && (c->combateEstado == TurnoJogadorEscolhaInimigo)){
            //Escalas
            if(i == 0){
              escala = 1.5;
            } else{escala = 0.7;}
            float largura = (ENEMY_RADIUS * 2)*escala;
            float altura = (ENEMY_RADIUS * 2)*escala;

            //Posicionamento na tela
            int posX = begin_x + (i*TAMEspacamento) - 70;
            int posY = mid_y - (i*TAMEspacamento);
            
            float x = posX - (largura/2.0);
            float yChao = posY + 20;
            float y = yChao - altura; 

            //Pondo a imagem na tela com as  proporções certas
            float largura_original = al_get_bitmap_width(renderer->img_inimigo_fraco[i]);
            float altura_original = al_get_bitmap_height(renderer->img_inimigo_fraco[i]);
            al_draw_scaled_bitmap(renderer->img_inimigo_fraco[i], 0, 0, largura_original, altura_original, x, y, largura, altura, 0);  

            //Desenhando as outras informações do inimigo
            float x_end = width - 10 - (i*15);
            float health_bar_y = posY + 27 + (i*10);
            float aux = posY - 200 + i*100;
            RenderHealthBar(posX - (x_end/2), posX + (x_end/2), health_bar_y, renderer->font, c->inimigos[i].vida_atual, c->inimigos[i].vida_maxima);
            RenderEscudo(renderer, posX + (x_end/2) + 5, health_bar_y - HEALTH_BAR_HEIGHT, c->inimigos[i].escudo);
            RenderIntencaoInimigo(renderer, posX + ENEMY_RADIUS, aux, &c->inimigos[i]);
          } else{
            //Escalas
            if(i == 0){
              escala = 1.5;
            } else{escala = 0.7;}

            float largura = (ENEMY_RADIUS * 2)*escala;
            float altura = (ENEMY_RADIUS * 2)*escala;

            //Posicionamento na tela
            float posX = begin_x + (i*TAMEspacamento);
            float posY = mid_y - (i*TAMEspacamento);
            
            float x = posX - (largura/2.0);
            float yChao = posY + 20;
            float y = yChao - altura; 

            //Pondo a imagem na tela com as  proporções certas
            float largura_original = al_get_bitmap_width(renderer->img_inimigo_fraco[i]);
            float altura_original = al_get_bitmap_height(renderer->img_inimigo_fraco[i]);
            al_draw_scaled_bitmap(renderer->img_inimigo_fraco[i], 0, 0, largura_original, altura_original, x, y, largura, altura, 0);  
            
            //Desenhando as outras informações do inimigo
            float x_end = width - 10 - (i*15);
            float health_bar_y = posY + 27 + (i*10);
            float aux = posY - 200 + i*100;
            RenderHealthBar(posX - (x_end/2), posX + (x_end/2), health_bar_y, renderer->font, c->inimigos[i].vida_atual, c->inimigos[i].vida_maxima);
            RenderEscudo(renderer,  posX + (x_end/2) + 5, health_bar_y - HEALTH_BAR_HEIGHT, c->inimigos[i].escudo);
            RenderIntencaoInimigo(renderer, posX + ENEMY_RADIUS, aux, &c->inimigos[i]);
          }
        } 
      }  
      i++;
    }
  } 
  //? A última rodada
  else{
    if(c->inimigos[i].vida_atual > 0){
      //* Desenhando o Boss, levando em conta que se eles forem selecionado, ele devem aparecer um pouco mais a frente
      if((i == c->indiceInimigo) && (c->combateEstado == TurnoJogadorEscolhaInimigo)){
        //Escalas
        escala = 1.5;
        float largura = (ENEMY_RADIUS * 2)*escala;
        float altura = (ENEMY_RADIUS * 2)*escala;
        
        //Posicionamento na tela
        int posX = begin_x + (i*TAMEspacamento) - 70;
        int posY = mid_y - (i*TAMEspacamento);

        float x = posX - (largura/2.0);
        float yChao = posY + 20;
        float y = yChao - altura;
        
        //Pondo a imagem na tela com as  proporções certas
        float largura_original = al_get_bitmap_width(renderer->img_inimigo_final);
        float altura_original = al_get_bitmap_height(renderer->img_inimigo_final);
        al_draw_scaled_bitmap(renderer->img_inimigo_final, 0, 0, largura_original, altura_original, x, y, largura, altura, 0);  
        
        //Desenhando as outras informações do inimigo
        float x_end = width - 10 - (i*15);
        float health_bar_y = posY + 27 + (i*10);
        RenderHealthBar(posX - (x_end/2), posX + (x_end/2), health_bar_y, renderer->font, c->inimigos[i].vida_atual, c->inimigos[i].vida_maxima);
        RenderEscudo(renderer, posX + (x_end/2) + 5, health_bar_y - HEALTH_BAR_HEIGHT, c->inimigos[i].escudo);
        RenderIntencaoInimigo(renderer, posX + ENEMY_RADIUS, posY - 260, &c->inimigos[i]);
      } else{
        //Escalas
        escala = 1.5;
        float largura = (ENEMY_RADIUS * 2)*escala;
        float altura = (ENEMY_RADIUS * 2)*escala;

        //Posicionamento na tela
        int posX = begin_x + (i*TAMEspacamento);
        int posY = mid_y - (i*TAMEspacamento);

        float x = posX - (largura/2.0);
        float yChao = posY + 20;
        float y = yChao - altura;
        
        //Pondo a imagem na tela com as  proporções certas
        float largura_original = al_get_bitmap_width(renderer->img_inimigo_final);
        float altura_original = al_get_bitmap_height(renderer->img_inimigo_final);
        al_draw_scaled_bitmap(renderer->img_inimigo_final, 0, 0, largura_original, altura_original, x, y, largura, altura, 0);

        //Desenhando as outras informações do inimigo
        float x_end = width - 10 - (i*15);
        float health_bar_y = posY + 27 + (i*10);
        RenderHealthBar(posX - (x_end/2), posX + (x_end/2), health_bar_y, renderer->font, c->inimigos[i].vida_atual, c->inimigos[i].vida_maxima);
        RenderEscudo(renderer, posX + (x_end/2) + 5, health_bar_y - HEALTH_BAR_HEIGHT, c->inimigos[i].escudo);
        RenderIntencaoInimigo(renderer, posX + ENEMY_RADIUS, posY - 280, &c->inimigos[i]);
      }
    } 
  }
}

//! Função para renderizar todas as informaçoes do jogo na tela
//Com tantas funções para renderizar coisas diferentes, é necessário uma função que organize essas informações, levando 
//em conta que diferentes informações aparecem em momentos diferentes do jogo;
void Render(Renderer* renderer, Combate *c, Jogador *j) { // essa função repete 60 vezes por segundo
  //printf("1. Iniciando Render...\n");
  al_set_target_bitmap(renderer->display_buffer);

  if(c->jogoEstado == EstadoJogando){
    //* Colocando os elementos no rascunho

    //? Renderiza o fundo
    RenderBackground(renderer, 0, 0, c->rodada);
    
    //printf("2. Desenhando Pilhas...\n");
    //? Renderiza as Pilhas de Cartas
    RenderPilhaCompras(renderer, DRAW_DECK_X, DRAW_DECK_Y, c);
    RenderPilhaDescarte(renderer, DISCARD_DECK_X, DISCARD_DECK_Y, c);

    //? Renderiza o Jogador
    //printf("3. Desenhando Jogador...\n");
    if(c->rodada < 12){
      RenderJogador(renderer, PLAYER_BEGIN_X, PLAYER_BEGIN_Y, PLAYER_RADIUS, j);
    } else{
      RenderJogador(renderer, PLAYER_BEGIN_X + 70, PLAYER_BEGIN_Y + 170, PLAYER_RADIUS, j);
    }
      
    //? Rederiza os inimigos (a vida deles já é gerada na funçao)  
    //printf("5. Desenhando Inimigos...\n");
    if(c->rodada < 12){
      //RenderInimigos(renderer, ENEMY_BEGIN_X, ENEMY_BEGIN_Y + ENEMY_RADIUS, ENEMY_RADIUS, c);
      RenderInimigos(renderer, ENEMY_BEGIN_X, ENEMY_BEGIN_Y + ENEMY_RADIUS, ENEMY_RADIUS, c);
    } else{
      //RenderInimigos(renderer, ENEMY_BEGIN_X, ENEMY_BEGIN_Y + ENEMY_RADIUS - 25, ENEMY_RADIUS, c);
      RenderInimigos(renderer, ENEMY_BEGIN_X, ENEMY_BEGIN_Y + ENEMY_RADIUS - 45, ENEMY_RADIUS, c);
    }

    //? Renderiza a Mão do Jogador
    //printf("6. Desenhando Mão...\n");
    RenderMaoJogador(renderer, c);
  }
  if(c->jogoEstado == EstadoTransicaoRodada){
    RenderTransicaoRodada(renderer, 0, 0, c->rodada);
  }
  if(c->jogoEstado == EstadoGameOver){
    RenderGameOver(renderer, 0, 0);
  }
  if(c->jogoEstado == EstadoVitoria){
    RenderVitoria(renderer, 0, 0);
  }
  if(c->jogoEstado == EstadoInicio){
    RenderInicio(renderer, 0, 0);
  }

  //printf("7. Finalizando...\n");
  al_set_target_backbuffer(renderer->display);

  al_draw_scaled_bitmap(renderer->display_buffer, 0, 0, DISPLAY_BUFFER_WIDTH, DISPLAY_BUFFER_HEIGHT, 0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, 0);

  al_flip_display(); //coloca o rascunho pronto na tela
  //printf("8. Sucesso!\n");
}

//! Função para limpar o Renderer
//Quando o jogo acaba, é necessário esvaziar o struct renderer que foi preenchido no começo desse arquivo com a função
//'FillRenderer', ou seja, essa função faz exatamente o oposto da função 'FillRenderer'
void ClearRenderer(Renderer* renderer) {
  //? Limpando as imagens    
  for(int i = 0; i < 5; i++){
    if(renderer->img_background[i]) al_destroy_bitmap(renderer->img_background[i]);
  }
  for(int i = 0; i < 6; i++){
    if(renderer->img_cartaAtaque[i]) al_destroy_bitmap(renderer->img_cartaAtaque[i]);
  }
  for(int i = 0; i < 6; i++){
    if(renderer->img_cartaDefesa[i]) al_destroy_bitmap(renderer->img_cartaDefesa[i]);
  }
  for(int i = 0; i < 2; i++){
    if(renderer->img_inimigo_fraco[i]) al_destroy_bitmap(renderer->img_inimigo_fraco[i]);
  }
  for(int i = 0; i < 4; i++){
    if(renderer->img_cartaEspecial[i]) al_destroy_bitmap(renderer->img_cartaEspecial[i]);
  }

  if(renderer->img_inimigo_forte){
    al_destroy_bitmap(renderer->img_inimigo_forte);
  }
  
  if(renderer->img_inimigo_final){
    al_destroy_bitmap(renderer->img_inimigo_final);
  }

  if(renderer->img_jogador){
    al_destroy_bitmap(renderer->img_jogador);
  }

  //? Limpando os audios
  if(renderer->musica_geral){
    al_set_audio_stream_playing(renderer->musica_geral, false); // Para de tocar a música
    al_detach_audio_stream(renderer->musica_geral);             // Desconecta a música do mixer
    al_destroy_audio_stream(renderer->musica_geral);            // Destroi a musica do renderer
  }
    
  if(renderer->musica_transicaoFinal){
    al_set_audio_stream_playing(renderer->musica_transicaoFinal, false);
    al_detach_audio_stream(renderer->musica_transicaoFinal);
    al_destroy_audio_stream(renderer->musica_transicaoFinal);
  }
    
  if(renderer->musica_boss){
    al_set_audio_stream_playing(renderer->musica_boss, false);
    al_detach_audio_stream(renderer->musica_boss);
    al_destroy_audio_stream(renderer->musica_boss);
  }
  
  renderer->musica_tocando_agora = NULL;

  al_destroy_display(renderer->display);
  al_destroy_bitmap(renderer->display_buffer);
  al_destroy_font(renderer->font);
}
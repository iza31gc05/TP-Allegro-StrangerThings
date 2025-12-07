#ifndef _RENDERER_H_
#define _RENDERER_H_

#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include "structs.h"

typedef struct {
  ALLEGRO_DISPLAY* display;
  ALLEGRO_BITMAP* display_buffer;
  ALLEGRO_FONT* font;

  //? Nessa parte está sendo criado os ponteiros para se renderizar as imagens
  ALLEGRO_BITMAP* img_cartaAtaque[6];
  ALLEGRO_BITMAP* img_cartaDefesa[6];
  ALLEGRO_BITMAP* img_cartaEspecial[4];
  ALLEGRO_BITMAP* img_inimigo_fraco[2];
  ALLEGRO_BITMAP* img_inimigo_forte;
  ALLEGRO_BITMAP* img_inimigo_final;
  ALLEGRO_BITMAP* img_background[5];
  ALLEGRO_BITMAP* img_jogador;
  
  //? Nessa parte está sendo criado os ponteiros para se renderizar as músicas
  ALLEGRO_AUDIO_STREAM *musica_geral;     // Inicio, Fases 1-10, Vitoria
  ALLEGRO_AUDIO_STREAM *musica_transicaoFinal; // Transição para o Boss
  ALLEGRO_AUDIO_STREAM *musica_boss;     // Boss e Game Over
  ALLEGRO_AUDIO_STREAM *musica_tocando_agora; //Controlar qual música está sendo utilizada
} Renderer;

void FillRenderer(Renderer* renderer);

void Render(Renderer* renderer, Combate *c, Jogador *j);

void ClearRenderer(Renderer* renderer);

#endif
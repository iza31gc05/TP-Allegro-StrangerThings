#ifndef _CONSTANTS_H_
#define _CONSTANTS_H_

#define GAME_KEY_SEEN 1
#define GAME_KEY_DOWN 2

#define DISPLAY_BUFFER_WIDTH 2020.0
#define DISPLAY_BUFFER_HEIGHT 1180.0

#define DISPLAY_SCALE 1.0
#define DISPLAY_WIDTH DISPLAY_SCALE* DISPLAY_BUFFER_WIDTH
#define DISPLAY_HEIGHT DISPLAY_SCALE* DISPLAY_BUFFER_HEIGHT

#define BACK_WIDTH 2020.0
#define BACK_HEIGHT 1180.0

#define DRAW_DECK_X 15
#define DRAW_DECK_Y 910

#define DISCARD_DECK_X 1915 
#define DISCARD_DECK_Y 910

#define DECK_WIDTH 80
#define DECK_HEIGHT 80

#define PLAYER_BEGIN_X 300
#define PLAYER_BEGIN_Y 300
#define PLAYER_RADIUS 100
#define PLAYER_WIDTH 270
#define PLAYER_HEIGHT 310

#define ENEMY_BEGIN_X 1450
#define ENEMY_BEGIN_Y 600
#define ENEMY_RADIUS 100
#define ENEMY_WIDTH 270
#define ENEMY_HEIGHT 310

#define HEALTH_BAR_HEIGHT 25
#define HEALTH_BAR_BACKGROUND_EXTRA 1

#define ENERGY_HEIGHT 100
#define ENERGY_WIDTH 100
#define ENERGY_BEGIN_X 150
#define ENERGY_BEGIN_Y 275

#define HEALTH_BAR_RX 0
#define HEALTH_BAR_RY 0

#define HAND_BEGIN_X 325
#define HAND_BEGIN_Y 780
#define TAMEspacamento 280

#define CARD_WIDTH 280
#define CARD_HEIGHT 420

// You might want to use this. ??
typedef enum {
  MOVE_LEFT = 0,
  MOVE_RIGHT = 1,
} CursorMovementDirection;

#define TAMbaralho 20
#define TAMPilhaCompras 23
#define TAMmao 5
#define TAMMaxAtaque 10
#define TAMMaxDefesa 8
#define TAMMaxEspecial 2
#define MAXRodadas 13
#define MAXInimigos 2

#endif
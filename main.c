#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "constants.h"
#include "renderer.h"
#include "utils.h"

#define FPS 60.0

// https://github.com/iza31gc05/TP-Allegro-StrangerThings.git
// link do repositório com o trabalho completo

int main(){
  srand(time(NULL));
  al_set_new_display_option(ALLEGRO_VSYNC, 1, ALLEGRO_SUGGEST); //aumenta o tamanho do display do allegro, para rodar as músicas melhor
  must_init(al_init(), "allegro");
  must_init(al_init_image_addon(), "allegro");
  must_init(al_init_primitives_addon(), "primitives");
  must_init(al_install_keyboard(), "keyboard");
  must_init(al_install_audio(), "audio"); //parte colocada para fazer o audio funcionar
  must_init(al_init_acodec_addon(), "audio codecs");
  al_reserve_samples(20); //reserva de canais para tocar sons

  //Etapa de verificação: verifica se foi reservado os samples de m´´usica
  if (!al_reserve_samples(20)){
    fprintf(stderr, "Falha ao reservar samples.\n");
    return -1;
  }

  //Muda as configurações do mixer que o sample reservou
  ALLEGRO_MIXER *mixer = al_get_default_mixer();
  if (mixer) {
    // Força a frequência para 44100Hz (CD)
    al_set_mixer_frequency(mixer, 44100);
    // Melhora a qualidade da mistura dos sons;
    al_set_mixer_quality(mixer, ALLEGRO_MIXER_QUALITY_LINEAR);
  }

  ALLEGRO_TIMER* timer = al_create_timer(1.0 / FPS); //quantos quadros por segundo roda o jogo;
  must_init(timer, "timer");                        

  ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
  must_init(queue, "queue");

  al_register_event_source(queue, al_get_keyboard_event_source());
  al_register_event_source(queue, al_get_timer_event_source(timer));
  unsigned char keyboard_keys[ALLEGRO_KEY_MAX];
  ClearKeyboardKeys(keyboard_keys);
  ALLEGRO_EVENT event;

  Renderer renderer; //chama o renderer para o main
  FillRenderer(&renderer);
  al_register_event_source(queue, al_get_display_event_source(renderer.display));

  Jogador p; //criando o meu jogador
  iniciarJogador(&p); //iniciando o jogador, essa função preenche o struct do jogador

  al_start_timer(timer); //inicia o tempo

  MudarMusica(&renderer, renderer.musica_geral);

  for(int rodada = 1; rodada < MAXRodadas; rodada++){ //loop para grantir que tera 11 rodadas (10 padrão + 1 Boss)
    Combate c; //criando o combate
    iniciarCombate(&c, &p, rodada); //inciando o combate, preenchendo seu struct com tudo que é necessário
    
    int turno = 1; //var para manter o turno rodando até de fato ele se encerrar (matei todos os inimigos ou o jogador morreu)
    //uma rodada só acaba quando todos os inimigos morrerem ou o jogador morrer que ai dá fim de jogo
    while (turno > 0) {
      //printf("Entrei no loop");
      al_wait_for_event(queue, &event);
      int done = 0, print_combat = 0, redraw = 0;

      switch (event.type) {
        case ALLEGRO_EVENT_TIMER:
          redraw = 1;
          if (keyboard_keys[ALLEGRO_KEY_Q]) { //tecla que ao clicar sai do jogo;
            done = 1;
            break;
          }

          for (int i = 0; i < ALLEGRO_KEY_MAX; i++) {
            keyboard_keys[i] &= ~GAME_KEY_SEEN;
          }
          break; 

        case ALLEGRO_EVENT_KEY_DOWN:
          if (event.keyboard.repeat){
            break;
          }
          keyboard_keys[event.keyboard.keycode] = GAME_KEY_SEEN | GAME_KEY_DOWN;
          break;
        case ALLEGRO_EVENT_KEY_UP:
          keyboard_keys[event.keyboard.keycode] &= ~GAME_KEY_DOWN;
          break;
        case ALLEGRO_EVENT_DISPLAY_CLOSE:
          done = true;
          break;
      }
      if (done) {
        break;
      }
      
      switch(c.jogoEstado){
        //? Nesse estado, está a tela de início do jogo; o jogo só vai começar se o enter for acionado
        case EstadoInicio:
          //Se o jogador pressionar essa tecla, significa que ele quer iniciar o jogo
          if(keyboard_keys[ALLEGRO_KEY_ENTER] && GAME_KEY_SEEN){
            c.jogoEstado = EstadoTransicaoRodada;
            keyboard_keys[ALLEGRO_KEY_ENTER] = 0;
          }
          break;
        
        //? Nesse estado contém toda a lógica de como o jogo funciona
        case EstadoJogando:
          //! Lógica de combate
          //nessa parte do código que está estruturado como vai funcionar todo o combate do meu jogo;
          //Essa parte está organizada por meio de um switch que utiliza uma informação que está armazenada na sctuct combate
          //Quando o combate se inicia, ele já coloca o estado do Combate como o TurnoJogadorEscolheCarta;
          switch(c.combateEstado){
            //* Nesse turno o jogador deve analisar sua mão (inicializada na função de iniciarCombate) e escolher qual carta usar
            case TurnoJogadorEscolhaCarta:
              //printf("Turno do Jogador - Escolher carta");
              //onde o jogador irá se movimentar pela sua mão;
              if(keyboard_keys[ALLEGRO_KEY_LEFT]){ //se pressionar essa tecla, o cursor irá para a carta à esquerda
                if(c.indiceMao > 0){ //esse indice é um var do struct combate que foi criado para o jogador se mover pelo vetor mao; ele é sempre inicializado com zero
                  c.indiceMao--; //movendo o cursor para esquerda
                  if((c.Mao[c.indiceMao].tipo == cartaNula) && (c.indiceMao > 0)){ //como as cartas nulas continuam na mao, elas só não aparecem mais para o jogador, se ele passar por uma carta nula, ela pula para a próxima do lado dela
                    c.indiceMao--;
                  }
                }
                keyboard_keys[ALLEGRO_KEY_LEFT] = 0; //limpa a tecla
              }

              if(keyboard_keys[ALLEGRO_KEY_RIGHT]){ //se pressionar essa tecla, o cursor irá para a carta à direita
                if(c.indiceMao < TAMmao - 1){ //mesma lógica da tecla de cima
                  c.indiceMao++; //movendo o cursor para direita
                  if((c.Mao[c.indiceMao].tipo == cartaNula) && (c.indiceMao < TAMmao - 1)){
                    c.indiceMao++;
                  }
                }
                keyboard_keys[ALLEGRO_KEY_RIGHT] = 0; //limpa a tecla
              }

              //se o jogador pressionar essa tecla, significa que ele escolheu qual carta ele irá usar para se defender ou atacar um inimigo ou usar uma carta especial
              if(keyboard_keys[ALLEGRO_KEY_ENTER] & GAME_KEY_SEEN){
                //* etapa de verificação: se o jogador não tiver energia suficiente para usar a carta, ele não consiguirá usá-la;
                if(p.energia >= c.Mao[c.indiceMao].custo){
                  //passada a etapa de verificação, será aplicado então os efeitos das cartas:
                  //se o jogador escolheu uma carta de defesa, então ele primeiro é tirado da energia do jogador o custo da carta e 
                  // depois é chamada a função de defesaJogador, que vai atualizar o escudo do jogador (precisava mesmo ser uma função?)
                  // e depois o turno volta para o jogador escolher outra carta
                  if(c.Mao[c.indiceMao].tipo == cartaDefesa){
                    p.energia -= c.Mao[c.indiceMao].custo;
                    defesaJogador(&p, &c);
                    c.combateEstado = TurnoJogadorEscolhaCarta;
                  } 
                  //se o jogador escolheu uma carta de ataque, então ele antes de qualquer coisa deve escolher qual inimigo ele irá atacar:
                  else if(c.Mao[c.indiceMao].tipo == cartaAtaque){
                    c.combateEstado = TurnoJogadorEscolhaInimigo;
                  } 
                  //se o jogador escolheu uma carta especial, então é aplicado o efeito dela que é:
                  // - se limpa a mão inteira do jogador e depois cria uma nova
                  //tudo isso é feito por meio de duas funções
                  //mas antes de qualquer coisa, se tira da energia do jogador o custo da carta
                  // e depois o turno volta para o jogador escolher outra carta
                  else if(c.Mao[c.indiceMao].tipo == cartaEspecial){
                    p.energia -= c.Mao[c.indiceMao].custo;
                    LimparMao(&c);
                    CriarMao(&c);
                    c.combateEstado = TurnoJogadorEscolhaCarta;
                  }
                  //Na rodada final, o jogador ganha 3 cartas novas para jogar:
                  // - carta de Vida
                  // - carta de Energia
                  // - carta de Vampiro
                  //se o jogador escolheu uma carta de Vida, então após ser retido o custo da carta, o jogador ganha
                  //mais 10 pontos de vida;
                  else if(c.Mao[c.indiceMao].tipo == cartaVida){
                    p.energia -= c.Mao[c.indiceMao].custo;
                    p.vida_atual += c.Mao[c.indiceMao].efeito;
                    c.PilhaDescarte[c.indiceCartaDescartada] = c.Mao[c.indiceMao];
                    c.indiceCartaDescartada++;
                    c.Mao[c.indiceMao].tipo = cartaNula;
                    c.combateEstado = TurnoJogadorEscolhaCarta;
                  }
                  //se o jogador escolheu uma carta de Energia, então após ser retirado o custo de energia, o jogador 
                  //ganha mais 10 pontos de energia para usar na rodada;
                  else if(c.Mao[c.indiceMao].tipo == cartaEnergia){
                    p.energia -= c.Mao[c.indiceMao].custo;
                    p.energia += c.Mao[c.indiceMao].efeito;
                    c.PilhaDescarte[c.indiceCartaDescartada] = c.Mao[c.indiceMao];
                    c.indiceCartaDescartada++;
                    c.Mao[c.indiceMao].tipo = cartaNula;
                    c.combateEstado = TurnoJogadorEscolhaCarta;
                  }
                  //se o jogador escolheu uma carta de Vampiro, ela funciona no mesmo esquema da carta de Ataque:
                  // o jogador vai escolher um inimigo para usar ela e atacar, a diferença é que o dano sofrido pelo inimigo
                  // é convertido também em pontos de escudo para o jogador; essa carta é como se fosse a união das cartas de
                  //defesa e ataque;
                  else if(c.Mao[c.indiceMao].tipo == cartaVampiro){
                    c.combateEstado = TurnoJogadorEscolhaInimigo;
                  }
                  //passos para garantir que nenhum erro aconteça: se o jogador pressionar uma carta Nula ou der algum erro, volta para o turno do jogador
                  else if (c.Mao[c.indiceMao].tipo == cartaNula){
                    c.combateEstado = TurnoJogadorEscolhaCarta;
                  } else{c.combateEstado = TurnoJogadorEscolhaCarta;}
                }
                keyboard_keys[ALLEGRO_KEY_ENTER] = 0;
              }

              //* Como pedido no enunciado, quando se pressiona a tecla Espace, tira toda a vida dos inimigos
              if(keyboard_keys[ALLEGRO_KEY_SPACE] & GAME_KEY_SEEN){
                for(int i = 0; i < MAXInimigos; i++){
                  c.inimigos[i].vida_atual = 0;
                }
                keyboard_keys[ALLEGRO_KEY_SPACE] = 0;
              }
              //* e se a tecla X for pressionada, a vida do jogador é reduzida para 1
              if(keyboard_keys[ALLEGRO_KEY_X] & GAME_KEY_SEEN){
                p.vida_atual = 1;
                keyboard_keys[ALLEGRO_KEY_X] = 0;
              }

              //Quando essa tecla for pressionada é porque o jogador decidiu que acabou seu turno, então é a vez do inimigo
              if(keyboard_keys[ALLEGRO_KEY_ESCAPE] & GAME_KEY_SEEN){
                LimparMao(&c);//como o turno acabou, a mão do jogador é limpa
                c.combateEstado = TurnoInimigo; //Encerra o turno do Jogador;
                keyboard_keys[ALLEGRO_KEY_ESCAPE] = 0;
              }
              break;
            
            //* Nesse turno, significa que o jogador escolheu uma carta de ataque para usar, então ele deve escolher em qual inimigo aplicar os efeitos da carta
            case TurnoJogadorEscolhaInimigo:
              //printf("Turno do Jogador - Escolher Inimigo");
              //mesma lógica de como o cursor na mão do jogador funciona só que dessa vez para transitar pelo vetor dos inimigos
              if(keyboard_keys[ALLEGRO_KEY_LEFT]){ 
                if(c.indiceInimigo > 0){
                  c.indiceInimigo--; //movendo o cursor para esquerda
                }
                keyboard_keys[ALLEGRO_KEY_LEFT] = 0; //limpa a tecla
              }

              if(keyboard_keys[ALLEGRO_KEY_RIGHT]){
                if(c.indiceInimigo < MAXInimigos - 1){
                  c.indiceInimigo++; //movendo o cursor para direita
                }
                keyboard_keys[ALLEGRO_KEY_RIGHT] = 0; //limpa a tecla
              }
              
              //Se o jogador pressionar essa tecla nesse turno, então ele pode voltar para sua mão e escolher outra carta
              if(keyboard_keys[ALLEGRO_KEY_ESCAPE] & GAME_KEY_SEEN){
                c.combateEstado = TurnoJogadorEscolhaCarta; //o jogador volta para escolher uma outra carta
                keyboard_keys[ALLEGRO_KEY_ESCAPE] = 0;
              }

              //Se o jogador pressinou essa tecla, sinifica que ele escolheu qual inimigo ele irá atacar, então o efeito da carta de Ataque
              //primeiro se tira da energia do jogador o custo da carta, e depois se usa a função de atacar o inimigo
              //depois se verfifica se o jogador ainda tem alguma carta na mão para jogar depois, se ele não tiver mais, vai para a jogada dos inimigos
              //depois disso se verifica se o jogador ou os dois inimigos morreram, pois se sim o combate deve acabar
              //então só depois dessas verificações que volta para a joagador jogar outra carta
              if(keyboard_keys[ALLEGRO_KEY_ENTER] && GAME_KEY_SEEN){
                p.energia -= c.Mao[c.indiceMao].custo;
                if(c.Mao[c.indiceMao].tipo == cartaAtaque){
                  ataqueJogador(&c, &c.inimigos[c.indiceInimigo]);
                }
                else if(c.Mao[c.indiceMao].tipo == cartaVampiro){
                  ataqueVampiro(&c, &c.inimigos[c.indiceInimigo], &p);
                }
                
                if(VerificarCartaMao(&c) == 1){ //não tem mais carta para jogar no turno do jogador, então já pode ir para o turno do inimigo
                  c.combateEstado = TurnoInimigo;
                } else if(VerificarMortes(&c, &p) == 0){//se ou o jogador ou os dois inimigos morrerem, já pode declarar fim de combate
                  c.combateEstado = FimdeCombate;
                } else{
                  c.combateEstado = TurnoJogadorEscolhaCarta;
                }
                keyboard_keys[ALLEGRO_KEY_ENTER] = 0;
              }

              break;

            //* Nesse turno significa que o jogador já fez suas jogadas e é a vez dos inimigos fazerem suas jogadas
            case TurnoInimigo:
              //printf("Turno do Inimigo");
              //Para isso foi implementada uma função que faz a jogada dos inimigos e se for a 11 rodada, a jogada do boss;
              int i = 0;
              if(rodada < 12){
                for (i = 0; i < MAXInimigos; i++){
                  if(c.inimigos[i].vida_atual > 0){  
                    jogadaInimigo(&c, &p, &c.inimigos[i]);
                  }
                }
              }
              
              if(rodada == 12){
                jogadaBoss(&c, &p, &c.inimigos[i]);
              }
              
              //Depois se verifica as mortes e se voltar um, significa que o combate ainda pode continuar, logo volta para a vez do jogador escolher carta
              //então se inicializa uma função que inializa o turno e depois começa o turno do jogador  
              if(VerificarMortes(&c, &p) == 1){
                IniciarTurno(&c, &p);
                c.combateEstado = TurnoJogadorEscolhaCarta;
              } else{c.combateEstado = FimdeCombate;} //caso retorne 0, então o combate se encerrou
              break;

            //* Nesse turno, significa que ou o jogador morreu ou os inimigos morreram, indicando que o combate enecerrou, e por isso o loop dos turnos deve ser encerrado
            case FimdeCombate: 
              //Etapa de verificação: se o jogador morrer, então o jogo deve ser encerrado
              if(p.vida_atual <= 0){
                c.jogoEstado = EstadoGameOver;
                MudarMusica(&renderer, renderer.musica_boss);
              } else if((rodada == 12) && p.vida_atual > 0){ //se o jogador não morreu, o boss sim, e já é a última rodada, isso significa então que ele ganhou
                c.jogoEstado = EstadoVitoria;
                MudarMusica(&renderer, renderer.musica_geral);
              }else{ //se não ocorrer nenhuma das coisas listadas a cima, então o jogador ainda tem mais rodadas para disputar
                c.jogoEstado = EstadoTransicaoRodada;
                if(rodada == 11){
                  
                  MudarMusica(&renderer, renderer.musica_transicaoFinal);
                  al_set_audio_stream_playmode(renderer.musica_transicaoFinal, ALLEGRO_PLAYMODE_ONCE); //para a música só tocar uma vez
                }
              }
              //turno = 0;
              break;
          }
          break;

        //? Nesse estado contém a tela de transição entre as rodadas, incluse a da rodada final que é diferente das outras
        case EstadoTransicaoRodada:
          if (rodada == 11) {
            // Verifica se a música de transição AINDA está tocando
            bool musicaAcabou = !al_get_audio_stream_playing(renderer.musica_transicaoFinal);
            if (musicaAcabou) {
              //* Transição automática para o Boss
              // Troca para a música de batalha
              MudarMusica(&renderer, renderer.musica_boss);
              // Avançando para a próxima rodada
              c.jogoEstado = EstadoJogando;
              turno = 0;
              
            }
            if(keyboard_keys[ALLEGRO_KEY_SPACE] & GAME_KEY_SEEN){
                keyboard_keys[ALLEGRO_KEY_SPACE] = 0; //caso o jogador aperte espaço sem querer, tem uma segurança
              }
          }
          else if(rodada < 11){ 
            if(keyboard_keys[ALLEGRO_KEY_SPACE] & GAME_KEY_SEEN){
              turno = 0;
              c.jogoEstado = EstadoJogando;
              keyboard_keys[ALLEGRO_KEY_SPACE] = 0;
            }
          }
          break;

        //? Nesse estado contém a tela de fim de jogo
        case EstadoGameOver:
          break;

        //? Nesse estado contém a tela de vitória
        case EstadoVitoria:
          break;
      }

      //! Renderer
      //É nessa parte do código em que se roda graficamente todas as informações do jogo
      if (redraw && al_is_event_queue_empty(queue)) {
        //printf("Tentando desenhar .....\n");
        Render(&renderer, &c, &p);
        redraw = 0;
      }
    }
  }

  //Parte que limpa todas coisas do allegro que foram ininializadas no inicio da main
  al_destroy_timer(timer);
  al_destroy_event_queue(queue);
  ClearRenderer(&renderer);
  al_uninstall_system(); //limpa restos de memória das funções do allegro
  return 0;
}
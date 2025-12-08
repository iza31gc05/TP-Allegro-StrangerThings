#include "utils.h"
#include "structs.h"
#include "constants.h"

#include <allegro5/allegro5.h>
#include <stdio.h>
#include <string.h>

//! Função de calcular rand()
//essa função serve para calcular um número aleatório entre min e max 
//foi necessária para criar os baralhos
int randInt(int min, int max){
  return min + rand()%(max - min + 1);
}

void must_init(_Bool test, const char* description) {
  if (test) return;

  fprintf(stderr, "couldn't initialize %s\n", description);
  exit(1);
}

int NumToDigits(int n) {
  if (n < 0) return 1 + NumToDigits(-n);
  if (n < 10) return 1;
  if (n < 100) return 2;
  if (n < 1000) return 3;
  if (n < 10000) return 4;
  if (n < 100000) return 5;
  if (n < 1000000) return 6;
  if (n < 10000000) return 7;
  if (n < 100000000) return 8;
  if (n < 1000000000) return 9;
  /*      2147483647 is 2^31-1 - add more ifs as needed
     and adjust this final return as well. */
  return 10;
}

void ClearKeyboardKeys(unsigned char* keyboard_keys) {
  memset(keyboard_keys, 0, ALLEGRO_KEY_MAX * sizeof(unsigned char));
}

//! Função de embaralhar Cartas
//Função que embaralha as cartas de um vetor; utilizada em várias funções
void ShuffleArrayCarta(Carta* array, int size) { // passo como parâmetro o endereço de um array e um int
  if (size > 1) { //verificação que só vai ser embaralhado array com no mínimo 2 de tamanho
    int i; 
    for (i = 0; i < size - 1; i++) { 
      int j = i + (rand() % (size - i));
      if (j == i) {
        continue;
      }
      Carta int_j = array[j]; 

      array[j] = array[i]; 

      array[i] = int_j;
    }
  }
}

//! Função de criar baralho
//função que cria o baralho que o jogador irá usar no jogo, seguindo todas as restrições do enunciado, e no fim as cartas são embaralhadas
void CriarBaralho(Jogador *jogador){
  //Limpando o baralho de qualquer lixo de memória
  memset(jogador->Baralho, 0, sizeof(Carta) * TAMbaralho);

  //* Cartas de ataque
  int i = 0;
  //pelo menos 1 de custo 0
  jogador->Baralho[i].tipo = cartaAtaque;
  jogador->Baralho[i].custo = 0;
  jogador->Baralho[i].efeito = randInt(1, 5);
  i++;
    
  //pelo menos 3 de custo 1 
  while(i < 4){
    jogador->Baralho[i].tipo = cartaAtaque;
    jogador->Baralho[i].custo = 1;
    jogador->Baralho[i].efeito = randInt(5, 10);
    i++;
  }
    
  //pelo menos 1 de custo 2
  jogador->Baralho[i].tipo = cartaAtaque;
  jogador->Baralho[i].custo = 2;
  jogador->Baralho[i].efeito = randInt(10, 15);;
  i++;

    //pelo menos 1 de custo 3
    jogador->Baralho[i].tipo = cartaAtaque;
    jogador->Baralho[i].custo = 3;
    jogador->Baralho[i].efeito = randInt(15, 30);;
    i++;

    //Resto das 10 cartas de Ataque
    while(i < TAMMaxAtaque){
        jogador->Baralho[i].tipo = cartaAtaque;
        jogador->Baralho[i].custo = randInt(0, 3);

        if(jogador->Baralho[i].custo == 0){
        jogador->Baralho[i].efeito = randInt(1, 5);
        } 
        
        if(jogador->Baralho[i].custo == 1){
            jogador->Baralho[i].efeito = randInt(5, 10);
        }
        
        if(jogador->Baralho[i].custo == 2){
            jogador->Baralho[i].efeito = randInt(10, 15);
        }

        if(jogador->Baralho[i].custo == 3){
            jogador->Baralho[i].efeito = randInt(15, 30);
        }
        i++;
    }


    //* Cartas de Defesa
    //pelo menos 1 de custo 0
    jogador->Baralho[i].tipo = cartaDefesa;
    jogador->Baralho[i].custo = 0;
    jogador->Baralho[i].efeito = randInt(1, 5);
    i++;
    
    //pelo menos 3 de custo 1
    while(i < 14){
      jogador->Baralho[i].tipo = cartaDefesa;
      jogador->Baralho[i].custo = 1;
      jogador->Baralho[i].efeito = randInt(5, 10);
      i++;
    }
    
    //pelo menos 1 de custo 2
    jogador->Baralho[i].tipo = cartaDefesa;
    jogador->Baralho[i].custo = 2;
    jogador->Baralho[i].efeito = randInt(10, 15);
    i++;

    //exatamente 1 de custo 3
    jogador->Baralho[i].tipo = cartaDefesa;
    jogador->Baralho[i].custo = 3;
    jogador->Baralho[i].efeito = randInt(15, 30);
    i++;

    //Resto das 8 cartas de Defesa
    while(i < TAMMaxDefesa + TAMMaxAtaque){
        jogador->Baralho[i].tipo = cartaDefesa;
        jogador->Baralho[i].custo = randInt(0, 3);

        if(jogador->Baralho[i].custo == 0){
          jogador->Baralho[i].efeito = randInt(1, 5);
        } 
        
        if(jogador->Baralho[i].custo == 1){
            jogador->Baralho[i].efeito = randInt(5, 10);
        }
        else{
          jogador->Baralho[i].custo = 2;
          jogador->Baralho[i].efeito = randInt(10, 15);
        }
        i++;
    }
    
    while(i < TAMbaralho){
        jogador->Baralho[i].tipo = cartaEspecial;
        jogador->Baralho[i].custo = 0;
        jogador->Baralho[i].efeito = 0;
        i++;
    }

    ShuffleArrayCarta(jogador->Baralho, TAMbaralho);
}

//! Função de criar baralho Inimigo
//essa função cria o baralho dos inimigos (Forte, fraco, ou boss) seguindo a mesma estrutura da função anterior só que agora com as restrições de cartas do inimigo
void CriarBaralhoInimigo(Inimigo *e){
    // LIMPEZA DE SEGURANÇA
    memset(e->Baralho, 0, sizeof(Carta) * TAMbaralho);
  
    int i = 0;
    if(e->tipo == Fraco){
      //* Cartas de ataque
      //pelo menos 1 de custo 0
      e->Baralho[i].tipo = cartaAtaque;
      e->Baralho[i].custo = 0;
      e->Baralho[i].efeito = 1 + rand()%5;
      i++;
      
      //pelo menos 3 de custo 1
      while(i < 4){
        e->Baralho[i].tipo = cartaAtaque;
        e->Baralho[i].custo = 1;
        e->Baralho[i].efeito = 5 + rand()%6;
        i++;
      }

      //Resto das 10 cartas de Ataque
      while(i < TAMMaxAtaque){
          e->Baralho[i].tipo = cartaAtaque;
          e->Baralho[i].custo = rand()%2;

          if(e->Baralho[i].custo == 0){
            e->Baralho[i].efeito = 1 + rand()%5;
          } 
          
          if(e->Baralho[i].custo == 1){
            e->Baralho[i].efeito = 5 + rand()%6;
          }
          i++;
      }

      //* Cartas de Defesa
      //pelo menos 1 de custo 0
      e->Baralho[i].tipo = cartaDefesa;
      e->Baralho[i].custo = 0;
      e->Baralho[i].efeito = 1 + rand()%5;
      i++;
      
      //pelo menos 3 de custo 1
      while(i < 14){
          e->Baralho[i].tipo = cartaDefesa;
          e->Baralho[i].custo = 1;
          e->Baralho[i].efeito = 5 + rand()%6;
          i++;
      }
      //Resto das 8 cartas de Defesa
      while(i < TAMbaralho){
          e->Baralho[i].tipo = cartaDefesa;
          e->Baralho[i].custo = rand()%2;

          if(e->Baralho[i].custo == 0){
          e->Baralho[i].efeito = 1 + rand()%5;
          } 
          
          if(e->Baralho[i].custo == 1){
              e->Baralho[i].efeito = 5 + rand()%6;
          }
          i++;
      }

      ShuffleArrayCarta(e->Baralho, TAMbaralho);
      ShuffleArrayCarta(e->Baralho, TAMbaralho);

    } else if (e->tipo == Forte){
      //* Cartas de ataque
      //Exatmente de custo 1
      e->Baralho[i].tipo = cartaAtaque;
      e->Baralho[i].custo = 1;
      e->Baralho[i].efeito = randInt(5, 10);
      i++;
      
      //pelo menos 1 de custo 2
      e->Baralho[i].tipo = cartaAtaque;
      e->Baralho[i].custo = 2;
      e->Baralho[i].efeito = randInt(10, 15);
      i++;

      //pelo menos 1 de custo 3
      e->Baralho[i].tipo = cartaAtaque;
      e->Baralho[i].custo = 3;
      e->Baralho[i].efeito = randInt(15, 30);
      i++;

      //Resto das 10 cartas de Ataque
      while(i < TAMMaxAtaque){
          e->Baralho[i].tipo = cartaAtaque;
          e->Baralho[i].custo = randInt(2, 3);
          
          if(e->Baralho[i].custo == 2){
              e->Baralho[i].efeito = randInt(10, 15);
          }
          if(e->Baralho[i].custo == 3){
              e->Baralho[i].efeito = randInt(15, 30);
          }
        i++;
      }

      //* Cartas de Defesa
      //Exatamente 1 de custo 1
      while(i < 14){
          e->Baralho[i].tipo = cartaDefesa;
          e->Baralho[i].custo = 1;
          e->Baralho[i].efeito = randInt(5, 10);
          i++;
      }
      
      //pelo menos 1 de custo 2
      e->Baralho[i].tipo = cartaDefesa;
      e->Baralho[i].custo = 2;
      e->Baralho[i].efeito = randInt(10, 15);
      i++;

      //exatamente 1 de custo 3
      e->Baralho[i].tipo = cartaDefesa;
      e->Baralho[i].custo = 3;
      e->Baralho[i].efeito = randInt(15, 30);
      i++;

      //Resto das 8 cartas de Defesa
      while(i < TAMbaralho){
          e->Baralho[i].tipo = cartaDefesa;
          e->Baralho[i].custo = 2;
          e->Baralho[i].efeito = randInt(10, 15);
          i++;
      }

      ShuffleArrayCarta(e->Baralho, TAMbaralho);
      ShuffleArrayCarta(e->Baralho, TAMbaralho);
    } else if(e->tipo == Boss){
      //* Cartas de ataque
      //pelo menos 1 de custo 2
      e->Baralho[i].tipo = cartaAtaque;
      e->Baralho[i].custo = 2;
      e->Baralho[i].efeito = randInt(10, 15);
      i++;

      //pelo menos 1 de custo 3
      e->Baralho[i].tipo = cartaAtaque;
      e->Baralho[i].custo = 3;
      e->Baralho[i].efeito = randInt(15, 30);
      i++;

      //Resto das 10 cartas de Ataque
      while(i < TAMMaxAtaque){
          e->Baralho[i].tipo = cartaAtaque;
          e->Baralho[i].custo = randInt(2, 3);
          
          if(e->Baralho[i].custo == 2){
              e->Baralho[i].efeito = randInt(10, 15);
          }
          if(e->Baralho[i].custo == 3){
              e->Baralho[i].efeito = randInt(15, 30);
          }
        i++;
      }

      //* Cartas de Defesa
      //Exatamente 1 de custo 1
      while(i < 14){
          e->Baralho[i].tipo = cartaDefesa;
          e->Baralho[i].custo = 1;
          e->Baralho[i].efeito = randInt(5, 10);
          i++;
      }
      
      //pelo menos 1 de custo 2
      e->Baralho[i].tipo = cartaDefesa;
      e->Baralho[i].custo = 2;
      e->Baralho[i].efeito = randInt(10, 15);
      i++;

      //exatamente 1 de custo 3
      e->Baralho[i].tipo = cartaDefesa;
      e->Baralho[i].custo = 3;
      e->Baralho[i].efeito = randInt(15, 30);
      i++;

      //Resto das 8 cartas de Defesa
      while(i < TAMbaralho){  
        e->Baralho[i].tipo = cartaDefesa;
        e->Baralho[i].custo = randInt(2, 3);
          
        if(e->Baralho[i].custo == 2){
          e->Baralho[i].efeito = randInt(10, 15);
        }
        if(e->Baralho[i].custo == 3){
          e->Baralho[i].efeito = randInt(15, 30);
        }
        i++;
      }

      ShuffleArrayCarta(e->Baralho, TAMbaralho);
      ShuffleArrayCarta(e->Baralho, TAMbaralho);
    }
}

//! Função de iniciar jogador
//Essa função inicia todas as informações necessárias de jogador para que o jogo começe: a sua vida, o seu escudo, e seu baralho
void iniciarJogador(Jogador *j){
  j->vida_maxima = 100;
  j->vida_atual = j->vida_maxima;
  j->escudo = 0;
  CriarBaralho(j);
}

//! Função de criar a Pilha de Compras
//Essa função cria a pilha de compras do jogo que é uma versão embaralhada do baralho do jogador
void CriarPilhaCompras(Combate *combate, Jogador *jogador){
  //Para isso eu criei um vetor que vai armazenar todas as cartas do baralho, embaralhar elas, e depois passar essas cartas pro vetor compras
  //fiz isso pois como a função de embaralhar é um ponteiro, eu não queria mecher definitivamente no baralho do jogador  
  if(combate->rodada < 12){
    Carta a[TAMbaralho];
    int i = 0;
    for(int i = 0; i < TAMbaralho; i++){
      a[i] = jogador->Baralho[i];
    }

    ShuffleArrayCarta(a, i);

    for(i = 0; i < TAMbaralho; i++){
      combate->PilhaCompras[i] = a[i];
    }
    while(i < TAMPilhaCompras){
      combate->PilhaCompras[i].tipo = cartaNula;
      i++; 
    }
  } else{
    Carta a[TAMPilhaCompras];
    int i = 0;
    for(i = 0; i < TAMbaralho; i++){
        a[i] = jogador->Baralho[i];
    }
    
    a[i].tipo = cartaVida;
    a[i].custo = 2;
    a[i].efeito = 10;
    i++;
    
    a[i].tipo = cartaEnergia;
    a[i].custo = 2;
    a[i].efeito = 10;
    i++;

    a[i].tipo = cartaVampiro;
    a[i].custo = 2;
    a[i].efeito = randInt(10, 15);
    i++;

    ShuffleArrayCarta(a, i);

    for(int i = 0; i < TAMPilhaCompras; i++){
      combate->PilhaCompras[i] = a[i];
    }
  }
}

//! Função de reciclar descarte
//Essa função serve para quando a pilha de compras acabar, a pilha de descarte é tranferida para a pilha de compras e depois a pilha de compras é embaralhada
void ReciclarDescarte(Combate *c) {
    //Nessa parte, as cartas da pilha de descarte vão para a de compras
    for(int i = 0; i < c->indiceCartaDescartada; i++){
        //Etapa de verificação: Se a carta no descarte for nula, ela é ignorada
        if (c->PilhaDescarte[i].tipo == cartaNula) {
          continue;
        } else {
          c->PilhaCompras[i] = c->PilhaDescarte[i];
        }
        //Limpa o descarte
        c->PilhaDescarte[i].tipo = cartaNula;
        c->PilhaDescarte[i].custo = 0;
        c->PilhaDescarte[i].efeito = 0;
    }
    
    //Preenchendo o resto da pilha de compras(se tiver) com carta Nula, como uma segurança
    for(int i = c->indiceCartaDescartada; i < TAMPilhaCompras; i++){
      c->PilhaCompras[i].tipo = cartaNula;
    }

    //Embaralhando as cartas
    ShuffleArrayCarta(c->PilhaCompras, c->indiceCartaDescartada);

    //Zerando o contador do descarte
    c->indiceCartaDescartada = 0;
} 

//! Função de criar a mão do jogador
//essa função pega 5 cartas da pilha de Compras para preencher no vetor de mao do jogador
void CriarMao(Combate *c){
  int cartas_na_mao = 0;
    
  // Contando quantas cartas tem na mão
  for(int i=0; i<TAMmao; i++){
    if (c->Mao[i].tipo != cartaNula) cartas_na_mao++;
  }

  int k = 0; // Índice para percorrer a Pilha de Compras

  //Nessa parte é que o vetor mão é preenchido
  while(cartas_na_mao < TAMmao){
    // Verifica se chegamos ao fim da pilha de compras
    // Se chegamos ao fim e não temos cartas, precisaremos recilclar o descarte
    if (k >= TAMPilhaCompras) {  
      //Etapa de verificação: Se não tem nada no descarte também, não tem o porque a função ser chamada
      if (c->indiceCartaDescartada == 0) break; 
      ReciclarDescarte(c);
      k = 0; // Reinicia a busca do começo da nova pilha de Compras formada com o Descarte
    }

    // Se uma carta válida foi achada na compra
    if (c->PilhaCompras[k].tipo != cartaNula){
      //Procura um espaço vazio na mão para ser preenchido com a nova carta
      for(int i=0; i<TAMmao; i++) {
        if(c->Mao[i].tipo == cartaNula){
          c->Mao[i] = c->PilhaCompras[k];
          c->PilhaCompras[k].tipo = cartaNula;
          cartas_na_mao++;
          break;
        }
      }
    }
    k++; // Avança para a próxima carta da pilha de compras
  }
}

//! Função de limpar a mão
//Essa função tiras todas as cartas que estão na mão e coloca na pilha de descarte, depois preenche o vetor com cartas nulas
void LimparMao(Combate *c){
  //Essa função substitui move todas as cartas da mão para pilha de descarte e depois tranformas todas as cartas da mão em cartas nulas
  for(int i = 0; i < TAMmao; i++){
    if(c->Mao[i].tipo != cartaNula){
      c->PilhaDescarte[c->indiceCartaDescartada] = c->Mao[i]; 
      c->indiceCartaDescartada++;
      if(c->indiceCartaDescartada >= TAMbaralho) c->indiceCartaDescartada = TAMbaralho; //segurança caso tenha algum erro, então nunca terá mais cartas na pilha que o tamnho do vetor
    }
    c->Mao[i].tipo = cartaNula;
  }
  c->indiceMao = 0; //reinicio o cursor da mão do jogador
}

//! Função de iniciar turno
//Essa função serve para inicializar as var necessárias para o ínicio de um novo turno do jogador e dos inimigos
void IniciarTurno(Combate *c, Jogador *j){
  //Inicializando as informações do jogador
  j->energia = 3;
  CriarMao(c);
  c->indiceInimigo = 0;
  c->indiceMao = 0;
  j->escudo = 0;

  //Inicializando as informações dos inimigos (nessa parte do código que é defina a quantidade de ações dos inimigos no turno)
  int i = 0;
  if(c->rodada < 12){
    for(i = 0; i < MAXInimigos; i++){
      if(c->inimigos[i].tipo == Fraco) c->inimigos[i].jogadaInimigo = randInt(1, 2);
      if(c->inimigos[i].tipo == Forte) c->inimigos[i].jogadaInimigo = randInt(2, 3);
      int cont;
      for(int k = 0; k < TAMbaralho; k++){
        if(c->inimigos[i].Baralho->tipo != cartaNula) cont++;
      }
      if(c->inimigos[i].jogadaInimigo > cont) CriarBaralhoInimigo(&c->inimigos[i]);
    }
  } else{
    c->inimigos[i].jogadaInimigo = randInt(1, 4);
    int cont;
    for(int k = 0; k < TAMbaralho; k++){
      if(c->inimigos[i].Baralho->tipo != cartaNula) cont++;
    }
    if(c->inimigos[i].jogadaInimigo > cont) CriarBaralhoInimigo(&c->inimigos[i]);
  }
}

//! Chance de surgir um inimigo forte(5%)
//Essa função cria os inimigos, inicializa as informações que eles precisam; Essa função considera que tem 5% de chance
//de ser gerado um inimigo forte
void criarInimigos(Combate *c){
  //Primeiro eu vou criar um inimigo fraco e depois eu vejo se o forte será cria
  if(c->rodada < 12){
    int i = 0;
    c->inimigos[i].vida_maxima = randInt(10, 30);
    c->inimigos[i].vida_atual = c->inimigos[i].vida_maxima;
    c->inimigos[i].tipo = Fraco;
    CriarBaralhoInimigo(&c->inimigos[i]);
    i++;

    int chance = randInt(0,100); //os resultados estão nesse intevalo = [0,100]
    if(chance <= 5){
      c->inimigos[i].vida_maxima = randInt(40, 100);
      c->inimigos[i].vida_atual = c->inimigos[i].vida_maxima;
      c->inimigos[i].tipo = Forte;
      CriarBaralhoInimigo(&c->inimigos[i]);
    } else{
      c->inimigos[i].vida_maxima = randInt(10, 30);
      c->inimigos[i].vida_atual = c->inimigos[i].vida_maxima;
      c->inimigos[i].tipo = Fraco;
      CriarBaralhoInimigo(&c->inimigos[i]);
    }
  } else{
    //Cria um boss
    int i = 0;
    c->inimigos[i].vida_maxima = 250;
    c->inimigos[i].vida_atual = c->inimigos[i].vida_maxima;
    c->inimigos[i].tipo = Boss;
    CriarBaralhoInimigo(&c->inimigos[i]);
  }
}

//! Função de jogada de inimigos
//Essa função é responsável por aplicar as jogadas dos inimigos(ataque ou defesa)
void jogadaInimigo(Combate *c, Jogador *j, Inimigo *e){
  //Reinicializado o escudo dele
  e->escudo = 0; 
  int i = 0, k = 0;
  while((i < e->jogadaInimigo)){
    if(k < TAMbaralho){
      if(e->Baralho[k].tipo == cartaNula) k++;
      else{
        //? Jogada de Ataque
        if(e->Baralho[k].tipo == cartaAtaque){
          int dano = e->Baralho[k].efeito;
          if(j->escudo > 0){
            if(dano >= j->escudo){
              dano -= j->escudo;
              j->escudo = 0;
            } else{
              j->escudo -= dano;
              dano = 0;
            }
          }

          j->vida_atual -= dano;
          if(j->vida_atual < 0) j->vida_atual = 0;

          e->Baralho[k].tipo = cartaNula;
          i++;
          k++;
        }
        //? Jogada de Defesa
        if(e->Baralho[k].tipo == cartaDefesa){
          e->escudo += e->Baralho[k].efeito;
          e->Baralho[k].tipo = cartaNula;
          i++;
          k++;
        }
      }
    } else{
      CriarBaralhoInimigo(e);
      k = 0;
    }
  }
}

//! Função de jogada do boss
//Essa função é responsável por aplicar as jogadas do boss(ataque ou defesa)
void jogadaBoss(Combate *c, Jogador *j, Inimigo *e){
  e->escudo = 0;
  int i = 0, k = 0;
  while((i < e->jogadaInimigo)){
    if(k < TAMbaralho){
      if(e->Baralho[k].tipo == cartaNula)k++;
      else{
        //? Jogada de Ataque
        if(e->Baralho[k].tipo == cartaAtaque){
          int dano = e->Baralho[k].efeito;
          if(j->escudo > 0){
            if(dano >= j->escudo){
                dano -= j->escudo;
                j->escudo = 0;
            } else{
                j->escudo -= dano;
                dano = 0;
            }
          }

          j->vida_atual -= dano;

          if(j->vida_atual < 0){ j->vida_atual = 0;}

          e->Baralho[k].tipo = cartaNula;
          i++;
          k++;
        }

        if(e->Baralho[k].tipo == cartaDefesa){
          e->escudo += e->Baralho[k].efeito;
          e->Baralho[k].tipo = cartaNula;
          i++;
          k++;
        }
      }
    } else{
      CriarBaralhoInimigo(e);
      k = 0;
    }
  }
}

//! Função de dano/ataque -- perde vida
//Essa função aplica o efeito da carta de ataque do jogador
void ataqueJogador(Combate *c, Inimigo *inimigo){
  //Armazenando o dano
  int dano = c->Mao[c->indiceMao].efeito;

  //Levando em conta o escudo do inimigo
  if(inimigo->escudo > 0){
    if(dano >= inimigo->escudo){
        dano -= inimigo->escudo;
        inimigo->escudo = 0;
    } else{
        inimigo->escudo -= dano;
        dano = 0;
    }
  }

  //Se sobrou algum dano depois do escudo, descontar da vida do inimigo
  inimigo->vida_atual -= dano;
  if(inimigo->vida_atual < 0){ inimigo->vida_atual = 0;}

  //Descartando a carta
  c->PilhaDescarte[c->indiceCartaDescartada] = c->Mao[c->indiceMao];
  c->indiceCartaDescartada++;
  c->Mao[c->indiceMao].tipo = cartaNula;
}

void ataqueVampiro(Combate *c, Inimigo *inimigo, Jogador *j){
  //Armazenando o dano
  int dano = c->Mao[c->indiceMao].efeito;
  //Considerando o escudo do inimigo
  if(inimigo->escudo > 0){
    if(dano >= inimigo->escudo){
        dano -= inimigo->escudo;
        inimigo->escudo = 0;
    } else{
        inimigo->escudo -= dano;
        dano = 0;
    }
  }

  //Se sobrou algum dano depois do escudo, desconta da vida do inimigo e incrementa o escudo do jogador
  inimigo->vida_atual -= dano;
  j->escudo += dano;

  if(inimigo->vida_atual < 0){ inimigo->vida_atual = 0;}

  //Descartando a carta
  c->PilhaDescarte[c->indiceCartaDescartada] = c->Mao[c->indiceMao];
  c->indiceCartaDescartada++;
  c->Mao[c->indiceMao].tipo = cartaNula;
}

//! Função de defesa(escudo) -- mais vida
//Essa função aplica o efeito da carta de defesa do jogador
void defesaJogador(Jogador *jogador, Combate *c){
  //Aumenta o escudo do jogador  
  jogador->escudo += c->Mao[c->indiceMao].efeito;
  //Descarta a Carta
  c->PilhaDescarte[c->indiceCartaDescartada] = c->Mao[c->indiceMao];
  c->indiceCartaDescartada++;
  c->Mao[c->indiceMao].tipo = cartaNula;
}

//! Função de Iniciar o Combate
//Essa função inicializa todas as informações necessárias para o ínicio de um combate
void iniciarCombate(Combate *c, Jogador *p, int rodada){
  //Limpa qualquer resto de memória
  memset(c, 0, sizeof(Combate));

  //Como existem cartas de custo zero, eu tenho que limpar os zeros que a etapa anterior preencheu
  LimparMao(c);

  //Inicializando o jogador
  p->energia = 3;
  c->combateEstado = TurnoJogadorEscolhaCarta;
  c->indiceInimigo = 0;
  c->indiceMao = 0;
  c->indiceCartaDescartada = 0;
  c->rodada = rodada;
  CriarPilhaCompras(c, p);
  CriarMao(c);

  //Inicializando os inimigos
  for(int i = 0; i < MAXInimigos; i++){
    c->inimigos[i].escudo = 0;
  }
  
  criarInimigos(c);
  int i = 0;
  if(rodada < 12){
    for(i = 0; i < MAXInimigos; i++){
        if(c->inimigos[i].tipo == Fraco) c->inimigos[i].jogadaInimigo = randInt(1, 2);
        if(c->inimigos[i].tipo == Forte) c->inimigos[i].jogadaInimigo = randInt(2, 3);
    } 
  }else {c->inimigos[i].jogadaInimigo = randInt(1, 4);}
  
  //Mudando os estados
  if(rodada == 1) {c->jogoEstado = EstadoInicio;} 
  else {c->jogoEstado = EstadoJogando;}
  
 
}

//! Função de verificar Mao do Jogador
//Essa função conta quantas cartas válidas tem na mão do jogador
int VerificarCartaMao(Combate *c){
  int cont = 0;
  //Contando quantas cartas válidas tem
  for(int i = 0; i < TAMmao; i++){
    if(c->Mao[i].tipo == cartaNula){
      cont++;
    }
  }
  if(cont == TAMmao){
    return 1;
  }
  else {return 0;}
}

//! Função de Verificar Mortes
//Essa função verifica quem morreu durante a rodada, se retornar 1 significa que tanto o jogador quanto um dos inimigos está vivo;
//se retornar zero significa que ou o jogador ou todos os inimigos morreramna rodada;
int VerificarMortes(Combate *c, Jogador *j){
  if((j->vida_atual > 0) && ((c->inimigos[0].vida_atual > 0) || (c->inimigos[1].vida_atual > 0))){
    return 1;
  }
  else return 0;
}

//! Função de Trocar Música
//Essa função é responsavel por inicializar as músicas do jogo, e garantir que antes de reproduzir a música, nenhuma outra está tocando;
void MudarMusica(Renderer* render, ALLEGRO_AUDIO_STREAM* novaMusica){
  //Se tem uma música tocando atualmente, paramos ela e limpamos ela
  if(render->musica_tocando_agora != NULL) {
    al_set_audio_stream_playing(render->musica_tocando_agora, false);
    al_detach_audio_stream(render->musica_tocando_agora);
    al_rewind_audio_stream(render->musica_tocando_agora);
    render->musica_tocando_agora = NULL;
  }

  //Coloca a nova música
  if(novaMusica != NULL) {
    render->musica_tocando_agora = novaMusica; // Atualiza o rastreador
    al_attach_audio_stream_to_mixer(novaMusica, al_get_default_mixer());
    al_set_audio_stream_playmode(novaMusica, ALLEGRO_PLAYMODE_LOOP); //coloca a música para tocar
    al_set_audio_stream_playing(novaMusica, true);
  }
}

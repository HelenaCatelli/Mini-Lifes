#ifndef TIPOS_H
#define TIPOS_H

enum Cena {
  CENA_QUARTO,
  CENA_MAPA,
  CENA_LOJA,
  CENA_MINIGAME
};

enum TipoTransicao {
  TRANS_NENHUMA,
  TRANS_CENA,
  TRANS_ABRIR_FICHA,
  TRANS_FECHAR_FICHA,
  TRANS_ABRIR_ARMARIO,
  TRANS_FECHAR_ARMARIO
};

struct ItemArmario {
  bool ehMovel;
  int cat;
  int id;
};

struct CirculoIlha {
  int x;
  int y;
  int r;
};

struct ObjetoChuva {
  float x;
  float y;
  float velY;
  int tipo; // 0: Morango (+5), 1: Estrela (+10), 2: Nuvem Raio (-5)
};

#endif

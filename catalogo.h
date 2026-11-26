#pragma once

#include <Arduino.h>
#include <pgmspace.h>

// =====================================================================
// BANCO DE DADOS CENTRALIZADO DA LOJA (PROGMEM / PRONTO PARA JSON/WI-FI)
// =====================================================================

enum CategoriaItem : uint8_t {
  // Sala (0..5 mapeia movelEquipado[0..5]/maskMoveis[0..5]; 6=Mesa, 7=Armário)
  CAT_SALA_PAREDE      = 0,
  CAT_SALA_CHAO        = 1,
  CAT_SALA_TAPETE      = 2,
  CAT_SALA_JANELA      = 3,
  CAT_SALA_CAMA        = 4,
  CAT_SALA_MOVEL       = 5,
  CAT_SALA_MESA        = 6,
  CAT_SALA_ARMARIO     = 7,

  // Banheiro (mapeia para banhoEquipado[0..7] e maskBanho[0..7] via cat - CAT_BANHO_BASE)
  CAT_BANHO_BASE       = 10,
  CAT_BANHO_BANHEIRA   = 10,
  CAT_BANHO_AZULEJO    = 11,
  CAT_BANHO_ESPELHO    = 12,
  CAT_BANHO_PRATELEIRA = 13,
  CAT_BANHO_PISO       = 14,
  CAT_BANHO_VASO       = 15,
  CAT_BANHO_PIA        = 16,
  CAT_BANHO_TOALHA     = 17,

  // Boutique (mapeia para lookEquipado[0..1] e maskLooks[0..1] via cat - CAT_BOUTIQUE_BASE)
  CAT_BOUTIQUE_BASE    = 20,
  CAT_BOUTIQUE_CHAPEU  = 20,
  CAT_BOUTIQUE_ROUPA   = 21
};

enum SilhuetaItem : uint8_t {
  SIL_0 = 0,
  SIL_1 = 1,
  SIL_2 = 2,
  SIL_3 = 3,
  SIL_4 = 4,
  SIL_5 = 5
};

enum DetalheItem : uint8_t {
  DET_NENHUM  = 0,
  DET_LACO    = 1,
  DET_ESTRELA = 2,
  DET_CORACAO = 3,
  DET_FLOR    = 4,
  DET_ORELHA  = 5,
  DET_MORANGO = 6
};

enum RaridadeItem : uint8_t {
  RAR_COMUM    = 0,
  RAR_RARO     = 1,
  RAR_ESPECIAL = 2
};

struct ItemCatalogo {
  uint8_t categoria;
  uint8_t itemId;        // índice 0..31 dentro da bitmask uint32_t da categoria
  uint8_t silhueta;      // modelo geométrico base (0..5)
  uint8_t detalhe;       // detalhe temático (0=nenhum, 1=laço, 2=estrela, 3=coração, 4=flor, 5=orelha, 6=morango)
  uint16_t corBase;      // RGB565 principal
  uint16_t corSec;       // RGB565 secundária / destaque
  uint16_t corContorno;  // RGB565 contorno colorido por material
  uint16_t preco;
  uint8_t raridade;      // 0=Comum, 1=Raro, 2=Especial
  char nome[14];
};

// Inventário em RAM para Mesinha (CAT_SALA_MESA) e Armário (CAT_SALA_ARMARIO)
uint8_t mesaEquipado    = 0;
uint32_t maskMesa       = 1UL;
uint8_t armarioEquipado = 0;
uint32_t maskArmario    = 1UL;

const uint8_t TOTAL_CATALOGO_MOVEIS   = 127; // 3+3+20+3+20+3+20+20 Sala + 35 Banheiro
const uint8_t TOTAL_CATALOGO_BOUTIQUE = 32;  // 16 Chapéus + 16 Roupas
const uint8_t VITRINE_MOVEIS_QTD      = 6;
const uint8_t VITRINE_BOUTIQUE_QTD    = 4;

const ItemCatalogo CATALOGO_MOVEIS[TOTAL_CATALOGO_MOVEIS] PROGMEM = {
  // --- SALA: PAREDE (3) ---
  {CAT_SALA_PAREDE, 0, SIL_0, DET_NENHUM, C_UI_FUNDO,      C_UI_DESTAQUE,   C_OUTLINE_ROSA,  0, RAR_COMUM, "LISTRAS ROSA"},
  {CAT_SALA_PAREDE, 1, SIL_1, DET_NENHUM, C_CREME,         C_AMARELO_LUZ,   0xD509,         25, RAR_COMUM, "POA AMARELO"},
  {CAT_SALA_PAREDE, 2, SIL_2, DET_NENHUM, C_LAVANDA_2,     C_LILAS,         0x8C55,         25, RAR_RARO,  "TIJOLO LAV."},
  // --- SALA: CHAO (3) ---
  {CAT_SALA_CHAO,   0, SIL_0, DET_NENHUM, C_LILAS_PISO,    C_LAVANDA_2,     0x8C55,          0, RAR_COMUM, "LILAS LISO"},
  {CAT_SALA_CHAO,   1, SIL_2, DET_NENHUM, C_MADEIRA_CLARA, C_MADEIRA_LINHA, 0x92A7,         25, RAR_COMUM, "MADEIRA"},
  {CAT_SALA_CHAO,   2, SIL_3, DET_NENHUM, C_UI_FUNDO,      C_ESPUMA,        0xC9CF,         25, RAR_RARO,  "XADREZ ROSA"},

  // --- SALA: TAPETE (20 itens: 0=Nuvem Sombreada, 1=Redondo Rendado, 2=Coração Fofo, 3=Ursinho/Gatinho, 4=Retangular Xadrez) ---
  {CAT_SALA_TAPETE,  0, SIL_1, DET_NENHUM,  C_LILAS,         C_LAVANDA_2,     0xBD5A,  0, RAR_COMUM,    "TAPETE OVAL"},
  {CAT_SALA_TAPETE,  1, SIL_2, DET_CORACAO, C_ROSA_CHQ,      C_UI_DESTAQUE,   0xC9CF, 25, RAR_RARO,     "TAP. CORACAO"},
  {CAT_SALA_TAPETE,  2, SIL_0, DET_ESTRELA, C_CEU_PASTEL_3,  C_AMARELO_LUZ,   0x8E9D, 30, RAR_RARO,     "TAP. NUVEM"},
  {CAT_SALA_TAPETE,  3, SIL_1, DET_LACO,    C_ROSA_DOCE,     C_ESPUMA,        0xC9CF, 25, RAR_COMUM,    "RENDA ROSA"},
  {CAT_SALA_TAPETE,  4, SIL_3, DET_ORELHA,  C_CREME,         C_ROSA_DOCE,     0x92A7, 35, RAR_RARO,     "TAP. GATINHO"},
  {CAT_SALA_TAPETE,  5, SIL_4, DET_NENHUM,  C_MENTA_2,       C_CREME,         0x2C4A, 25, RAR_COMUM,    "XADREZ MENTA"},
  {CAT_SALA_TAPETE,  6, SIL_0, DET_CORACAO, C_ROSA_DOCE,     C_ESPUMA,        0xC9CF, 35, RAR_RARO,     "NUVEM DOCE"},
  {CAT_SALA_TAPETE,  7, SIL_2, DET_MORANGO, C_VERMELHO_TEL,  C_ROSA_DOCE,     0x81E3, 45, RAR_ESPECIAL, "COR. MORANGO"},
  {CAT_SALA_TAPETE,  8, SIL_3, DET_ORELHA,  C_AREIA,         C_PESSEGO,       0x92A7, 35, RAR_RARO,     "TAP. URSINHO"},
  {CAT_SALA_TAPETE,  9, SIL_4, DET_FLOR,    C_PESSEGO,       C_CREME_AMARELO, 0xB2C8, 25, RAR_COMUM,    "QUAD. PESSEG"},
  {CAT_SALA_TAPETE, 10, SIL_1, DET_FLOR,    0x9F12,          C_CREME,         0x2C4A, 30, RAR_RARO,     "RENDA MATCHA"},
  {CAT_SALA_TAPETE, 11, SIL_0, DET_ESTRELA, C_LAVANDA_2,     C_AMARELO_LUZ,   0x69D5, 45, RAR_ESPECIAL, "NUVEM SONHO"},
  {CAT_SALA_TAPETE, 12, SIL_2, DET_LACO,    C_AGUA_RASA,     C_CEU_PASTEL_3,  0x345B, 30, RAR_RARO,     "COR. CELESTE"},
  {CAT_SALA_TAPETE, 13, SIL_3, DET_ESTRELA, C_LAVANDA_2,     C_LILAS,         0x69D5, 40, RAR_RARO,     "URSO LAVANDA"},
  {CAT_SALA_TAPETE, 14, SIL_4, DET_CORACAO, C_UI_FUNDO,      C_CREME,         0xC9CF, 25, RAR_COMUM,    "XADREZ DOCE"},
  {CAT_SALA_TAPETE, 15, SIL_1, DET_ESTRELA, C_OURO,          C_CREME_AMARELO, 0xB3C3, 50, RAR_ESPECIAL, "TAP. REAL"},
  {CAT_SALA_TAPETE, 16, SIL_0, DET_FLOR,    C_MENTA_2,       C_CEU_PASTEL_3,  0x345B, 35, RAR_RARO,     "NUVEM BRISA"},
  {CAT_SALA_TAPETE, 17, SIL_2, DET_ESTRELA, 0xB55E,          C_AMARELO_LUZ,   0x69D5, 40, RAR_RARO,     "COR. CREPUS."},
  {CAT_SALA_TAPETE, 18, SIL_3, DET_MORANGO, C_ROSA_DOCE,     C_CREME,         0x81E3, 45, RAR_ESPECIAL, "NEKO MORANGO"},
  {CAT_SALA_TAPETE, 19, SIL_4, DET_ESTRELA, C_CEU_PASTEL_2,  C_ESPUMA,        0x345B, 30, RAR_COMUM,    "XADREZ CEU"},

  // --- SALA: JANELA (3) ---
  {CAT_SALA_JANELA, 0, SIL_0, DET_NENHUM, C_UI_FUNDO,      C_CEU_PASTEL_3, 0xC9CF,  0, RAR_COMUM, "JAN. SIMPLES"},
  {CAT_SALA_JANELA, 1, SIL_3, DET_LACO,   C_ROSA_CHQ,      C_UI_FUNDO,     0xC9CF, 25, RAR_RARO,  "CORTINA LACO"},
  {CAT_SALA_JANELA, 2, SIL_3, DET_FLOR,   C_MADEIRA_CLARA, C_GRAMA_LUZ,    0xC465, 25, RAR_RARO,  "FLOREIRA"},

  // --- SALA: CAMA DIREITA (20 itens: 0=Almofadão, 1=Poltrona Princesa, 2=Cama Nuvem, 3=Cama Gatinho, 4=Sofazinho Retrô) ---
  {CAT_SALA_CAMA,  0, SIL_0, DET_NENHUM,  C_UI_DESTAQUE,   C_AMARELO_LUZ,   0xC9CF,  0, RAR_COMUM,    "ALMOFADAO"},
  {CAT_SALA_CAMA,  1, SIL_0, DET_LACO,    C_ROSA_CHQ,      C_CREME,         0xC9CF, 25, RAR_COMUM,    "CAMINHA ROSA"},
  {CAT_SALA_CAMA,  2, SIL_1, DET_ESTRELA, C_OURO,          C_ROSA_CHQ,      0xB3C3, 60, RAR_ESPECIAL, "SOFA REAL"},
  {CAT_SALA_CAMA,  3, SIL_2, DET_ESTRELA, C_CEU_PASTEL_3,  C_AMARELO_LUZ,   0x8E9D, 45, RAR_RARO,     "CAMA NUVEM"},
  {CAT_SALA_CAMA,  4, SIL_3, DET_ORELHA,  C_CREME,         C_ROSA_DOCE,     0x92A7, 45, RAR_RARO,     "CAMA GATINHO"},
  {CAT_SALA_CAMA,  5, SIL_4, DET_CORACAO, C_MENTA_1,       C_CREME,         0x2C4A, 35, RAR_COMUM,    "SOFA MENTA"},
  {CAT_SALA_CAMA,  6, SIL_1, DET_LACO,    C_LAVANDA_2,     C_LILAS,         0x69D5, 55, RAR_ESPECIAL, "POLTR. FADA"},
  {CAT_SALA_CAMA,  7, SIL_0, DET_MORANGO, C_VERMELHO_TEL,  C_ROSA_DOCE,     0x81E3, 35, RAR_RARO,     "ALMOF. MORAN"},
  {CAT_SALA_CAMA,  8, SIL_2, DET_CORACAO, C_ROSA_DOCE,     C_ESPUMA,        0xC9CF, 40, RAR_RARO,     "NUVEM ALGOD."},
  {CAT_SALA_CAMA,  9, SIL_3, DET_ORELHA,  C_LILAS,         C_AMARELO_LUZ,   0x69D5, 50, RAR_RARO,     "NEKO LAVANDA"},
  {CAT_SALA_CAMA, 10, SIL_4, DET_NENHUM,  C_AREIA,         C_MADEIRA_CLARA, 0x92A7, 30, RAR_COMUM,    "SOFA MEL"},
  {CAT_SALA_CAMA, 11, SIL_1, DET_FLOR,    C_PESSEGO,       C_CREME_AMARELO, 0xB2C8, 50, RAR_RARO,     "POLTR. FLOR"},
  {CAT_SALA_CAMA, 12, SIL_0, DET_ESTRELA, 0xB55E,          C_AMARELO_LUZ,   0x69D5, 30, RAR_COMUM,    "PUFF CREPUS."},
  {CAT_SALA_CAMA, 13, SIL_2, DET_LACO,    C_MENTA_2,       C_ESPUMA,        0x345B, 40, RAR_RARO,     "NUVEM MENTA"},
  {CAT_SALA_CAMA, 14, SIL_3, DET_MORANGO, C_ROSA_CHQ,      C_CREME,         0x81E3, 60, RAR_ESPECIAL, "NEKO CEREJA"},
  {CAT_SALA_CAMA, 15, SIL_4, DET_FLOR,    0x9F12,          C_CREME,         0x2C4A, 35, RAR_COMUM,    "SOFA MATCHA"},
  {CAT_SALA_CAMA, 16, SIL_1, DET_CORACAO, C_ROSA_CHQ,      C_AMARELO_LUZ,   0xC9CF, 65, RAR_ESPECIAL, "TRONO DOCE"},
  {CAT_SALA_CAMA, 17, SIL_0, DET_FLOR,    C_CREME_AMARELO, C_GRAMA_LUZ,     0xD509, 25, RAR_COMUM,    "PUFF MARGAR."},
  {CAT_SALA_CAMA, 18, SIL_2, DET_ESTRELA, C_AGUA_RASA,     C_AMARELO_LUZ,   0x345B, 45, RAR_RARO,     "NUVEM CELEST"},
  {CAT_SALA_CAMA, 19, SIL_4, DET_LACO,    C_ROSA_DOCE,     C_LILAS,         0xC9CF, 40, RAR_RARO,     "SOFA RETRO"},

  // --- SALA: MOVEL ESQUERDA DECOR (3) ---
  {CAT_SALA_MOVEL, 0, SIL_0, DET_NENHUM,  C_CINZA_VAZ,     C_ESPUMA,        0x8C55,  0, RAR_COMUM,    "VAZIO"},
  {CAT_SALA_MOVEL, 1, SIL_3, DET_NENHUM,  C_AGUA_RASA,     C_LARANJA_TELHA, 0x345B, 25, RAR_RARO,     "AQUARIO"},
  {CAT_SALA_MOVEL, 2, SIL_2, DET_ESTRELA, C_MADEIRA_CLARA, C_GRAMA_LUZ,     0x92A7, 25, RAR_ESPECIAL, "ESTANTE"},

  // --- SALA: MESINHA (20 itens: 0=Redonda c/ Toalhinha, 1=Madeira Clássica, 2=Nuvem, 3=Flor, 4=Coração) ---
  {CAT_SALA_MESA,  0, SIL_0, DET_NENHUM,  C_UI_FUNDO,      C_MADEIRA_CLARA, 0xC9CF,  0, RAR_COMUM,    "MESA TOALHA"},
  {CAT_SALA_MESA,  1, SIL_1, DET_NENHUM,  C_MADEIRA_CLARA, C_AREIA,         0x92A7, 25, RAR_COMUM,    "MESA MEL"},
  {CAT_SALA_MESA,  2, SIL_2, DET_ESTRELA, C_CEU_PASTEL_3,  C_AMARELO_LUZ,   0x8E9D, 40, RAR_RARO,     "MESA NUVEM"},
  {CAT_SALA_MESA,  3, SIL_3, DET_FLOR,    C_ROSA_DOCE,     C_GRAMA_LUZ,     0xC9CF, 35, RAR_RARO,     "MESA FLOR"},
  {CAT_SALA_MESA,  4, SIL_4, DET_CORACAO, C_ROSA_CHQ,      C_ESPUMA,        0xC9CF, 45, RAR_RARO,     "MESA CORACAO"},
  {CAT_SALA_MESA,  5, SIL_0, DET_LACO,    C_LAVANDA_2,     C_LILAS,         0x69D5, 30, RAR_COMUM,    "MESA LAVANDA"},
  {CAT_SALA_MESA,  6, SIL_1, DET_ESTRELA, C_OURO,          C_CREME_AMARELO, 0xB3C3, 55, RAR_ESPECIAL, "MESA REAL"},
  {CAT_SALA_MESA,  7, SIL_2, DET_CORACAO, C_ROSA_DOCE,     C_ESPUMA,        0xC9CF, 40, RAR_RARO,     "NUVEM DOCE"},
  {CAT_SALA_MESA,  8, SIL_3, DET_FLOR,    0x9F12,          C_CREME_AMARELO, 0x2C4A, 35, RAR_COMUM,    "MESA MATCHA"},
  {CAT_SALA_MESA,  9, SIL_4, DET_MORANGO, C_VERMELHO_TEL,  C_ROSA_DOCE,     0x81E3, 55, RAR_ESPECIAL, "MESA MORANGO"},
  {CAT_SALA_MESA, 10, SIL_0, DET_FLOR,    C_MENTA_2,       C_CREME,         0x2C4A, 25, RAR_COMUM,    "MESA MENTA"},
  {CAT_SALA_MESA, 11, SIL_1, DET_NENHUM,  C_PESSEGO,       C_MADEIRA_CLARA, 0xB2C8, 30, RAR_COMUM,    "MESA PESSEGO"},
  {CAT_SALA_MESA, 12, SIL_2, DET_ESTRELA, 0xB55E,          C_AMARELO_LUZ,   0x69D5, 50, RAR_ESPECIAL, "NUVEM ESTREL"},
  {CAT_SALA_MESA, 13, SIL_3, DET_FLOR,    C_AMARELO_LUZ,   C_GRAMA_LUZ,     0xD509, 35, RAR_RARO,     "MESA GIRASS."},
  {CAT_SALA_MESA, 14, SIL_4, DET_LACO,    C_AGUA_RASA,     C_ESPUMA,        0x345B, 40, RAR_RARO,     "COR. CELESTE"},
  {CAT_SALA_MESA, 15, SIL_0, DET_MORANGO, C_CREME,         C_ROSA_CHQ,      0x81E3, 35, RAR_RARO,     "MESA BOLO"},
  {CAT_SALA_MESA, 16, SIL_1, DET_CORACAO, C_UI_FUNDO,      C_CREME,         0xC9CF, 30, RAR_COMUM,    "MESA DOCE"},
  {CAT_SALA_MESA, 17, SIL_2, DET_LACO,    C_MENTA_2,       C_ESPUMA,        0x345B, 40, RAR_RARO,     "NUVEM BRISA"},
  {CAT_SALA_MESA, 18, SIL_3, DET_ESTRELA, C_LILAS,         C_AMARELO_LUZ,   0x69D5, 45, RAR_RARO,     "FLOR FADA"},
  {CAT_SALA_MESA, 19, SIL_4, DET_ESTRELA, 0xF24C,          C_CREME_AMARELO, 0x81E3, 55, RAR_ESPECIAL, "COR. CEREJA"},

  // --- SALA: ARMARIO (20 itens: 0=Guarda-Roupa 2P, 1=Estante Aberta, 2=Cômoda/Penteadeira, 3=Arco Princesa, 4=Armário Gatinho) ---
  {CAT_SALA_ARMARIO,  0, SIL_0, DET_LACO,    C_CREME,         C_ROSA_CHQ,      0xC9CF,  0, RAR_COMUM,    "GUARDA-ROUPA"},
  {CAT_SALA_ARMARIO,  1, SIL_1, DET_ESTRELA, C_MADEIRA_CLARA, C_ROSA_DOCE,     0x92A7, 35, RAR_COMUM,    "ESTANTE FOFA"},
  {CAT_SALA_ARMARIO,  2, SIL_2, DET_CORACAO, C_ROSA_DOCE,     C_CEU_PASTEL_3,  0xC9CF, 45, RAR_RARO,     "PENTEADEIRA"},
  {CAT_SALA_ARMARIO,  3, SIL_3, DET_ESTRELA, C_LAVANDA_2,     C_AMARELO_LUZ,   0x69D5, 65, RAR_ESPECIAL, "ARCO PRINCES"},
  {CAT_SALA_ARMARIO,  4, SIL_4, DET_ORELHA,  C_CREME,         C_ROSA_DOCE,     0x92A7, 50, RAR_RARO,     "ARM. GATINHO"},
  {CAT_SALA_ARMARIO,  5, SIL_0, DET_FLOR,    C_MENTA_2,       C_GRAMA_LUZ,     0x2C4A, 30, RAR_COMUM,    "ARM. MENTA"},
  {CAT_SALA_ARMARIO,  6, SIL_1, DET_MORANGO, C_CREME,         C_VERMELHO_TEL,  0x81E3, 40, RAR_RARO,     "EST. MORANGO"},
  {CAT_SALA_ARMARIO,  7, SIL_2, DET_LACO,    C_LAVANDA_2,     C_LILAS,         0x69D5, 45, RAR_RARO,     "COMODA FADA"},
  {CAT_SALA_ARMARIO,  8, SIL_3, DET_CORACAO, C_OURO,          C_ROSA_CHQ,      0xB3C3, 70, RAR_ESPECIAL, "ARM. REAL"},
  {CAT_SALA_ARMARIO,  9, SIL_4, DET_ORELHA,  C_LILAS,         C_AMARELO_LUZ,   0x69D5, 50, RAR_RARO,     "NEKO LAVANDA"},
  {CAT_SALA_ARMARIO, 10, SIL_0, DET_NENHUM,  C_MADEIRA_CLARA, C_AREIA,         0x92A7, 25, RAR_COMUM,    "ARM. MEL"},
  {CAT_SALA_ARMARIO, 11, SIL_1, DET_FLOR,    0x9F12,          C_CREME_AMARELO, 0x2C4A, 35, RAR_COMUM,    "EST. MATCHA"},
  {CAT_SALA_ARMARIO, 12, SIL_2, DET_ESTRELA, C_AGUA_RASA,     C_ESPUMA,        0x345B, 45, RAR_RARO,     "PENTEAD. CEU"},
  {CAT_SALA_ARMARIO, 13, SIL_3, DET_LACO,    C_ROSA_DOCE,     C_ESPUMA,        0xC9CF, 60, RAR_ESPECIAL, "ARCO ALGODAO"},
  {CAT_SALA_ARMARIO, 14, SIL_4, DET_MORANGO, C_ROSA_CHQ,      C_CREME,         0x81E3, 55, RAR_ESPECIAL, "NEKO CEREJA"},
  {CAT_SALA_ARMARIO, 15, SIL_0, DET_CORACAO, C_PESSEGO,       C_CREME_AMARELO, 0xB2C8, 30, RAR_COMUM,    "ARM. PESSEGO"},
  {CAT_SALA_ARMARIO, 16, SIL_1, DET_ESTRELA, 0xB55E,          C_AMARELO_LUZ,   0x69D5, 40, RAR_RARO,     "EST. CREPUS."},
  {CAT_SALA_ARMARIO, 17, SIL_2, DET_FLOR,    C_CREME_AMARELO, C_PESSEGO,       0xD509, 40, RAR_COMUM,    "COMODA MEL"},
  {CAT_SALA_ARMARIO, 18, SIL_3, DET_ESTRELA, C_CEU_PASTEL_3,  C_AGUA_RASA,     0x345B, 60, RAR_ESPECIAL, "ARCO CRISTAL"},
  {CAT_SALA_ARMARIO, 19, SIL_4, DET_ORELHA,  C_MENTA_2,       C_ESPUMA,        0x2C4A, 45, RAR_RARO,     "NEKO MENTA"},

  // --- BANHEIRO: BANHEIRA (5) ---
  {CAT_BANHO_BANHEIRA, 0, SIL_2, DET_NENHUM,  C_ESPUMA,        C_AGUA_RASA, 0x8C55,  0, RAR_COMUM,    "CLASSICA"},
  {CAT_BANHO_BANHEIRA, 1, SIL_1, DET_NENHUM,  C_ROSA_DOCE,     C_MENTA_2,   0xC9CF, 35, RAR_COMUM,    "CONCHA"},
  {CAT_BANHO_BANHEIRA, 2, SIL_2, DET_NENHUM,  C_MADEIRA_CLARA, C_AGUA_RASA, 0x92A7, 45, RAR_RARO,     "OFURO"},
  {CAT_BANHO_BANHEIRA, 3, SIL_1, DET_ESTRELA, C_ESPUMA,        C_AGUA_RASA, 0x345B, 55, RAR_RARO,     "NUVEM"},
  {CAT_BANHO_BANHEIRA, 4, SIL_4, DET_LACO,    C_LAVANDA_2,     C_ROSA_CHQ,  0x69D5, 75, RAR_ESPECIAL, "PRINCESA"},
  // --- BANHEIRO: AZULEJO (5) ---
  {CAT_BANHO_AZULEJO, 0, SIL_0, DET_NENHUM, C_CEU_PASTEL_3,  C_MENTA_2,   0x345B,  0, RAR_COMUM, "MENTA"},
  {CAT_BANHO_AZULEJO, 1, SIL_0, DET_NENHUM, C_UI_FUNDO,      C_ROSA_DOCE, 0xC9CF, 25, RAR_COMUM, "ROSA DOCE"},
  {CAT_BANHO_AZULEJO, 2, SIL_0, DET_NENHUM, C_AGUA_RASA,     C_ESPUMA,    0x345B, 30, RAR_COMUM, "PISCINA"},
  {CAT_BANHO_AZULEJO, 3, SIL_3, DET_FLOR,   C_LAVANDA_2,     C_CREME,     0x69D5, 35, RAR_RARO,  "LAVANDA"},
  {CAT_BANHO_AZULEJO, 4, SIL_2, DET_NENHUM, C_CREME_AMARELO, C_PESSEGO,   0x92A7, 40, RAR_RARO,  "CREME RETRO"},
  // --- BANHEIRO: ESPELHO (4) ---
  {CAT_BANHO_ESPELHO, 0, SIL_1, DET_NENHUM,  C_UI_FUNDO,  C_CEU_PASTEL_3, 0xC9CF,  0, RAR_COMUM,    "REDONDO"},
  {CAT_BANHO_ESPELHO, 1, SIL_3, DET_CORACAO, C_ROSA_CHQ,  C_CEU_PASTEL_3, 0xC9CF, 30, RAR_COMUM,    "CORACAO"},
  {CAT_BANHO_ESPELHO, 2, SIL_3, DET_ORELHA,  C_CREME,     C_ROSA_DOCE,    0x92A7, 45, RAR_RARO,     "GATINHO"},
  {CAT_BANHO_ESPELHO, 3, SIL_4, DET_ESTRELA, C_OURO,      C_AMARELO_LUZ,  0xB3C3, 65, RAR_ESPECIAL, "REAL"},
  // --- BANHEIRO: PRATELEIRA (4) ---
  {CAT_BANHO_PRATELEIRA, 0, SIL_0, DET_NENHUM,  C_CREME,         C_ROSA_CHQ,   0x8C55,  0, RAR_COMUM,    "FRASCOS"},
  {CAT_BANHO_PRATELEIRA, 1, SIL_1, DET_CORACAO, C_MENTA_2,       C_AGUA_RASA,  0x345B, 35, RAR_COMUM,    "BOLHAS"},
  {CAT_BANHO_PRATELEIRA, 2, SIL_2, DET_FLOR,    C_MADEIRA_CLARA, C_GRAMA_LUZ,  0x92A7, 45, RAR_RARO,     "BOTANICO"},
  {CAT_BANHO_PRATELEIRA, 3, SIL_3, DET_NENHUM,  C_AMARELO_LUZ,   C_ROSA_DOCE,  0xB3C3, 55, RAR_ESPECIAL, "PATINHOS"},
  // --- BANHEIRO: PISO (5) ---
  {CAT_BANHO_PISO, 0, SIL_0, DET_NENHUM, C_MENTA_2,   C_CREME,        0x2C4A,  0, RAR_COMUM, "MENTA"},
  {CAT_BANHO_PISO, 1, SIL_0, DET_NENHUM, C_ROSA_DOCE, C_UI_FUNDO,     0xC9CF, 20, RAR_COMUM, "ROSA"},
  {CAT_BANHO_PISO, 2, SIL_0, DET_NENHUM, C_AGUA_RASA, C_CEU_PASTEL_3, 0x345B, 25, RAR_COMUM, "PISCINA"},
  {CAT_BANHO_PISO, 3, SIL_2, DET_NENHUM, 0xEDD0,      0xF6D5,         0x92A7, 35, RAR_RARO,  "MADEIRA"},
  {CAT_BANHO_PISO, 4, SIL_3, DET_NENHUM, C_LAVANDA_2, C_CREME,        0x69D5, 30, RAR_RARO,  "LAVANDA"},
  // --- BANHEIRO: VASO (4) ---
  {CAT_BANHO_VASO, 0, SIL_2, DET_NENHUM,  C_ESPUMA,    C_ROSA_CHQ,     0x8C55,  0, RAR_COMUM,    "CLASSICO"},
  {CAT_BANHO_VASO, 1, SIL_1, DET_NENHUM,  C_ESPUMA,    C_CEU_PASTEL_3, 0x345B, 35, RAR_COMUM,    "NUVEM"},
  {CAT_BANHO_VASO, 2, SIL_3, DET_ORELHA,  C_CREME,     C_ROSA_DOCE,    0x8C55, 50, RAR_RARO,     "GATINHO"},
  {CAT_BANHO_VASO, 3, SIL_4, DET_ESTRELA, C_LAVANDA_2, C_OURO,         0x69D5, 65, RAR_ESPECIAL, "REAL"},
  // --- BANHEIRO: PIA (4) ---
  {CAT_BANHO_PIA, 0, SIL_2, DET_NENHUM, C_ESPUMA,    C_AGUA_RASA,   0x8C55,  0, RAR_COMUM,    "CLASSICA"},
  {CAT_BANHO_PIA, 1, SIL_1, DET_NENHUM, C_ROSA_DOCE, C_OURO,        0xC9CF, 35, RAR_COMUM,    "ROSA DOCE"},
  {CAT_BANHO_PIA, 2, SIL_2, DET_NENHUM, 0xEDD0,      C_GRAMA_LUZ,   0x92A7, 45, RAR_RARO,     "OFURO"},
  {CAT_BANHO_PIA, 3, SIL_4, DET_LACO,   C_LAVANDA_2, C_AMARELO_LUZ, 0x69D5, 65, RAR_ESPECIAL, "PRINCESA"},
  // --- BANHEIRO: TOALHA (4) ---
  {CAT_BANHO_TOALHA, 0, SIL_0, DET_NENHUM, C_UI_DESTAQUE, C_ESPUMA,    0x8C55,  0, RAR_COMUM, "BRANCA"},
  {CAT_BANHO_TOALHA, 1, SIL_1, DET_LACO,   C_ROSA_DOCE,   C_ROSA_CHQ,  0xC9CF, 20, RAR_COMUM, "ROSA LACO"},
  {CAT_BANHO_TOALHA, 2, SIL_2, DET_NENHUM, C_ESPUMA,      C_AGUA_RASA, 0x345B, 25, RAR_COMUM, "LISTRADA"},
  {CAT_BANHO_TOALHA, 3, SIL_3, DET_NENHUM, C_AMARELO_LUZ, C_OURO,      0xB3C3, 35, RAR_RARO,  "PATINHO"}
};

const ItemCatalogo CATALOGO_BOUTIQUE[TOTAL_CATALOGO_BOUTIQUE] PROGMEM = {
  // --- BOUTIQUE: CHAPEU (16 itens: 0=Laço, 1=Coroa, 2=Boina, 3=Gorro Orelhinhas, 4=Fone Kawaii, 5=Chapéu Morango/Flor) ---
  {CAT_BOUTIQUE_CHAPEU,  0, SIL_0, DET_NENHUM,  C_CINZA_VAZ,   C_ESPUMA,       0x8C55,  0, RAR_COMUM,    "SEM CHAPEU"},
  {CAT_BOUTIQUE_CHAPEU,  1, SIL_0, DET_LACO,    C_ROSA_CHQ,    C_UI_FUNDO,     0xC9CF,  0, RAR_COMUM,    "LACO ROSA"},
  {CAT_BOUTIQUE_CHAPEU,  2, SIL_1, DET_ESTRELA, C_OURO,        C_ROSA_CHQ,     0xB3C3, 50, RAR_ESPECIAL, "COROA REAL"},
  {CAT_BOUTIQUE_CHAPEU,  3, SIL_4, DET_CORACAO, C_ROSA_CHQ,    C_AGUA_RASA,    0x345B, 40, RAR_RARO,     "HEADPHONE"},
  {CAT_BOUTIQUE_CHAPEU,  4, SIL_2, DET_NENHUM,  C_ROSA_CHQ,    C_CREME,        0xC9CF, 30, RAR_COMUM,    "BOINA DOCE"},
  {CAT_BOUTIQUE_CHAPEU,  5, SIL_3, DET_ORELHA,  C_CREME,       C_ROSA_DOCE,    0x92A7, 35, RAR_RARO,     "GORRO NEKO"},
  {CAT_BOUTIQUE_CHAPEU,  6, SIL_5, DET_MORANGO, C_VERMELHO_TEL,C_GRAMA_LUZ,    0x81E3, 45, RAR_RARO,     "CHAP. MORAN."},
  {CAT_BOUTIQUE_CHAPEU,  7, SIL_0, DET_LACO,    C_AGUA_RASA,   C_ESPUMA,       0x345B, 25, RAR_COMUM,    "LACO CELEST"},
  {CAT_BOUTIQUE_CHAPEU,  8, SIL_1, DET_CORACAO, C_LILAS,       C_AMARELO_LUZ,  0x69D5, 55, RAR_ESPECIAL, "TIARA FADA"},
  {CAT_BOUTIQUE_CHAPEU,  9, SIL_2, DET_ESTRELA, C_LAVANDA_2,   C_AMARELO_LUZ,  0x69D5, 35, RAR_COMUM,    "BOINA SONHO"},
  {CAT_BOUTIQUE_CHAPEU, 10, SIL_3, DET_ORELHA,  C_AREIA,       C_PESSEGO,      0x92A7, 35, RAR_COMUM,    "GORRO URSO"},
  {CAT_BOUTIQUE_CHAPEU, 11, SIL_4, DET_ESTRELA, C_LILAS,       C_AMARELO_LUZ,  0x69D5, 45, RAR_RARO,     "FONE IDOL"},
  {CAT_BOUTIQUE_CHAPEU, 12, SIL_5, DET_FLOR,    C_ROSA_DOCE,   C_AMARELO_LUZ,  0xC9CF, 40, RAR_RARO,     "CHAP. FLOR"},
  {CAT_BOUTIQUE_CHAPEU, 13, SIL_0, DET_LACO,    C_AMARELO_LUZ, C_OURO,         0xB3C3, 30, RAR_COMUM,    "LACO SOL"},
  {CAT_BOUTIQUE_CHAPEU, 14, SIL_3, DET_ORELHA,  C_MENTA_2,     C_ESPUMA,       0x2C4A, 45, RAR_RARO,     "GORRO SAPO"},
  {CAT_BOUTIQUE_CHAPEU, 15, SIL_5, DET_FLOR,    C_CEU_PASTEL_3,C_AMARELO_LUZ,  0x345B, 55, RAR_ESPECIAL, "COROA FLOR"},

  // --- BOUTIQUE: ROUPA (16 itens: 0=Cachecol, 1=Jardineira, 2=Vestidinho Babado, 3=Suéter c/ Gola, 4=Capinha Mágica) ---
  {CAT_BOUTIQUE_ROUPA,  0, SIL_0, DET_NENHUM,  C_CINZA_VAZ,   C_ESPUMA,       0x8C55,  0, RAR_COMUM,    "SEM ROUPA"},
  {CAT_BOUTIQUE_ROUPA,  1, SIL_1, DET_MORANGO, C_ROSA_CHQ,    C_AMARELO_LUZ,  0xC9CF, 35, RAR_RARO,     "JARDINEIRA"},
  {CAT_BOUTIQUE_ROUPA,  2, SIL_4, DET_ESTRELA, C_ROXO_TELHA,  C_AMARELO_LUZ,  0x69D5, 50, RAR_ESPECIAL, "CAPA MAGICA"},
  {CAT_BOUTIQUE_ROUPA,  3, SIL_0, DET_NENHUM,  C_AGUA_RASA,   C_ESPUMA,       0x345B, 25, RAR_COMUM,    "CACHECOL"},
  {CAT_BOUTIQUE_ROUPA,  4, SIL_2, DET_LACO,    C_ROSA_DOCE,   C_ESPUMA,       0xC9CF, 40, RAR_RARO,     "VEST. DOCE"},
  {CAT_BOUTIQUE_ROUPA,  5, SIL_3, DET_CORACAO, C_MENTA_1,     C_ROSA_CHQ,     0x2C4A, 30, RAR_COMUM,    "SUETER MENTA"},
  {CAT_BOUTIQUE_ROUPA,  6, SIL_1, DET_FLOR,    C_CEU_PASTEL_2,C_AMARELO_LUZ,  0x345B, 35, RAR_COMUM,    "JARD. CEU"},
  {CAT_BOUTIQUE_ROUPA,  7, SIL_2, DET_ESTRELA, C_LAVANDA_2,   C_AMARELO_LUZ,  0x69D5, 55, RAR_ESPECIAL, "VEST. FADA"},
  {CAT_BOUTIQUE_ROUPA,  8, SIL_0, DET_CORACAO, C_ROSA_CHQ,    C_CREME,        0xC9CF, 25, RAR_COMUM,    "CACHEC. ROSA"},
  {CAT_BOUTIQUE_ROUPA,  9, SIL_3, DET_ESTRELA, 0xB55E,        C_AMARELO_LUZ,  0x69D5, 40, RAR_RARO,     "SUETER SONHO"},
  {CAT_BOUTIQUE_ROUPA, 10, SIL_4, DET_CORACAO, C_ROSA_CHQ,    C_UI_DESTAQUE,  0xC9CF, 55, RAR_ESPECIAL, "CAPA CORACAO"},
  {CAT_BOUTIQUE_ROUPA, 11, SIL_1, DET_ORELHA,  C_AREIA,       C_PESSEGO,      0x92A7, 35, RAR_RARO,     "JARD. URSO"},
  {CAT_BOUTIQUE_ROUPA, 12, SIL_2, DET_MORANGO, C_VERMELHO_TEL,C_ESPUMA,       0x81E3, 50, RAR_ESPECIAL, "VEST. MORAN."},
  {CAT_BOUTIQUE_ROUPA, 13, SIL_3, DET_FLOR,    0x9F12,        C_CREME_AMARELO,0x2C4A, 30, RAR_COMUM,    "SUETER MATCH"},
  {CAT_BOUTIQUE_ROUPA, 14, SIL_0, DET_ESTRELA, C_CREME_AMARELO,C_OURO,        0xB3C3, 30, RAR_COMUM,    "CACHEC. MEL"},
  {CAT_BOUTIQUE_ROUPA, 15, SIL_4, DET_FLOR,    C_MENTA_1,     C_AMARELO_LUZ,  0x2C4A, 45, RAR_RARO,     "CAPA JARDIM"}
};

// Leitura segura da Flash (PROGMEM -> RAM)
inline ItemCatalogo lerItemMoveis(uint8_t idx) {
  ItemCatalogo item;
  uint8_t safeIdx = (idx < TOTAL_CATALOGO_MOVEIS) ? idx : 0;
  memcpy_P(&item, &CATALOGO_MOVEIS[safeIdx], sizeof(ItemCatalogo));
  return item;
}

inline ItemCatalogo lerItemBoutique(uint8_t idx) {
  ItemCatalogo item;
  uint8_t safeIdx = (idx < TOTAL_CATALOGO_BOUTIQUE) ? idx : 0;
  memcpy_P(&item, &CATALOGO_BOUTIQUE[safeIdx], sizeof(ItemCatalogo));
  return item;
}

inline bool buscarItemMoveis(uint8_t cat, uint8_t id, ItemCatalogo &out) {
  for (uint8_t i = 0; i < TOTAL_CATALOGO_MOVEIS; i++) {
    if (pgm_read_byte(&CATALOGO_MOVEIS[i].categoria) == cat &&
        pgm_read_byte(&CATALOGO_MOVEIS[i].itemId) == id) {
      memcpy_P(&out, &CATALOGO_MOVEIS[i], sizeof(ItemCatalogo));
      return true;
    }
  }
  return false;
}

inline bool buscarItemBoutique(uint8_t cat, uint8_t id, ItemCatalogo &out) {
  for (uint8_t i = 0; i < TOTAL_CATALOGO_BOUTIQUE; i++) {
    if (pgm_read_byte(&CATALOGO_BOUTIQUE[i].categoria) == cat &&
        pgm_read_byte(&CATALOGO_BOUTIQUE[i].itemId) == id) {
      memcpy_P(&out, &CATALOGO_BOUTIQUE[i], sizeof(ItemCatalogo));
      return true;
    }
  }
  return false;
}

// Helpers de integração com bitmasks uint32_t e equipamento ativo
inline bool itemEhBanho(const ItemCatalogo &it) {
  return (it.categoria >= CAT_BANHO_BASE && it.categoria <= CAT_BANHO_TOALHA);
}

inline bool itemEhBoutique(const ItemCatalogo &it) {
  return (it.categoria >= CAT_BOUTIQUE_BASE && it.categoria <= CAT_BOUTIQUE_ROUPA);
}

// Filtro temporário de apresentação: desativa chapéus, cortina e acessórios de coração
inline bool itemAtivoApresentacao(const ItemCatalogo &it) {
  if (it.categoria == CAT_BOUTIQUE_CHAPEU) return false;
  if (it.categoria == CAT_SALA_JANELA && it.itemId == 1) return false;
  if (it.detalhe == DET_CORACAO) return false;
  if (it.categoria == CAT_SALA_TAPETE && it.silhueta == SIL_2) return false;
  if (it.categoria == CAT_SALA_MESA && it.silhueta == SIL_4) return false;
  return true;
}

inline bool estaItemDesbloqueado(const ItemCatalogo &it) {
  if (it.categoria <= CAT_SALA_MOVEL) {
    return temItemMask(maskMoveis[it.categoria], it.itemId);
  }
  if (it.categoria == CAT_SALA_MESA) {
    return temItemMask(maskMesa, it.itemId);
  }
  if (it.categoria == CAT_SALA_ARMARIO) {
    return temItemMask(maskArmario, it.itemId);
  }
  if (itemEhBanho(it)) {
    return temItemMask(maskBanho[it.categoria - CAT_BANHO_BASE], it.itemId);
  }
  if (itemEhBoutique(it)) {
    return temItemMask(maskLooks[it.categoria - CAT_BOUTIQUE_BASE], it.itemId);
  }
  return false;
}

inline bool estaItemEquipado(const ItemCatalogo &it) {
  if (it.categoria <= CAT_SALA_MOVEL) {
    return (movelEquipado[it.categoria] == (int)it.itemId);
  }
  if (it.categoria == CAT_SALA_MESA) {
    return (mesaEquipado == it.itemId);
  }
  if (it.categoria == CAT_SALA_ARMARIO) {
    return (armarioEquipado == it.itemId);
  }
  if (itemEhBanho(it)) {
    return (banhoEquipado[it.categoria - CAT_BANHO_BASE] == (int)it.itemId);
  }
  if (itemEhBoutique(it)) {
    return (lookEquipado[it.categoria - CAT_BOUTIQUE_BASE] == (int)it.itemId);
  }
  return false;
}

inline void desbloquearItemCatalogo(const ItemCatalogo &it) {
  if (it.categoria <= CAT_SALA_MOVEL) {
    desbloquearItemMask(maskMoveis[it.categoria], it.itemId);
  } else if (it.categoria == CAT_SALA_MESA) {
    desbloquearItemMask(maskMesa, it.itemId);
  } else if (it.categoria == CAT_SALA_ARMARIO) {
    desbloquearItemMask(maskArmario, it.itemId);
  } else if (itemEhBanho(it)) {
    desbloquearItemMask(maskBanho[it.categoria - CAT_BANHO_BASE], it.itemId);
  } else if (itemEhBoutique(it)) {
    desbloquearItemMask(maskLooks[it.categoria - CAT_BOUTIQUE_BASE], it.itemId);
  }
}

inline void equiparItemCatalogo(const ItemCatalogo &it) {
  if (it.categoria <= CAT_SALA_MOVEL) {
    movelEquipado[it.categoria] = (int)it.itemId;
  } else if (it.categoria == CAT_SALA_MESA) {
    mesaEquipado = it.itemId;
  } else if (it.categoria == CAT_SALA_ARMARIO) {
    armarioEquipado = it.itemId;
  } else if (itemEhBanho(it)) {
    banhoEquipado[it.categoria - CAT_BANHO_BASE] = (int)it.itemId;
  } else if (itemEhBoutique(it)) {
    lookEquipado[it.categoria - CAT_BOUTIQUE_BASE] = (int)it.itemId;
  }
}

// =====================================================================
// MOTOR DE LOJA ROTATIVA DETERMINÍSTICA (LCG INTEIRO 32-BIT, SEM FLOAT)
// =====================================================================

static inline uint32_t lcgProximoLoja(uint32_t &rng) {
  rng = (uint32_t)(rng * 1664525UL + 1013904223UL);
  return (rng >> 16);
}

static bool indiceJaSorteado(const uint8_t *lista, uint8_t qtd, uint8_t idx) {
  for (uint8_t i = 0; i < qtd; i++) {
    if (lista[i] == idx) return true;
  }
  return false;
}

static uint8_t sortearDoCatalogoMoveis(uint32_t &rng, const uint8_t *usados, uint8_t qtdUsados, uint8_t grupoFiltro, uint8_t minRaridade, bool exigirPago) {
  uint8_t pool[TOTAL_CATALOGO_MOVEIS];
  uint8_t n = 0;
  for (uint8_t i = 0; i < TOTAL_CATALOGO_MOVEIS; i++) {
    if (indiceJaSorteado(usados, qtdUsados, i)) continue;
    ItemCatalogo it = lerItemMoveis(i);
    if (!itemAtivoApresentacao(it)) continue;
    if (exigirPago && it.preco == 0) continue;
    if (it.raridade < minRaridade) continue;
    if (grupoFiltro == 1 && it.categoria >= CAT_BANHO_BASE) continue;
    if (grupoFiltro == 2 && !itemEhBanho(it)) continue;
    pool[n++] = i;
  }
  if (n > 0) {
    return pool[lcgProximoLoja(rng) % n];
  }
  for (uint8_t i = 0; i < TOTAL_CATALOGO_MOVEIS; i++) {
    if (!indiceJaSorteado(usados, qtdUsados, i) && itemAtivoApresentacao(lerItemMoveis(i))) return i;
  }
  return 0;
}

static uint8_t sortearDoCatalogoBoutique(uint32_t &rng, const uint8_t *usados, uint8_t qtdUsados, int8_t catFiltro, bool exigirPago) {
  uint8_t pool[TOTAL_CATALOGO_BOUTIQUE];
  uint8_t n = 0;
  for (uint8_t i = 0; i < TOTAL_CATALOGO_BOUTIQUE; i++) {
    if (indiceJaSorteado(usados, qtdUsados, i)) continue;
    ItemCatalogo it = lerItemBoutique(i);
    if (!itemAtivoApresentacao(it)) continue;
    if (exigirPago && it.preco == 0) continue;
    if (catFiltro >= 0 && (int8_t)it.categoria != catFiltro) continue;
    pool[n++] = i;
  }
  if (n > 0) {
    return pool[lcgProximoLoja(rng) % n];
  }
  for (uint8_t i = 0; i < TOTAL_CATALOGO_BOUTIQUE; i++) {
    if (!indiceJaSorteado(usados, qtdUsados, i)) {
      ItemCatalogo it = lerItemBoutique(i);
      if (itemAtivoApresentacao(it) && it.itemId > 0) return i;
    }
  }
  for (uint8_t i = 0; i < TOTAL_CATALOGO_BOUTIQUE; i++) {
    if (!indiceJaSorteado(usados, qtdUsados, i) && itemAtivoApresentacao(lerItemBoutique(i))) return i;
  }
  return 0;
}

void sortearVitrineDoDia(uint32_t seed) {
  uint32_t rng = (seed != 0UL) ? seed : 20261126UL;
  lcgProximoLoja(rng);
  lcgProximoLoja(rng);
  lcgProximoLoja(rng);

  // Loja de Móveis (6 slots): 3 Sala + 2 Banheiro + 1 Raro/Especial (sem repetição)
  for (uint8_t i = 0; i < 3; i++) {
    vitrineMoveis[i] = sortearDoCatalogoMoveis(rng, vitrineMoveis, i, 1, RAR_COMUM, true);
  }
  for (uint8_t i = 3; i < 5; i++) {
    vitrineMoveis[i] = sortearDoCatalogoMoveis(rng, vitrineMoveis, i, 2, RAR_COMUM, true);
  }
  vitrineMoveis[5] = sortearDoCatalogoMoveis(rng, vitrineMoveis, 5, 0, RAR_RARO, true);

  // Boutique (4 slots): apenas Roupas ativas (Chapéus e acessórios de coração desativados)
  for (uint8_t i = 0; i < VITRINE_BOUTIQUE_QTD; i++) {
    vitrineBoutique[i] = sortearDoCatalogoBoutique(rng, vitrineBoutique, i, (int8_t)CAT_BOUTIQUE_ROUPA, true);
  }
}

#pragma once

#include <Arduino_GFX_Library.h>
#include <Preferences.h>
#include "tipos.h"

#define CENA_BATISMO ((Cena)4)

#define TFT_BL 3
#define BTN_BOOT 9

// Pinos reservados para futuros botões físicos dedicados
#define PIN_BTN_ESQ    -1
#define PIN_BTN_DIR    -1
#define PIN_BTN_ACAO   -1
#define PIN_BTN_VOLTAR -1
#define PIN_BTN_ABA    -1

// 1. TELA FÍSICA + CANVAS INVISÍVEL (Zero Flicker!)
Arduino_DataBus *bus = new Arduino_ESP32SPI(2 /* DC */, 10 /* CS */, 6 /* SCK */, 7 /* MOSI */, GFX_NOT_DEFINED /* MISO */);
Arduino_GFX *display_fisico = new Arduino_GC9A01(bus, GFX_NOT_DEFINED /* RST */, 2 /* Rotação */, true /* IPS */);
Arduino_Canvas *gfx = new Arduino_Canvas(240, 240, display_fisico);

// --- PALETA RGB565 (ESTÉTICA NINTENDO DS / PRECURE, SEM BORDAS PRETAS) ---
#define C_TRANSP        0x0000
#define C_OUTLINE_ROSA  0xC0B0 // Rosa framboesa escuro (UI / personagem)
#define C_OUTLINE_MAR   0x13B3 // Azul turquesa escuro (ilha / mar)

#define C_MAR_PROFUNDO  0x1B79
#define C_AGUA_RASA     0x4EDF
#define C_ESPUMA        0xFFFF
#define C_NUVEM_AZUL    0xCFBF

#define C_AREIA         0xFF53
#define C_AREIA_SOMBRA  0xE5EB
#define C_GRAMA_VIVA    0x2E8B
#define C_GRAMA_LUZ     0x776E
#define C_CAMINHO       0xF696 // Bege rosado

#define C_UI_FUNDO      0xFE79 // Rosa Precure fundo
#define C_UI_BORDA      0xD1B3 // Rosa Precure borda
#define C_UI_DESTAQUE   0xFF9E // Rosa Precure destaque

// Cores complementares vibrantes
#define C_BRANCO        0xFFFF
#define C_CREME         0xFFDF
#define C_ROSA_CHQ      0xF970
#define C_LILAS         0xDF1B
#define C_ROXO_TELHA    0xA2FC
#define C_LARANJA_TELHA 0xFD20
#define C_AMARELO_LUZ   0xFFE0
#define C_OURO          0xFEA0
#define C_VERMELHO_TEL  0xF1A6
#define C_VERDE_FOL     0x2E8B
#define C_MENTA_1       0x87D7
#define C_MENTA_2       0xCFFA
#define C_AZUL_CEU_2    0x8F7F
#define C_CEU_PASTEL_1  0x9F9F
#define C_CEU_PASTEL_2  0xAFBF
#define C_CEU_PASTEL_3  0xE7FF
#define C_LAVANDA_2     0xEFFD
#define C_ROSA_DOCE     0xFEBD
#define C_CREME_AMARELO 0xFFF3
#define C_MADEIRA_CLARA 0xECA8
#define C_MADEIRA_LINHA 0xC465
#define C_LILAS_PISO    0xE73E
#define C_CINZA_VAZ     0xD6BA
#define C_PESSEGO       0xFCCF
#define C_NOITE_ROXO    0x48F1
#define C_NOITE_UVA     0x61B5
#define C_CHUVA_CEU1    0x9DDF
#define C_CHUVA_CEU2    0xAEBF

// --- ROTAS ADULTAS ---
#define ROTA_NATUREBA   1
#define ROTA_DOCE       2
#define ROTA_REBELDE    3
#define ROTA_MIMADO     4

// --- NOME DO PET (EDITÁVEL NO BATISMO E SALVO NA FLASH) ---
char nomePet[8] = "TAMA";
// --- ESTADOS DE CENA E PROGRESSO ---
Cena cenaAtual = CENA_QUARTO;
bool popupFichaAberto = false;
bool popupArmarioAberto = false;
int fome = 2;
bool dormindo = false;
int passosDormindo = 0;
float distDormindo = 0.0f;
int menuSelecionado = 2;     // 0: Comer (x=35), 1: Armário (x=80), 2: Centro/Ficha (x=120), 3: Dormir (x=165), 4: Sair (x=205)
int localMapa = 0;           // 0: CASA, 1: BOUTIQUE, 2: LOJA DE MOVEIS, 3: RESTAURANTE, 4: ARCADE
int lojaAtual = 1;           // 1: Boutique, 2: Móveis, 3: Restaurante
int itemSelecionadoLoja = 0; // Navegação do carrossel na loja ativa
uint32_t sementeLojaDia = 20261126UL; // AAAAMMDD (pronto para sincronizar via Wi-Fi NTP)
uint8_t vitrineMoveis[6] = {1, 4, 7, 19, 25, 14};
uint8_t vitrineBoutique[4] = {2, 5, 3, 6};
uint8_t abaLoja = 0;         // 0 = VITRINE DO DIA / Comprar, 1 = MEUS ITENS / Equipar
int indiceArmario = 0;       // Navegação dentro do popup Armário

// --- TELA DE NASCIMENTO (OVO) + BATISMO DE NOME ---
const int ANIM_ECLOSAO_FRAMES = 110; // ~5.5 segundos a 20fps (4 fases ritmadas)
int batismoFase = 0;      // 0: Ovo, 1: Rachando + Bebê, 2: Batismo de Nome
int batismoAnimTimer = 0; // Timer da animação de eclosão
int batismoCursor = 0;    // 0..25 ('A'..'Z'), 26 ('<'), 27 ('OK')
char batismoBuffer[8] = "";
int batismoLen = 0;

// --- MOTOR DE PERSONAGEM 2.5D (ROTAÇÃO + SQUASH & STRETCH + FÍSICA) ---
float petX = 120.0f;
float petY = 176.0f;
float petYaw = 0.0f;         // -1.0 (esquerda) .. 0.0 (frente) .. +1.0 (direita)
float petYawAlvo = 0.0f;
float animBounce = 0.0f;
float petDestinoX = 120.0f;
bool petAndando = false;
float cameraCasaX = 0.0f;    // -240.0 (Banheiro) .. 0.0 (Quarto)
const int estacoesQuartoX[5] = {35, 80, 120, 165, 205};
const float banheiraX = -120.0f;
const int ANIM_BANHO_DURACAO = 52; // ~2.6s (52 frames x 50ms)

// --- ILHA 2.5D ("ROLLING WORLD") ---
float petIlhaX = 110.0f;
float petIlhaDestinoX = 110.0f;
bool petIlhaAndando = false;
float cameraX = -10.0f;
const int locaisIlhaX[5] = {110, 250, 390, 530, 670};

// --- AMIGO VISITANTE (NPC) & CONCHINHA PEROLADA NA ILHA ---
bool npcAtivo = true;
int npcEspecie = 1;
int npcChapeu = 0;
int npcRoupa = 0;
float npcX = 290.0f;
float npcDir = 1.0f;
float npcYaw = 0.0f;
float npcMinX = 220.0f;
float npcMaxX = 430.0f;
bool npcJaPresenteou = false;
float animNpcTimer = 0.0f;
bool npcPresenteEntregueAnim = false;
bool conchaAtiva = true;
float conchaX = 165.0f;
float animConchaTimer = 0.0f;
float animConchaBurstX = 165.0f;
int ilhaAlvoTipo = 0; // 0=predio, 1=npc, 2=concha

// --- BALÃO ANIMADO COM MOLA ---
int ultimoBalaoId = -1;
float balaoMolaT = 1.0f;

// --- TRANSIÇÃO IRIS WIPE (12 FRAMES) ---
bool transicaoAtiva = false;
int transicaoFrame = 0;
TipoTransicao transicaoTipo = TRANS_NENHUMA;
Cena transicaoCenaAlvo = CENA_QUARTO;
int transicaoLojaAlvo = 1;

// --- ESTADO DO ARCADE & MINIGAMES ---
int arcadeModo = 0;   // 0 = SELETOR, 1 = CHUVA_DE_ESTRELAS, 2 = PALCO_IDOL
int arcadeCursor = 0; // 0 = ESTRELAS, 1 = DANCA, 2 = VOLTAR

struct NotaRitmo {
  bool ativa;
  float x;
  int tipo; // 0: Nota Musical, 1: Coração, 2: Estrela
  bool acertou;
};

int comboRitmo = 0;
int maxComboRitmo = 0;
float ritSpawnTimer = 0.0f;
int ritPatternIdx = 0;
float velRitmo = 88.0f;
int alvoFlashTimer = 0;
uint16_t alvoFlashCor = C_AMARELO_LUZ;
int feedbackRitmoTimer = 0;
const char *feedbackRitmoTexto = "";
uint16_t feedbackRitmoCor = C_AMARELO_LUZ;
int dancaRitmoTimer = 0;
int dancaRitmoNivel = 0;
int dancaLado = 1;
float ritPartX[8];
float ritPartY[8];
float ritPartVx[8];
float ritPartVy[8];
int ritPartVida[8];
int ritPartTipo[8];
uint16_t ritPartCor[8];
NotaRitmo notasRitmo[6];

// --- OVERRIDES DE ESCALA E POSE DE DANÇA (USADOS APENAS NO PALCO IDOL) ---
float petEscalaExtra = 1.0f;
int dancaPose = 0;       // 0=normal, 1=esq+pisca, 2=dir+pisca, 3=V+estrela, 4=giro360, 5=tropeço
int palcoPose = 0;       // Pose ativa no Palco Idol (copiada para dancaPose só no render)
float dancaPoseTimer = 0.0f;
int passoCoreo = 0;

// --- CHUVA DE CONFETES (COMBO 20+) ---
float confX[24];
float confY[24];
float confVelY[24];
float confFase[24];
uint16_t confCor[24];
bool confAtivo[24];

// --- ESTADO DO MINIGAME "CHUVA DE ESTRELAS" ---
int petMiniX = 120;
int petMiniDir = 1;
float petMiniYaw = 0.0f;
int pontosMini = 0;
int tempoRestanteMini = 25;
unsigned long minigameInicioMs = 0;
bool minigameFinalizado = false;
int moedasGanhasMini = 0;
int animDanoMini = 0;
int animPontoMini = 0;
int ultimoPontoMini = 0;
ObjetoChuva objetosChuva[4];

int animCarinho = 0;
bool cutsceneComidaAtiva = false;
int reacaoComidaTipo = 0; // 0=nenhuma, 1=NORMAL, 2=AMOU, 3=ECA
int comidaCutsceneId = 0;
float tempoCutsceneComida = 0.0f;
int comerExpr = 0; // 0=desligado, 1=mastigando, 2=suspense, 3=radiante/amou, 4=desgosto/eca
// Mantidos apenas para compatibilidade com save.h:
float reacaoComidaTimer = 0.0f;
int comidaReacaoId = 0;
int animMoeda = 0;
int animFelizLoja = 0;
int animMsgLoja = 0;
int animLevelUp = 0;
int animBanhoTimer = 0;
int animBrilhoBanho = 0;
int animLimpaCocoTimer = 0;
int animLimpaCocoX = 0;
int animLimpaCocoY = 0;
int ultimaMoedaGanha = 15;
float tempoAnim = 0.0f;
float estrelaCadT = 0.0f;
float nuvemMapaX[5] = {45.0f, 135.0f, 225.0f, 305.0f, 88.0f};
const float nuvemMapaVel[5] = {4.5f, 3.2f, 5.4f, 3.8f, 4.8f};
float passaroX[3] = {15.0f, 110.0f, 195.0f};
const float passaroVel[3] = {18.0f, 24.0f, 15.0f};
float gotaX[16];
float gotaY[16];
float gotaVel[16];
float winGotaX[10] = {7.0f, 43.0f, 19.0f, 51.0f, 11.0f, 35.0f, 25.0f, 47.0f, 15.0f, 39.0f};
float winGotaY[10] = {19.0f, 31.0f, 41.0f, 23.0f, 35.0f, 18.0f, 45.0f, 29.0f, 25.0f, 39.0f};
const float winGotaVel[10] = {24.0f, 32.0f, 26.0f, 34.0f, 28.0f, 30.0f, 25.0f, 33.0f, 27.0f, 31.0f};
const char *msgLoja = "";

// --- PRIVADA & COCOZINHOS NO BANHEIRO (ESTILO POU) ---
int qtdCocos = 0;
bool cocoSlot[3] = {false, false, false};
const int cocosPosX[3] = {-162, -74, -46};
const int cocosPosY[3] = {176, 176, 166};
const unsigned long INTERVALO_COCO = 180000UL;
unsigned long timerCoco = 0;
int tempoCom3Cocos = 0;

// --- CICLO DE HORÁRIO E CLIMA (0=DIA, 1=POR_DO_SOL, 2=NOITE, 3=CHUVA) ---
int climaAtual = 0;
const unsigned long INTERVALO_CLIMA = 120000UL;
unsigned long timerClima = 0;

// --- EVENTOS DE CUIDADO NO QUARTO (SUJEIRA + BANHO + CARINHO) ---
bool sujeiraAtiva = false;
float sujeiraX = 148.0f;
unsigned long timerSujeira = 0;
int tempoComSujeira = 0;
bool pedindoCarinho = false;
unsigned long timerCarinho = 0;
unsigned long timerFome = 0;
unsigned long timerSono = 0;
bool querendoDormir = false;
float tempoParadoPet = 0.0f;
unsigned long ultimoTickEventos = 0;
bool petCaminhandoCasa = false;
bool petCaminhandoIlha = false;

// --- DADOS DE EVOLUÇÃO E NASCIMENTO ---
int especiePet = 0; // 0=FOCA, 1=GATO, 2=AXOLOTE, 3=COELHO, 4=SAPO
int nivel = 1;
int xp = 0;
int xpMax = 100;
int pontosDoces = 0;
int pontosNatureba = 0;
int errosCuidado = 0;
int estagio = 0; // 0=Bebê (Nv 1-2), 1=Criança (Nv 3-4), 2=Adulto (Nv 5+)
int rotaAdulto = ROTA_MIMADO;

// --- SISTEMA DE MOEDAS E ESTOQUE DE COMIDA ---
int moedas = 100;
int comidaAtual = 0;    // 0..19 (0=Morango grátis fallback quando estoque zera)
int qtdComidaAtual = 0;
int comidaFavorita = 2;
int comidaOdiada = 19;
bool descobriuFavorita = false;
bool descobriuOdiada = false;

// --- DEFINIÇÃO OFICIAL: INVENTÁRIO BITMASK (32 ITENS/CATEGORIA) ---
inline bool temItemMask(uint32_t mask, int id) {
  return (id >= 0 && id < 32) ? ((mask & (1UL << id)) != 0) : false;
}
inline void desbloquearItemMask(uint32_t &mask, int id) {
  if (id >= 0 && id < 32) mask |= (1UL << id);
}

// --- DEFINIÇÃO OFICIAL: MÓVEIS DO QUARTO (6 CATEGORIAS x 3 ITENS) ---
// Cat 0: Parede, Cat 1: Chão, Cat 2: Tapete, Cat 3: Janela, Cat 4: Cama Direita, Cat 5: Móvel Esquerda
int movelEquipado[6] = {0, 0, 0, 0, 0, 0};
uint32_t maskMoveis[6] = {1UL, 1UL, 1UL, 1UL, 1UL, 1UL};
const int PRECO_MOVEL = 25;

// --- DEFINIÇÃO OFICIAL: BANHEIRO EDITÁVEL (8 SLOTS x ATÉ 32 ITENS) ---
// 0:Banheira(5), 1:Azulejo(5), 2:Espelho(4), 3:Decor(4), 4:Piso(5), 5:Vaso(4), 6:Pia(4), 7:Toalha(4)
int banhoEquipado[8] = {0, 0, 0, 0, 0, 0, 0, 0};
uint32_t maskBanho[8] = {1UL, 1UL, 1UL, 1UL, 1UL, 1UL, 1UL, 1UL};
const int BANHO_QTD[8] = {5, 5, 4, 4, 5, 4, 4, 4};
const char *NOMES_BANHO[8][5] = {
  {"CLASSICA", "CONCHA", "OFURO", "NUVEM", "PRINCESA"},
  {"MENTA", "ROSA DOCE", "PISCINA", "LAVANDA", "CREME RETRO"},
  {"REDONDO", "CORACAO", "GATINHO", "REAL", ""},
  {"FRASCOS", "BOLHAS", "BOTANICO", "PATINHOS", ""},
  {"MENTA", "ROSA", "PISCINA", "MADEIRA", "LAVANDA"},
  {"CLASSICO", "NUVEM", "GATINHO", "REAL", ""},
  {"CLASSICA", "ROSA DOCE", "OFURO", "PRINCESA", ""},
  {"BRANCA", "ROSA LACO", "LISTRADA", "PATINHO", ""}
};
const int PRECOS_BANHO[8][5] = {
  {0, 35, 45, 55, 75},
  {0, 25, 30, 35, 40},
  {0, 30, 45, 65, 0},
  {0, 35, 45, 55, 0},
  {0, 20, 25, 35, 30},
  {0, 35, 50, 65, 0},
  {0, 35, 45, 65, 0},
  {0, 20, 25, 35, 0}
};

// --- DEFINIÇÃO OFICIAL: ROUPAS / BOUTIQUE (2 CATEGORIAS x 4 ITENS) ---
// Cat 0: Chapéu (0=Nenhum, 1=Laço Rosa, 2=Coroa Real, 3=Headphone)
// Cat 1: Roupa  (0=Nenhuma, 1=Jardineira Morango, 2=Capa Mágica, 3=Cachecol Fofo)
int lookEquipado[2] = {0, 0};
uint32_t maskLooks[2] = {3UL, 1UL};
const int PRECOS_LOOKS[2][4] = {
  {0, 0, 50, 40},
  {0, 35, 45, 25}
};

// --- MODO DEBUG / SHOWCASE COM BACKUP ---
bool modoDebug = false;
int debugIndice = 0; // 0..5
int bkp_nivel = 1;
int bkp_xp = 0;
int bkp_estagio = 0;
int bkp_rota = ROTA_MIMADO;
int bkp_moedas = 100;
int bkp_comidaAtual = 0;
int bkp_qtdComidaAtual = 0;
int bkp_lookEquipado[2] = {1, 0};
uint32_t bkp_maskLooks[2] = {3UL, 1UL};
int bkp_movelEquipado[6] = {0, 0, 0, 0, 0, 0};
uint32_t bkp_maskMoveis[6] = {1UL, 1UL, 1UL, 1UL, 1UL, 1UL};
int bkp_banhoEquipado[8] = {0, 0, 0, 0, 0, 0, 0, 0};
uint32_t bkp_maskBanho[8] = {1UL, 1UL, 1UL, 1UL, 1UL, 1UL, 1UL, 1UL};

// --- BANCO DE DADOS OFICIAL DE NOMES E PREÇOS ---
const char *CATS_LOOKS[2] = {"CHAPEU", "ROUPA"};
const char *NOMES_LOOKS[2][4] = {
  {"SEM CHAPEU", "LACO ROSA", "COROA REAL", "HEADPHONE"},
  {"SEM ROUPA", "JARDINEIRA", "CAPA MAGICA", "CACHECOL"}
};

const char *NOMES_COMIDAS[20] = {
  "MORANGO", "ONIGIRI", "PUDIM", "PARFAIT", "LAMEN",
  "CURRY", "SUSHI", "BURGER", "BATATA", "PIZZA",
  "BOLO", "WAFFLE", "TORTA", "MUFFIN", "PIRULITO",
  "CAFE", "TACO", "OVO FRITO", "ESPAGUETE", "SOPA"
};
const int PRECOS_COMIDAS[20] = {
  10, 12, 16, 26, 28,
  30, 34, 24, 15, 25,
  22, 24, 32, 18, 14,
  15, 26, 16, 36, 45
};

const char *CATS_MOVEIS[6] = {"PAREDE", "CHAO", "TAPETE", "JANELA", "CAMA DIR.", "MOVEL ESQ."};
const char *NOMES_MOVEIS[6][3] = {
  {"LISTRAS ROSA", "POA AMARELO", "TIJOLO LAV."},
  {"LILAS LISO", "MADEIRA", "XADREZ ROSA"},
  {"TAPETE OVAL", "TAP. CORACAO", "TAP. NUVEM"},
  {"JAN. SIMPLES", "CORTINA LACO", "FLOREIRA"},
  {"VAZIO", "CAMINHA ROSA", "SOFA REAL"},
  {"VAZIO", "AQUARIO", "ESTANTE"}
};

float anguloRespiracao = 0;

// --- CONTROLE DE 1 BOTÃO (PINO 9 BOOT) ---
bool ultimoEstadoBruto = false;
bool estadoBotaoEstavel = false;
unsigned long ultimoDebounce = 0;
unsigned long tempoPressionou = 0;
bool acaoJaExecutadaNoHold = false;

// Estágio 0: Bebê (escala 3 = 48x48)
const uint8_t pet_bebe[16][16] = {
  {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
  {0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0},
  {0,0,0,1,2,4,1,1,1,1,2,2,1,0,0,0},
  {0,0,1,2,4,2,2,2,2,2,2,2,2,1,0,0},
  {0,1,2,2,2,2,2,2,2,2,2,2,2,2,1,0},
  {0,1,2,2,2,2,2,2,2,2,2,2,2,2,1,0},
  {1,2,2,1,1,2,2,2,2,2,1,1,2,2,2,1},
  {1,2,2,1,2,2,2,2,2,2,1,2,2,2,2,1},
  {1,2,3,3,2,2,2,1,1,2,2,2,3,3,2,1},
  {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
  {0,1,2,2,2,2,2,2,2,2,2,2,2,2,1,0},
  {0,1,2,2,2,2,2,2,2,2,2,2,2,2,1,0},
  {0,0,1,2,2,2,2,2,2,2,2,2,2,1,0,0},
  {0,0,0,1,1,2,2,1,1,2,2,1,1,0,0,0},
  {0,0,0,0,0,1,1,0,0,1,1,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

// Estágio 1 e 2 base: Criança / Adulto (escala 4 = 64x64)
const uint8_t pet_sprite[16][16] = {
  {0,0,0,1,1,1,0,0,0,0,1,1,1,0,0,0},
  {0,0,1,2,4,4,1,0,0,1,2,2,2,1,0,0},
  {0,0,1,4,4,4,4,1,1,2,2,3,2,1,0,0},
  {0,1,2,4,1,4,2,2,2,2,2,2,2,2,1,0},
  {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
  {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
  {1,2,2,1,1,2,2,2,2,2,1,1,2,2,2,1},
  {1,2,2,1,2,2,2,2,2,2,1,2,2,2,2,1},
  {1,2,3,3,2,2,2,1,1,2,2,2,3,3,2,1},
  {1,2,2,2,2,2,2,2,2,2,2,2,2,2,2,1},
  {0,1,1,2,2,2,2,2,2,2,2,2,2,1,1,0},
  {0,0,1,2,1,2,2,2,2,2,2,1,2,1,0,0},
  {0,0,1,2,2,2,2,2,2,2,2,2,2,1,0,0},
  {0,0,0,1,2,2,1,1,1,1,2,2,1,0,0,0},
  {0,0,0,0,1,1,0,0,0,0,1,1,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

const uint8_t icone_coracao[8][8] = {
  {0,1,1,0,0,1,1,0},
  {1,4,4,1,1,4,4,1},
  {1,4,2,4,4,4,4,1},
  {1,4,4,4,4,4,4,1},
  {0,1,4,4,4,4,1,0},
  {0,0,1,4,4,1,0,0},
  {0,0,0,1,1,0,0,0},
  {0,0,0,0,0,0,0,0}
};

const uint8_t icone_morango[8][8] = {
  {0,0,1,5,5,1,0,0},
  {0,1,5,5,5,5,1,0},
  {1,4,4,4,4,4,4,1},
  {1,4,2,4,4,2,4,1},
  {1,4,4,4,4,4,4,1},
  {0,1,4,2,4,4,1,0},
  {0,0,1,4,4,1,0,0},
  {0,0,0,1,1,0,0,0}
};

const uint8_t icone_estrela[8][8] = {
  {0,0,0,1,1,0,0,0},
  {0,0,1,6,6,1,0,0},
  {1,1,6,8,6,6,1,1},
  {1,6,8,6,6,6,6,1},
  {0,1,6,6,6,7,1,0},
  {0,1,6,7,7,6,1,0},
  {1,7,6,1,1,6,7,1},
  {1,1,0,0,0,0,1,1}
};

uint16_t pegarCor(uint8_t codigo) {
  switch (codigo) {
    case 1: return C_OUTLINE_ROSA;
    case 2: return C_CREME;
    case 3: return C_UI_FUNDO;
    case 4: return C_ROSA_CHQ;
    case 5: return C_VERDE_FOL;
    case 6: return C_AMARELO_LUZ;
    case 7: return C_OURO;
    case 8: return C_ESPUMA;
    default: return C_TRANSP;
  }
}

uint16_t pegarCorPet(uint8_t codigo) {
  return pegarCor(codigo);
}

inline uint16_t blendFast565(uint16_t bg, uint16_t fg, uint8_t a) {
  if (a == 0) return bg;
  if (a == 255) return fg;
  int ia = (int)a + 1;
  int inv = 256 - ia;
  int r1 = (bg >> 11) & 0x1F, g1 = (bg >> 5) & 0x3F, b1 = bg & 0x1F;
  int r2 = (fg >> 11) & 0x1F, g2 = (fg >> 5) & 0x3F, b2 = fg & 0x1F;
  uint16_t r = (uint16_t)((r1 * inv + r2 * ia + 128) >> 8);
  uint16_t g = (uint16_t)((g1 * inv + g2 * ia + 128) >> 8);
  uint16_t b = (uint16_t)((b1 * inv + b2 * ia + 128) >> 8);
  return (r << 11) | (g << 5) | b;
}

uint16_t lerpColor565(uint16_t c1, uint16_t c2, float t) {
  if (t <= 0.0f) return c1;
  if (t >= 1.0f) return c2;
  int a = (int)(t * 256.0f);
  if (a <= 0) return c1;
  if (a >= 256) return c2;
  int inv = 256 - a;
  int r1 = (c1 >> 11) & 0x1F, g1 = (c1 >> 5) & 0x3F, b1 = c1 & 0x1F;
  int r2 = (c2 >> 11) & 0x1F, g2 = (c2 >> 5) & 0x3F, b2 = c2 & 0x1F;
  uint16_t r = (uint16_t)((r1 * inv + r2 * a + 128) >> 8);
  uint16_t g = (uint16_t)((g1 * inv + g2 * a + 128) >> 8);
  uint16_t b = (uint16_t)((b1 * inv + b2 * a + 128) >> 8);
  return (r << 11) | (g << 5) | b;
}

uint16_t blendColor565(uint16_t bg, uint16_t fg, float alpha) {
  return lerpColor565(bg, fg, alpha);
}

uint16_t obterCorCeuClima(int clima, float t) {
  uint16_t cTop, cMid, cHor;
  if (clima == 0) { // DIA: azul céu vivo -> piscina suave -> branco-ciano luminoso
    cTop = 0x2D9F; cMid = 0x6EBF; cHor = 0xCFFD;
  } else if (clima == 1) { // PÔR DO SOL: roxo-rosa suave -> pêssego/coral -> amarelo-ouro cremoso
    cTop = 0xB398; cMid = 0xFB8E; cHor = 0xFF72;
  } else if (clima == 2) { // NOITE: azul-índigo profundo -> roxo-violeta -> azul-petróleo escuro
    cTop = 0x10C8; cMid = 0x4151; cHor = 0x1330;
  } else { // CHUVA: azul-lavanda acinzentado -> azul-névoa claro -> cinza-azulado pastel
    cTop = 0x7BF6; cMid = 0x9DDF; cHor = 0xB67D;
  }
  if (t <= 0.5f) return lerpColor565(cTop, cMid, t * 2.0f);
  return lerpColor565(cMid, cHor, (t - 0.5f) * 2.0f);
}

// 0=NATUREBA, 1=IDOL, 2=REBELDE, 3=MIMADO, ou -1 antes da fase Adulta
int obterPersonalidadeAtiva() {
  if (estagio < 2) return -1;
  switch (rotaAdulto) {
    case ROTA_NATUREBA: return 0;
    case ROTA_DOCE:     return 1;
    case ROTA_REBELDE:  return 2;
    case ROTA_MIMADO:   return 3;
    default:            return -1;
  }
}

void atualizarEstagioERota() {
  if (nivel <= 2) {
    estagio = 0;
  } else if (nivel <= 4) {
    estagio = 1;
  } else {
    estagio = 2;
  }

  if (errosCuidado >= 3) {
    rotaAdulto = ROTA_REBELDE;
  } else if (pontosNatureba > pontosDoces) {
    rotaAdulto = ROTA_NATUREBA;
  } else if (pontosDoces > pontosNatureba) {
    rotaAdulto = ROTA_DOCE;
  } else {
    rotaAdulto = ROTA_MIMADO;
  }
}

void inicializarGotasChuva() {
  static const uint8_t initX[16] = {17, 193, 61, 149, 29, 221, 103, 173, 43, 131, 83, 211, 7, 163, 119, 233};
  static const uint8_t initY[16] = {12, 173, 91, 211, 139, 63, 187, 113, 227, 79, 157, 41, 199, 127, 53, 167};
  static const uint8_t initVel[16] = {96, 118, 104, 132, 112, 98, 128, 116, 100, 120, 134, 94, 110, 126, 106, 122};
  for (int i = 0; i < 16; i++) {
    gotaX[i] = (float)initX[i];
    gotaY[i] = (float)initY[i];
    gotaVel[i] = (float)initVel[i];
  }
}

const char* obterNomeEspecie(int esp) {
  switch (esp) {
    case 0: return "FOCA";
    case 1: return "GATO";
    case 2: return "AXOLOTE";
    case 3: return "COELHO";
    case 4: return "SAPO";
    default: return "FOCA";
  }
}

void printCentralizado(int boxX, int boxW, int y, int textSize, uint16_t cor, const char *txt) {
  int textW = (int)strlen(txt) * 6 * textSize;
  int tx = boxX + (boxW - textW) / 2;
  gfx->setTextColor(cor);
  gfx->setTextSize(textSize);
  gfx->setCursor(tx, y);
  gfx->print(txt);
}

void desenharSprite8x8(const uint8_t sprite[8][8], int x, int y, int escala, bool cinza = false) {
  for (int l = 0; l < 8; l++) {
    for (int c = 0; c < 8; c++) {
      uint8_t cor = sprite[l][c];
      if (cor != 0) {
        uint16_t corFinal = pegarCor(cor);
        if (cinza && cor == 4) corFinal = C_CINZA_VAZ;
        gfx->fillRect(x + (c * escala), y + (l * escala), escala, escala, corFinal);
      }
    }
  }
}

void desenharMolduraCircular() {
  gfx->drawCircle(120, 120, 119, C_OUTLINE_ROSA);
  gfx->drawCircle(120, 120, 118, C_UI_BORDA);
  gfx->drawCircle(120, 120, 117, C_UI_DESTAQUE);
}

void desenharMoedaIcone(int cx, int cy, int r) {
  gfx->fillCircle(cx, cy, r, C_OUTLINE_ROSA);
  gfx->fillCircle(cx, cy, r - 1, C_OURO);
  gfx->fillCircle(cx - 1, cy - 1, r - 3, C_AMARELO_LUZ);
  gfx->drawLine(cx, cy - (r / 2), cx, cy + (r / 2), C_BRANCO);
  gfx->drawLine(cx - (r / 2), cy, cx + (r / 2), cy, C_BRANCO);
}

void desenharBlocoPx(int x, int y, int tam, uint16_t cor) {
  for (int dy = 0; dy < tam; dy++) {
    for (int dx = 0; dx < tam; dx++) {
      gfx->drawPixel(x + dx, y + dy, cor);
    }
  }
}


void sortearEventosIlha() {
  npcAtivo = true;
  npcEspecie = (especiePet + 1 + (int)random(0, 4)) % 5;
  npcChapeu = (int)random(0, 4);
  npcRoupa = (int)random(0, 4);
  npcX = (float)random((int)npcMinX + 20, (int)npcMaxX - 20);
  npcDir = (random(0, 2) == 0) ? -1.0f : 1.0f;
  npcYaw = npcDir * 0.70f;
  npcJaPresenteou = false;
  animNpcTimer = 0.0f;
  npcPresenteEntregueAnim = false;

  static const int trechosConcha[4][2] = {{148, 210}, {290, 350}, {430, 495}, {565, 630}};
  float melhorConcha = 165.0f;
  for (int t = 0; t < 8; t++) {
    int faixa = (int)random(0, 4);
    float cand = (float)random(trechosConcha[faixa][0], trechosConcha[faixa][1]);
    melhorConcha = cand;
    if (fabs(cand - npcX) >= 58.0f) break;
  }
  if (fabs(melhorConcha - npcX) < 52.0f) {
    melhorConcha = (npcX < 325.0f) ? 475.0f : 165.0f;
  }
  conchaX = melhorConcha;
  conchaAtiva = true;
  animConchaTimer = 0.0f;
  animConchaBurstX = conchaX;
}

void sortearGostosComida() {
  comidaFavorita = (int)random(0, 20);
  do {
    comidaOdiada = (int)random(0, 20);
  } while (comidaOdiada == comidaFavorita);
  descobriuFavorita = false;
  descobriuOdiada = false;
}

// --- PROTOTIPOS CROSS-MODULO ---
void salvarProgresso();
bool carregarProgresso();
void resetarSaveEReabrirBatismo();
void resetarSave();
void ganharXP(int qtd);
const char* obterTextoTendencia();
void aplicarEstadoDebug(int idx);
void alternarModoDebug();
void desenharSaldoMoedas(int x, int y);
void desenharSpriteComida(int id, int x, int y, int escala);
void desenharComidaPreview(int cx, int cy, int tipo);
void desenharMiniComidaBotao(int cx, int cy, int tipoComida);
void desenharPratoComidaAnimacao(int cx, int cy, int tipoComida);
void desenharPopupFicha();
void desenharPopupArmario();
void iniciarTransicao(TipoTransicao tipo, Cena cenaAlvo = CENA_QUARTO, int lojaAlvo = 1);
void iniciarMinigame();
void iniciarChuvaDeEstrelas();
void iniciarPalcoIdol();
void julgarBatidaPalcoIdol();
void executarAcaoMenu();
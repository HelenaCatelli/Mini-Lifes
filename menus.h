#pragma once

const char* obterTextoTendencia() {
  if (estagio < 2 && !modoDebug && errosCuidado < 3 && pontosDoces == pontosNatureba) {
    return "CURIOSO";
  }
  switch (rotaAdulto) {
    case ROTA_NATUREBA: return "NATUREBA";
    case ROTA_DOCE:     return "DOCE IDOL";
    case ROTA_REBELDE:  return "REBELDE";
    case ROTA_MIMADO:   return "MIMADO";
    default:            return "CURIOSO";
  }
}

void aplicarEstadoDebug(int idx) {
  switch (idx) {
    case 0: nivel = 1; estagio = 0; rotaAdulto = ROTA_MIMADO; break;
    case 1: nivel = 3; estagio = 1; rotaAdulto = ROTA_MIMADO; break;
    case 2: nivel = 5; estagio = 2; rotaAdulto = ROTA_NATUREBA; break;
    case 3: nivel = 5; estagio = 2; rotaAdulto = ROTA_DOCE; break;
    case 4: nivel = 5; estagio = 2; rotaAdulto = ROTA_REBELDE; break;
    case 5: nivel = 5; estagio = 2; rotaAdulto = ROTA_MIMADO; break;
  }
}

static uint8_t bkp_mesaEquipado = 0;
static uint32_t bkp_maskMesa = 1UL;
static uint8_t bkp_armarioEquipado = 0;
static uint32_t bkp_maskArmario = 1UL;

void alternarModoDebug() {
  modoDebug = !modoDebug;
  if (modoDebug) {
    bkp_nivel = nivel;
    bkp_xp = xp;
    bkp_estagio = estagio;
    bkp_rota = rotaAdulto;
    bkp_moedas = moedas;
    bkp_comidaAtual = comidaAtual;
    bkp_qtdComidaAtual = qtdComidaAtual;
    for (int i = 0; i < 2; i++) {
      bkp_lookEquipado[i] = lookEquipado[i];
      bkp_maskLooks[i] = maskLooks[i];
      maskLooks[i] = 0xFFFFUL;
    }
    for (int c = 0; c < 6; c++) {
      bkp_movelEquipado[c] = movelEquipado[c];
      bkp_maskMoveis[c] = maskMoveis[c];
      maskMoveis[c] = (c == 2 || c == 4) ? 0xFFFFFUL : 0x07UL;
    }
    bkp_mesaEquipado = mesaEquipado;
    bkp_maskMesa = maskMesa;
    maskMesa = 0xFFFFFUL;
    bkp_armarioEquipado = armarioEquipado;
    bkp_maskArmario = maskArmario;
    maskArmario = 0xFFFFFUL;
    for (int b = 0; b < 8; b++) {
      bkp_banhoEquipado[b] = banhoEquipado[b];
      bkp_maskBanho[b] = maskBanho[b];
      maskBanho[b] = (1UL << BANHO_QTD[b]) - 1UL;
    }
    moedas = 999;
    debugIndice = 0;
    aplicarEstadoDebug(debugIndice);
  } else {
    nivel = bkp_nivel;
    xp = bkp_xp;
    estagio = bkp_estagio;
    rotaAdulto = bkp_rota;
    moedas = bkp_moedas;
    comidaAtual = bkp_comidaAtual;
    qtdComidaAtual = bkp_qtdComidaAtual;
    for (int i = 0; i < 2; i++) {
      lookEquipado[i] = bkp_lookEquipado[i];
      maskLooks[i] = bkp_maskLooks[i];
    }
    for (int c = 0; c < 6; c++) {
      movelEquipado[c] = bkp_movelEquipado[c];
      maskMoveis[c] = bkp_maskMoveis[c];
    }
    mesaEquipado = bkp_mesaEquipado;
    maskMesa = bkp_maskMesa;
    armarioEquipado = bkp_armarioEquipado;
    maskArmario = bkp_maskArmario;
    for (int b = 0; b < 8; b++) {
      banhoEquipado[b] = bkp_banhoEquipado[b];
      maskBanho[b] = bkp_maskBanho[b];
    }
  }
}


void desenharSaldoMoedas(int x, int y) {
  char buf[12];
  snprintf(buf, sizeof(buf), "%d", moedas);
  int len = strlen(buf);
  int larguraPill = 20 + (len * 6) + 6;

  gfx->fillRoundRect(x, y, larguraPill, 15, 6, C_OUTLINE_ROSA);
  gfx->fillRoundRect(x + 1, y + 1, larguraPill - 2, 13, 5, C_CREME);
  desenharMoedaIcone(x + 8, y + 7, 5);

  gfx->setTextColor(C_OUTLINE_ROSA);
  gfx->setTextSize(1);
  gfx->setCursor(x + 16, y + 4);
  gfx->print(buf);
}

// =====================================================================
// FUNÇÕES UNIFICADAS DE DESENHO (CHAMADAS IGUAIS NO QUARTO E NA LOJA!)
// =====================================================================


void desenharComidaPreview(int cx, int cy, int tipo) {
  desenharSpriteComida(constrain(tipo, 0, TOTAL_COMIDAS - 1), cx - 16, cy - 16, 2);
}

void desenharMiniComidaBotao(int cx, int cy, int tipoComida) {
  desenharSpriteComida(constrain(tipoComida, 0, TOTAL_COMIDAS - 1), cx - 8, cy - 8, 1);
}

void desenharPratoComidaAnimacao(int cx, int cy, int tipoComida) {
  gfx->fillEllipse(cx, cy + 16, 22, 6, C_OUTLINE_ROSA);
  gfx->fillEllipse(cx, cy + 16, 20, 4, C_ESPUMA);
  desenharSpriteComida(constrain(tipoComida, 0, TOTAL_COMIDAS - 1), cx - 16, cy - 16, 2);
}

// =====================================================================
// MOLDURA PASTEL PEROLADA + RENDA + MINI ICONES PIXEL ART (LEVE ESP32-C3)
// =====================================================================

static inline uint16_t lerpInt565(uint16_t c1, uint16_t c2, int num, int den) {
  if (num <= 0 || den <= 0) return c1;
  if (num >= den) return c2;
  int r1 = (c1 >> 11) & 0x1F, g1 = (c1 >> 5) & 0x3F, b1 = c1 & 0x1F;
  int r2 = (c2 >> 11) & 0x1F, g2 = (c2 >> 5) & 0x3F, b2 = c2 & 0x1F;
  int r = r1 + ((r2 - r1) * num) / den;
  int g = g1 + ((g2 - g1) * num) / den;
  int b = b1 + ((b2 - b1) * num) / den;
  return (uint16_t)((r << 11) | (g << 5) | b);
}

void desenharRendinhaFruFru(int xIni, int xFim, int yFita, int hFita, uint16_t cFita, uint16_t cArcoBorda, uint16_t cRenda, int lacoX, int lacoY, uint16_t cLaco, uint16_t cLacoLuz, uint16_t cLacoSombra, uint16_t cLacoBorda) {
  int wFita = xFim - xIni;
  if (hFita > 0 && wFita > 0) {
    gfx->fillRect(xIni, yFita, wFita, hFita, cFita);
    for (int sx = xIni + 6; sx <= xFim - 8; sx += 5) {
      gfx->drawFastHLine(sx, yFita + hFita - 2, 2, C_ESPUMA);
    }
    gfx->drawFastHLine(xIni, yFita + hFita - 1, wFita, cArcoBorda);
  }

  int yArco = yFita + hFita;
  for (int sx = xIni + 8; sx <= xFim - 8; sx += 12) {
    for (int dy = 0; dy <= 5; dy++) {
      int hw = (dy < 2) ? 5 : ((dy < 4) ? 4 : 2);
      int py = yArco + dy;
      gfx->drawFastHLine(sx - hw, py, hw * 2 + 1, (dy % 2 == 0) ? C_ESPUMA : cRenda);
      gfx->drawPixel(sx - hw, py, cArcoBorda);
      gfx->drawPixel(sx + hw, py, cArcoBorda);
      if (dy == 5) gfx->drawFastHLine(sx - hw + 1, py, hw * 2 - 1, cArcoBorda);
    }
    gfx->drawPixel(sx, yArco + 2, cArcoBorda);
    gfx->drawPixel(sx, yArco + 6, C_ESPUMA);
  }

  desenharLacoFofo(lacoX, lacoY, cLaco, cLacoLuz, cLacoSombra, cLacoBorda, 1);
}

void desenharMolduraPopupFruFru() {
  const int px = 28, py = 32, pw = 184, ph = 176;
  gfx->fillRoundRect(px, py, pw, ph, 14, C_OUTLINE_ROSA);
  gfx->fillRoundRect(px + 2, py + 2, pw - 4, ph - 4, 12, C_ESPUMA);
  gfx->fillRoundRect(px + 4, py + 4, pw - 8, ph - 8, 11, C_UI_BORDA);

  const int x0 = px + 6, y0 = py + 6, wIn = pw - 12, hIn = ph - 12;
  const int half = hIn / 2;
  for (int dy = 0; dy < hIn; dy++) {
    int inset = (dy < 2 || dy >= hIn - 2) ? 6 : ((dy < 5 || dy >= hIn - 5) ? 3 : ((dy < 8 || dy >= hIn - 8) ? 1 : 0));
    uint16_t cor = (dy <= half)
      ? lerpInt565(0xFEEF, C_CREME, dy, half)
      : lerpInt565(C_CREME, C_LAVANDA_2, dy - half, hIn - half);
    gfx->drawFastHLine(x0 + inset, y0 + dy, wIn - inset * 2, cor);
  }

  desenharRendinhaFruFru(x0 + 10, x0 + wIn - 10, y0, 3, C_ROSA_DOCE, C_LILAS, C_LAVANDA_2,
                         120, py + 6, C_ROSA_CHQ, C_UI_DESTAQUE, C_OUTLINE_ROSA, C_OUTLINE_ROSA);
}

void desenharFundoPastelLojaFruFru(uint16_t cTop, uint16_t cMid, uint16_t cBot, uint16_t cFita, uint16_t cLaco, uint16_t cLacoLuz) {
  for (int y = 0; y < 240; y++) {
    uint16_t cor = (y <= 120)
      ? lerpInt565(cTop, cMid, y, 120)
      : lerpInt565(cMid, cBot, y - 120, 119);
    gfx->drawFastHLine(0, y, 240, cor);
  }
  desenharRendinhaFruFru(32, 208, 0, 17, cFita, C_LILAS, C_LAVANDA_2,
                         120, 11, cLaco, cLacoLuz, C_OUTLINE_ROSA, C_OUTLINE_ROSA);
}

void desenharIconeEspecieMini(int cx, int cy) {
  // Patinha fofa neutra (7x6)
  gfx->drawFastHLine(cx - 2, cy - 3, 2, C_OUTLINE_ROSA);
  gfx->drawFastHLine(cx + 1, cy - 3, 2, C_OUTLINE_ROSA);
  gfx->drawPixel(cx - 3, cy - 1, C_OUTLINE_ROSA);
  gfx->drawPixel(cx + 3, cy - 1, C_OUTLINE_ROSA);
  gfx->fillRect(cx - 2, cy, 5, 3, C_OUTLINE_ROSA);
  gfx->fillRect(cx - 1, cy + 1, 3, 1, C_ROSA_CHQ);
}

void desenharIconePersonalidadeMini(int cx, int cy, int rotaAtiva) {
  if (rotaAtiva < 0) {
    // Curioso: estrelinha brilhante
    gfx->drawFastVLine(cx, cy - 3, 7, C_OUTLINE_ROSA);
    gfx->drawFastHLine(cx - 3, cy, 7, C_OUTLINE_ROSA);
    gfx->drawFastVLine(cx, cy - 2, 5, C_AMARELO_LUZ);
    gfx->drawFastHLine(cx - 2, cy, 5, C_AMARELO_LUZ);
    gfx->drawPixel(cx, cy, C_ESPUMA);
  } else if (rotaAtiva == 1) {
    // Doce Idol: nota musical ♪ ciano
    gfx->fillCircle(cx - 1, cy + 2, 2, C_OUTLINE_MAR);
    gfx->drawPixel(cx - 1, cy + 2, C_AGUA_RASA);
    gfx->drawFastVLine(cx + 1, cy - 3, 6, C_OUTLINE_MAR);
    gfx->drawFastVLine(cx, cy - 3, 5, C_AGUA_RASA);
    gfx->drawPixel(cx + 2, cy - 2, C_AGUA_RASA);
    gfx->drawPixel(cx + 3, cy - 1, C_OUTLINE_MAR);
  } else if (rotaAtiva == 2) {
    // Rebelde: simbolo # / raio
    gfx->drawFastVLine(cx - 1, cy - 3, 7, C_ROXO_TELHA);
    gfx->drawFastVLine(cx + 1, cy - 3, 7, C_ROXO_TELHA);
    gfx->drawFastHLine(cx - 3, cy - 1, 7, C_AMARELO_LUZ);
    gfx->drawFastHLine(cx - 3, cy + 1, 7, C_AMARELO_LUZ);
  } else if (rotaAtiva == 3) {
    // Mimado: lua lilas + zZ
    gfx->fillCircle(cx - 1, cy, 3, C_NOITE_UVA);
    gfx->fillCircle(cx + 1, cy - 1, 2, 0xFE97);
    gfx->drawFastHLine(cx + 2, cy - 3, 3, C_LILAS);
    gfx->drawPixel(cx + 3, cy - 2, C_LILAS);
    gfx->drawFastHLine(cx + 2, cy - 1, 3, C_LILAS);
  } else {
    // Natureba: folhinha menta
    gfx->fillCircle(cx, cy, 3, C_MENTA_1);
    gfx->fillRect(cx - 2, cy - 1, 4, 2, C_GRAMA_LUZ);
    gfx->drawPixel(cx + 2, cy - 2, C_MENTA_1);
    gfx->drawLine(cx - 3, cy + 3, cx + 1, cy - 1, C_OUTLINE_ROSA);
  }
}

void desenharIconeOvoMini(int cx, int cy) {
  gfx->fillRoundRect(cx - 3, cy - 4, 7, 9, 3, C_OUTLINE_ROSA);
  gfx->fillRoundRect(cx - 2, cy - 3, 5, 7, 2, C_ESPUMA);
  gfx->drawFastHLine(cx - 2, cy - 1, 2, C_ROSA_CHQ);
  gfx->drawFastHLine(cx + 1, cy + 1, 2, C_AGUA_RASA);
  gfx->drawPixel(cx, cy - 2, C_AMARELO_LUZ);
}

void desenharIconeLojaMini(int cx, int cy, int tipo) {
  if (tipo == 1) { // Cabide (Boutique)
    gfx->drawPixel(cx, cy - 4, C_OUTLINE_ROSA);
    gfx->drawPixel(cx + 1, cy - 3, C_OUTLINE_ROSA);
    gfx->drawPixel(cx, cy - 2, C_OUTLINE_ROSA);
    gfx->drawLine(cx, cy - 1, cx - 5, cy + 3, C_OUTLINE_ROSA);
    gfx->drawLine(cx, cy - 1, cx + 5, cy + 3, C_OUTLINE_ROSA);
    gfx->drawFastHLine(cx - 5, cy + 3, 11, C_ROSA_CHQ);
    gfx->drawFastHLine(cx - 4, cy + 4, 9, C_OUTLINE_ROSA);
  } else if (tipo == 2) { // Casinha (Móveis)
    gfx->fillTriangle(cx - 6, cy, cx + 6, cy, cx, cy - 5, C_LARANJA_TELHA);
    gfx->fillRect(cx - 4, cy, 9, 5, C_OUTLINE_ROSA);
    gfx->fillRect(cx - 3, cy + 1, 7, 4, C_CREME);
    gfx->fillRect(cx - 1, cy + 2, 3, 3, C_AMARELO_LUZ);
  } else if (tipo == 3) { // Prato / Morango (Restaurante)
    gfx->fillEllipse(cx, cy + 3, 6, 2, C_OUTLINE_ROSA);
    gfx->fillEllipse(cx, cy + 3, 5, 1, C_ESPUMA);
    desenharSprite8x8(icone_morango, cx - 4, cy - 5, 1);
  } else if (tipo == 5) { // Banheirinha + Bolha (Banheiro na Loja de Móveis)
    gfx->fillRoundRect(cx - 5, cy, 11, 5, 2, 0x345B);
    gfx->fillRect(cx - 4, cy + 1, 9, 3, C_ESPUMA);
    gfx->drawFastHLine(cx - 4, cy + 1, 9, C_AGUA_RASA);
    gfx->drawCircle(cx - 2, cy - 3, 2, 0x345B);
    gfx->drawPixel(cx - 2, cy - 3, C_ESPUMA);
    gfx->drawPixel(cx + 3, cy - 4, C_AGUA_RASA);
  } else { // Armário
    gfx->fillRoundRect(cx - 5, cy - 5, 10, 10, 2, C_OUTLINE_ROSA);
    gfx->fillRect(cx - 4, cy - 4, 8, 8, C_UI_FUNDO);
    gfx->drawFastVLine(cx, cy - 4, 8, C_OUTLINE_ROSA);
    gfx->drawPixel(cx - 1, cy, C_AMARELO_LUZ);
    gfx->drawPixel(cx + 1, cy, C_AMARELO_LUZ);
  }
}

void desenharIconeCheckMenta(int cx, int cy) {
  gfx->drawLine(cx - 4, cy, cx - 1, cy + 3, C_OUTLINE_ROSA);
  gfx->drawLine(cx - 1, cy + 3, cx + 4, cy - 3, C_OUTLINE_ROSA);
  gfx->drawLine(cx - 4, cy - 1, cx - 1, cy + 2, C_MENTA_1);
  gfx->drawLine(cx - 1, cy + 2, cx + 4, cy - 4, C_MENTA_1);
  gfx->drawLine(cx - 3, cy - 1, cx - 1, cy + 1, C_GRAMA_LUZ);
  gfx->drawLine(cx - 1, cy + 1, cx + 3, cy - 3, C_GRAMA_LUZ);
}

void desenharIconeEstrelaDourada(int cx, int cy) {
  gfx->drawFastVLine(cx, cy - 4, 9, C_OUTLINE_ROSA);
  gfx->drawFastHLine(cx - 4, cy, 9, C_OUTLINE_ROSA);
  gfx->fillRect(cx - 2, cy - 2, 5, 5, C_OURO);
  gfx->drawFastVLine(cx, cy - 3, 7, C_AMARELO_LUZ);
  gfx->drawFastHLine(cx - 3, cy, 7, C_AMARELO_LUZ);
  gfx->drawPixel(cx, cy, C_ESPUMA);
}

void desenharIconeSaidaPorta(int cx, int cy) {
  gfx->fillRoundRect(cx - 9, cy - 12, 18, 24, 7, C_OUTLINE_ROSA);
  gfx->fillRoundRect(cx - 7, cy - 10, 14, 20, 5, C_UI_DESTAQUE);
  gfx->drawFastHLine(cx - 4, cy + 1, 7, C_ROSA_CHQ);
  gfx->drawFastHLine(cx - 4, cy + 2, 7, C_ROSA_CHQ);
  gfx->fillTriangle(cx + 2, cy - 2, cx + 2, cy + 5, cx + 6, cy + 1, C_ROSA_CHQ);
}

const char* obterTextoPersonalidadeCurto(int &rotaAtiva) {
  if (estagio < 2 && !modoDebug && errosCuidado < 3 && pontosDoces == pontosNatureba) {
    rotaAtiva = -1;
    return "CURIOSO";
  }
  switch (rotaAdulto) {
    case ROTA_NATUREBA: rotaAtiva = 0; return "NATUREBA";
    case ROTA_DOCE:     rotaAtiva = 1; return "IDOL";
    case ROTA_REBELDE:  rotaAtiva = 2; return "REBELDE";
    case ROTA_MIMADO:   rotaAtiva = 3; return "MIMADO";
    default:            rotaAtiva = -1; return "CURIOSO";
  }
}

void desenharPopupFicha() {
  int px = 28;
  int py = 32;
  int pw = 184;
  int ph = 176;

  gfx->fillRoundRect(px, py, pw, ph, 14, C_OUTLINE_ROSA);
  gfx->fillRoundRect(px + 3, py + 3, pw - 6, ph - 6, 12, C_ESPUMA);
  gfx->fillRoundRect(px + 5, py + 5, pw - 10, ph - 10, 11, C_OUTLINE_ROSA);
  gfx->fillRoundRect(px + 7, py + 7, pw - 14, ph - 14, 10, C_ESPUMA);

  int xIni = px + 11;
  int yIni = py + 11;
  int xFim = px + pw - 11;
  int yFim = py + ph - 11;
  int tam = 10;
  for (int y = yIni; y < yFim; y += tam) {
    int hCel = (y + tam <= yFim) ? tam : (yFim - y);
    for (int x = xIni; x < xFim; x += tam) {
      int wCel = (x + tam <= xFim) ? tam : (xFim - x);
      int col = (x - xIni) / tam;
      int lin = (y - yIni) / tam;
      if ((col + lin) % 2 == 0) {
        gfx->fillRect(x, y, wCel, hCel, C_UI_DESTAQUE);
      }
    }
  }

  gfx->fillRoundRect(38, 45, 62, 60, 8, C_OUTLINE_ROSA);
  gfx->fillRoundRect(40, 47, 58, 56, 7, C_UI_BORDA);
  gfx->fillRoundRect(42, 49, 54, 52, 6, C_CREME);

  float yawFicha = sin(animBounce * 0.35f) * 0.32f;
  float escFicha = (estagio == 0) ? 0.65f : 0.78f;
  desenharPet25D(69, 95, escFicha, yawFicha, animBounce, false, false, false, false, C_UI_BORDA);

  if (modoDebug) {
    gfx->fillRoundRect(162, 65, 30, 13, 5, C_OUTLINE_ROSA);
    gfx->fillRoundRect(163, 66, 28, 11, 4, C_AMARELO_LUZ);
    printCentralizado(162, 30, 68, 1, C_ROSA_CHQ, "DEV");
  }

  int tamNome = (int)strlen(nomePet);
  gfx->setTextColor(C_OUTLINE_ROSA);
  gfx->setTextSize(tamNome <= 6 ? 2 : 1);
  gfx->setCursor(105, tamNome <= 6 ? 46 : 50);
  gfx->print(nomePet);

  // Tag pastel neutra da espécie (sem gênero)
  gfx->fillRoundRect(105, 65, 52, 13, 5, C_OUTLINE_ROSA);
  gfx->fillRoundRect(106, 66, 50, 11, 4, C_MENTA_2);
  printCentralizado(105, 52, 68, 1, C_OUTLINE_ROSA, obterNomeEspecie(especiePet));

  char lvBuf[20];
  snprintf(lvBuf, sizeof(lvBuf), "LV.%d  %d/%d", nivel, xp, xpMax);
  gfx->setTextColor(C_OUTLINE_ROSA);
  gfx->setTextSize(1);
  gfx->setCursor(105, 83);
  gfx->print(lvBuf);

  gfx->fillRoundRect(105, 94, 86, 10, 4, C_OUTLINE_ROSA);
  gfx->fillRoundRect(107, 96, 82, 6, 3, C_CREME);
  int barraW = (xpMax > 0) ? ((xp * 82) / xpMax) : 0;
  if (barraW > 82) barraW = 82;
  if (barraW > 0) {
    gfx->fillRoundRect(107, 96, barraW, 6, 3, C_ROSA_CHQ);
  }

  gfx->fillRoundRect(41, 111, 158, 60, 8, C_OUTLINE_ROSA);
  gfx->fillRoundRect(43, 113, 154, 56, 7, C_UI_BORDA);
  gfx->fillRoundRect(45, 115, 150, 52, 6, C_CREME);

  const char *nomesEstagio[3] = {"BEBE", "CRIANCA", "ADULTO"};
  char estBuf[24];
  snprintf(estBuf, sizeof(estBuf), "FASE: %s", nomesEstagio[estagio]);
  gfx->setTextColor(C_OUTLINE_ROSA);
  gfx->setTextSize(1);
  gfx->setCursor(52, 122);
  gfx->print(estBuf);

  gfx->setCursor(52, 135);
  gfx->print("PERFIL:");

  const char *tendencia = obterTextoTendencia();
  uint16_t corTend = C_AMARELO_LUZ;
  if (rotaAdulto == ROTA_REBELDE && (estagio == 2 || modoDebug || errosCuidado >= 3)) corTend = C_LILAS;
  else if (rotaAdulto == ROTA_NATUREBA && (estagio == 2 || modoDebug || pontosNatureba > pontosDoces)) corTend = C_GRAMA_LUZ;
  else if (rotaAdulto == ROTA_DOCE && (estagio == 2 || modoDebug || pontosDoces > pontosNatureba)) corTend = C_UI_FUNDO;

  gfx->fillRoundRect(52, 146, 136, 16, 6, C_OUTLINE_ROSA);
  gfx->fillRoundRect(54, 148, 132, 12, 5, corTend);
  printCentralizado(52, 136, 150, 1, C_OUTLINE_ROSA, tendencia);

  unsigned long durHold = estadoBotaoEstavel ? (millis() - tempoPressionou) : 0;
  if (modoDebug && (!estadoBotaoEstavel || acaoJaExecutadaNoHold || durHold < 450)) {
    gfx->fillRoundRect(44, 177, 74, 17, 7, C_OUTLINE_ROSA);
    gfx->fillRoundRect(46, 179, 70, 13, 5, C_AMARELO_LUZ);
    printCentralizado(44, 74, 182, 1, C_OUTLINE_ROSA, "NOVO OVO");

    gfx->fillRoundRect(122, 177, 74, 17, 7, C_OUTLINE_ROSA);
    gfx->fillRoundRect(124, 179, 70, 13, 5, C_ROSA_CHQ);
    printCentralizado(122, 74, 182, 1, C_ESPUMA, "FECHAR");
  } else {
    gfx->fillRoundRect(54, 177, 132, 17, 7, C_OUTLINE_ROSA);
    gfx->fillRoundRect(56, 179, 128, 13, 6, C_ROSA_CHQ);
    if (estadoBotaoEstavel && !acaoJaExecutadaNoHold && durHold >= 450) {
      if (modoDebug && durHold >= 1500) {
        printCentralizado(54, 132, 182, 1, C_AMARELO_LUZ, "SOLTE: NOVO OVO!");
      } else {
        printCentralizado(54, 132, 182, 1, C_AMARELO_LUZ, "SOLTE: FECHAR");
      }
    } else {
      printCentralizado(54, 132, 182, 1, C_ESPUMA, "SEGURE: FECHAR");
    }
  }

  if (estadoBotaoEstavel && !acaoJaExecutadaNoHold && durHold >= 600) {
    long prog = (long)(durHold - 600) * 124L / (3500L - 600L);
    if (prog > 124) prog = 124;
    if (prog < 0) prog = 0;
    gfx->fillRoundRect(56, 197, 128, 6, 2, C_OUTLINE_ROSA);
    gfx->fillRect(58, 198, 124, 4, C_CREME);
    if (prog > 0) {
      gfx->fillRect(58, 198, (int)prog, 4, C_AMARELO_LUZ);
    }
  }
}

// --- 4) POPUP DO ARMÁRIO (ITENS COMPRADOS NO QUARTO & BANHEIRO) ---
int montarListaArmario(ItemArmario *lista, int maxItens) {
  int total = 0;
  for (uint8_t i = 0; i < TOTAL_CATALOGO_BOUTIQUE && total < maxItens; i++) {
    ItemCatalogo it = lerItemBoutique(i);
    if (estaItemDesbloqueado(it) && itemAtivoApresentacao(it)) {
      lista[total++] = {false, (int)(it.categoria - CAT_BOUTIQUE_BASE), (int)it.itemId};
    }
  }
  for (uint8_t i = 0; i < TOTAL_CATALOGO_MOVEIS && total < maxItens; i++) {
    ItemCatalogo it = lerItemMoveis(i);
    if (estaItemDesbloqueado(it) && itemAtivoApresentacao(it)) {
      lista[total++] = {true, (int)it.categoria, (int)it.itemId};
    }
  }
  return total;
}

static ItemArmario armarioListaBuf[160];

void desenharPopupArmario() {
  int total = montarListaArmario(armarioListaBuf, 160);
  if (indiceArmario > total) indiceArmario = total;

  desenharMolduraPopupFruFru();

  // Mini icone do armario + contador discreto no topo (sem textos longos)
  gfx->fillRoundRect(42, 43, 22, 16, 5, C_OUTLINE_ROSA);
  gfx->fillRoundRect(43, 44, 20, 14, 4, C_UI_FUNDO);
  desenharIconeLojaMini(53, 51, 4);

  char contBuf[10];
  if (indiceArmario < total) snprintf(contBuf, sizeof(contBuf), "%d/%d", indiceArmario + 1, total);
  else snprintf(contBuf, sizeof(contBuf), "SAIR");
  gfx->fillRoundRect(148, 43, 50, 15, 5, C_OUTLINE_ROSA);
  gfx->fillRoundRect(149, 44, 48, 13, 4, C_CREME);
  printCentralizado(148, 50, 47, 1, C_OUTLINE_ROSA, contBuf);

  // Moldura preview do item no armario
  gfx->fillRoundRect(46, 61, 148, 68, 9, C_OUTLINE_ROSA);
  gfx->fillRoundRect(48, 63, 144, 64, 8, C_UI_BORDA);
  gfx->fillRoundRect(50, 65, 140, 60, 7, C_ESPUMA);

  ItemCatalogo catIt;
  memset(&catIt, 0, sizeof(catIt));
  const char *itemNome = "SAIR";
  bool estaEquipado = false;
  bool podeDesequipar = false;

  if (indiceArmario < total) {
    ItemArmario it = armarioListaBuf[indiceArmario];
    if (!it.ehMovel) {
      if (buscarItemBoutique((uint8_t)(CAT_BOUTIQUE_BASE + it.cat), (uint8_t)it.id, catIt)) {
        itemNome = catIt.nome;
      }
      estaEquipado = (lookEquipado[it.cat] == it.id);
      podeDesequipar = (it.id != 0);
      if (it.cat == 0) {
        if (it.id == 0) {
          printCentralizado(50, 140, 91, 1, C_UI_BORDA, "SEM CHAPEU");
        } else {
          desenharChapeuParam(120, (catIt.silhueta == SIL_1) ? 98 : 94, 2.0f, catIt);
        }
      } else {
        if (it.id == 0) {
          printCentralizado(50, 140, 91, 1, C_UI_BORDA, "SEM ROUPA");
        } else {
          desenharRoupaParam(120, 96, 1.85f, catIt);
        }
      }
    } else if (it.cat >= CAT_BANHO_BASE) {
      int bCat = it.cat - CAT_BANHO_BASE;
      if (buscarItemMoveis((uint8_t)it.cat, (uint8_t)it.id, catIt)) {
        itemNome = catIt.nome;
      }
      estaEquipado = (banhoEquipado[bCat] == it.id);
      podeDesequipar = false;
      if (bCat == 0) desenharBanheiraEstilo(it.id, 120, 97, false, false);
      else if (bCat == 1) desenharAzulejoBanhoPreview(it.id, 56, 68, 128, 54, false);
      else if (bCat == 2) desenharEspelhoBanho(it.id, 120, 96, false);
      else if (bCat == 3) desenharPrateleiraBanho(it.id, 120, 103, false);
      else if (bCat == 4) desenharPisoBanhoPreview(it.id, 56, 68, 128, 54, false);
      else if (bCat == 5) desenharPrivadaEstilo(it.id, 120, 99, false, false);
      else if (bCat == 6) desenharPiaBanho(it.id, 120, 96, false, false);
      else desenharToalhaBanho(it.id, 120, 86, false);
    } else {
      if (buscarItemMoveis((uint8_t)it.cat, (uint8_t)it.id, catIt)) {
        itemNome = catIt.nome;
      }
      estaEquipado = estaItemEquipado(catIt);
      podeDesequipar = ((it.cat == CAT_SALA_CAMA || it.cat == CAT_SALA_MOVEL) && it.id != 0);
      if (it.cat == CAT_SALA_PAREDE) {
        desenharParede(it.id, 56, 68, 128, 54, false);
      } else if (it.cat == CAT_SALA_CHAO) {
        desenharChao(it.id, 56, 68, 128, 54, false);
      } else if (it.cat == CAT_SALA_TAPETE) {
        desenharTapeteParam(120, 95, catIt, false, true);
      } else if (it.cat == CAT_SALA_JANELA) {
        desenharJanela(it.id, 120, 95, false, 0);
      } else if (it.cat == CAT_SALA_CAMA) {
        desenharCamaParam(120, 110, catIt, true);
      } else if (it.cat == CAT_SALA_MESA) {
        desenharMesaParam(120, 97, catIt, true);
      } else if (it.cat == CAT_SALA_ARMARIO) {
        desenharArmarioParam(120, 118, catIt, true);
      } else {
        if (it.id == 0) printCentralizado(50, 140, 91, 1, C_UI_BORDA, "VAZIO");
        else desenharMovelEsq(it.id, 114, 82);
      }
    }
  } else {
    desenharIconeSaidaPorta(120, 95);
  }

  // Setinhas < e > limpas nas laterais
  gfx->fillTriangle(34, 95, 42, 89, 42, 101, C_OUTLINE_ROSA);
  gfx->fillTriangle(206, 95, 198, 89, 198, 101, C_OUTLINE_ROSA);

  // Nome curto centralizado + badge visual (estrela dourada se equipado, check menta se guardado)
  printCentralizado(36, 168, 134, 1, C_OUTLINE_ROSA, itemNome);

  if (indiceArmario < total) {
    gfx->fillRoundRect(106, 146, 28, 15, 6, C_OUTLINE_ROSA);
    gfx->fillRoundRect(107, 147, 26, 13, 5, estaEquipado ? C_AMARELO_LUZ : C_MENTA_2);
    if (estaEquipado) desenharIconeEstrelaDourada(120, 153);
    else desenharIconeCheckMenta(120, 153);
  }

  // Botao de acao compacto e centralizado matematicamente pela largura do texto
  const char *btnTxt = (indiceArmario >= total) ? "VOLTAR" : ((estaEquipado && podeDesequipar) ? "TIRAR" : "USAR");
  uint16_t corBtn = (indiceArmario >= total) ? C_UI_FUNDO : (estaEquipado ? C_CREME_AMARELO : C_ROSA_CHQ);
  uint16_t corTxtBtn = (indiceArmario >= total || estaEquipado) ? C_OUTLINE_ROSA : C_ESPUMA;
  int wBtn = (int)strlen(btnTxt) * 6 + 24;
  if (wBtn < 64) wBtn = 64;
  int bxBtn = 120 - (wBtn / 2);
  gfx->fillRoundRect(bxBtn, 167, wBtn, 21, 8, C_OUTLINE_ROSA);
  gfx->fillRoundRect(bxBtn + 2, 169, wBtn - 4, 17, 6, corBtn);
  printCentralizado(bxBtn, wBtn, 174, 1, corTxtBtn, btnTxt);
}


int contarItensMeusLoja(int loja) {
  int total = 0;
  if (loja == 1) {
    for (uint8_t i = 0; i < TOTAL_CATALOGO_BOUTIQUE; i++) {
      ItemCatalogo it = lerItemBoutique(i);
      if (estaItemDesbloqueado(it) && itemAtivoApresentacao(it)) total++;
    }
  } else if (loja == 2) {
    for (uint8_t i = 0; i < TOTAL_CATALOGO_MOVEIS; i++) {
      ItemCatalogo it = lerItemMoveis(i);
      if (estaItemDesbloqueado(it) && itemAtivoApresentacao(it)) total++;
    }
  }
  return total;
}

bool obterItemMeusLoja(int loja, int pos, ItemCatalogo &out) {
  if (pos < 0) return false;
  int idx = 0;
  if (loja == 1) {
    for (uint8_t i = 0; i < TOTAL_CATALOGO_BOUTIQUE; i++) {
      ItemCatalogo it = lerItemBoutique(i);
      if (estaItemDesbloqueado(it) && itemAtivoApresentacao(it)) {
        if (idx == pos) {
          out = it;
          return true;
        }
        idx++;
      }
    }
  } else if (loja == 2) {
    for (uint8_t i = 0; i < TOTAL_CATALOGO_MOVEIS; i++) {
      ItemCatalogo it = lerItemMoveis(i);
      if (estaItemDesbloqueado(it) && itemAtivoApresentacao(it)) {
        if (idx == pos) {
          out = it;
          return true;
        }
        idx++;
      }
    }
  }
  return false;
}

int obterTotalItensLoja() {
  if (lojaAtual == 1) {
    return (abaLoja == 0) ? (int)VITRINE_BOUTIQUE_QTD : contarItensMeusLoja(1);
  }
  if (lojaAtual == 2) {
    return (abaLoja == 0) ? (int)VITRINE_MOVEIS_QTD : contarItensMeusLoja(2);
  }
  return TOTAL_COMIDAS;
}

bool obterItemLojaAtual(int pos, ItemCatalogo &out) {
  if (pos < 0) return false;
  if (lojaAtual == 1) {
    if (abaLoja == 0) {
      if (pos >= VITRINE_BOUTIQUE_QTD) return false;
      out = lerItemBoutique(vitrineBoutique[pos]);
      return true;
    }
    return obterItemMeusLoja(1, pos, out);
  }
  if (lojaAtual == 2) {
    if (abaLoja == 0) {
      if (pos >= VITRINE_MOVEIS_QTD) return false;
      out = lerItemMoveis(vitrineMoveis[pos]);
      return true;
    }
    return obterItemMeusLoja(2, pos, out);
  }
  return false;
}

void desenharEstrelaRaridade(int cx, int cy, uint16_t cOut, uint16_t cFill, uint16_t cMiolo) {
  gfx->drawFastHLine(cx - 3, cy, 7, cOut);
  gfx->drawFastVLine(cx, cy - 3, 7, cOut);
  gfx->fillRect(cx - 1, cy - 1, 3, 3, cOut);
  gfx->drawFastHLine(cx - 2, cy, 5, cFill);
  gfx->drawFastVLine(cx, cy - 2, 5, cFill);
  gfx->drawPixel(cx, cy, cMiolo);
}

void desenharSeloRaridadeCard(uint8_t raridade) {
  uint8_t qtd = (raridade == RAR_ESPECIAL) ? 3 : ((raridade == RAR_RARO) ? 2 : 1);
  uint16_t cOut = (raridade == RAR_ESPECIAL) ? 0xB3C3 : ((raridade == RAR_RARO) ? 0x345B : 0x8C55);
  uint16_t cFill = (raridade == RAR_ESPECIAL) ? C_AMARELO_LUZ : ((raridade == RAR_RARO) ? C_AGUA_RASA : C_ESPUMA);
  uint16_t cMiolo = (raridade == RAR_ESPECIAL) ? C_ESPUMA : ((raridade == RAR_RARO) ? C_ESPUMA : C_LAVANDA_2);
  bool brilhoEspecial = (raridade == RAR_ESPECIAL) && (((int)(tempoAnim * 6.0f) & 1) == 0);

  int pillW = (int)qtd * 9 + 6;
  int pillX = 186 - pillW;
  gfx->fillRoundRect(pillX, 53, pillW, 11, 5, cOut);
  gfx->fillRoundRect(pillX + 1, 54, pillW - 2, 9, 4, C_ESPUMA);

  for (uint8_t i = 0; i < qtd; i++) {
    int sx = pillX + 7 + (int)i * 9;
    uint16_t fill = (brilhoEspecial && i == 1) ? C_ESPUMA : cFill;
    uint16_t miolo = (brilhoEspecial && i == 1) ? C_AMARELO_LUZ : cMiolo;
    desenharEstrelaRaridade(sx, 58, cOut, fill, miolo);
  }
}

void desenharIconeTrocaAba(int cx, int cy, bool paraMeus) {
  if (paraMeus) {
    // Ícone de Armário/Inventário para abrir a aba MEUS
    gfx->fillRoundRect(cx - 12, cy - 12, 24, 24, 5, C_OUTLINE_ROSA);
    gfx->fillRoundRect(cx - 10, cy - 10, 20, 20, 4, C_LILAS);
    gfx->fillRect(cx - 8, cy - 8, 16, 16, C_LAVANDA_2);
    gfx->drawFastVLine(cx, cy - 8, 16, C_OUTLINE_ROSA);
    gfx->fillRect(cx - 3, cy - 2, 2, 4, C_OURO);
    gfx->fillRect(cx + 2, cy - 2, 2, 4, C_OURO);
    desenharEstrelaRaridade(cx + 12, cy - 10, 0xB3C3, C_AMARELO_LUZ, C_ESPUMA);
  } else {
    // Ícone de Vitrine/Toldo para voltar à aba LOJA
    gfx->fillRoundRect(cx - 13, cy - 11, 26, 22, 4, C_OUTLINE_ROSA);
    gfx->fillRect(cx - 11, cy - 3, 22, 12, C_CREME);
    gfx->fillRect(cx - 11, cy - 9, 22, 6, C_ROSA_CHQ);
    for (int sx = -9; sx <= 7; sx += 6) {
      gfx->fillRect(cx + sx, cy - 9, 3, 6, C_ESPUMA);
    }
    gfx->fillRect(cx - 5, cy, 10, 9, C_AMARELO_LUZ);
    gfx->drawFastHLine(cx - 5, cy, 10, C_OUTLINE_ROSA);
    desenharEstrelaRaridade(cx, cy + 4, 0xB3C3, C_ESPUMA, C_AMARELO_LUZ);
  }
}

void desenharPreviewItemCatalogo(const ItemCatalogo &it) {
  int id = (int)it.itemId;
  if (itemEhBoutique(it)) {
    int cat = (int)(it.categoria - CAT_BOUTIQUE_BASE);
    gfx->fillEllipse(120, 112, 34, 7, C_UI_BORDA);
    gfx->fillEllipse(120, 111, 30, 5, C_UI_FUNDO);
    if (cat == 0) {
      if (id == 0) printCentralizado(53, 134, 89, 1, C_UI_BORDA, "SEM CHAPEU");
      else desenharChapeuParam(120, (it.silhueta == SIL_1) ? 98 : 94, 2.0f, it);
    } else {
      if (id == 0) printCentralizado(53, 134, 89, 1, C_UI_BORDA, "SEM ROUPA");
      else desenharRoupaParam(120, 94, 1.85f, it);
    }
  } else if (itemEhBanho(it)) {
    int cat = (int)(it.categoria - CAT_BANHO_BASE);
    if (cat == 0) desenharBanheiraEstilo(id, 120, 97, false, false);
    else if (cat == 1) desenharAzulejoBanhoPreview(id, 56, 63, 128, 55, false);
    else if (cat == 2) desenharEspelhoBanho(id, 120, 92, false);
    else if (cat == 3) desenharPrateleiraBanho(id, 120, 102, false);
    else if (cat == 4) desenharPisoBanhoPreview(id, 56, 63, 128, 55, false);
    else if (cat == 5) desenharPrivadaEstilo(id, 120, 97, false, false);
    else if (cat == 6) desenharPiaBanho(id, 120, 95, false, false);
    else desenharToalhaBanho(id, 120, 85, false);
  } else {
    int cat = (int)it.categoria;
    if (cat == CAT_SALA_PAREDE) desenharParede(id, 56, 63, 128, 55, false);
    else if (cat == CAT_SALA_CHAO) desenharChao(id, 56, 63, 128, 55, false);
    else if (cat == CAT_SALA_TAPETE) desenharTapeteParam(120, 93, it, false, true);
    else if (cat == CAT_SALA_JANELA) desenharJanela(id, 120, 91, false, 0);
    else if (cat == CAT_SALA_CAMA) desenharCamaParam(120, 108, it, true);
    else if (cat == CAT_SALA_MESA) desenharMesaParam(120, 96, it, true);
    else if (cat == CAT_SALA_ARMARIO) desenharArmarioParam(120, 117, it, true);
    else {
      if (id == 0) printCentralizado(53, 134, 89, 1, C_UI_BORDA, "VAZIO");
      else desenharMovelEsq(id, 114, 78);
    }
  }
}

void renderizarLoja() {
  uint16_t cTop = 0xF6BE, cMid = C_LAVANDA_2, cBot = C_ESPUMA;
  uint16_t cFita = C_ROSA_DOCE, cLaco = C_ROSA_CHQ, cLacoLuz = C_UI_DESTAQUE;
  if (lojaAtual == 2) {
    cTop = 0xFE97; cMid = C_CREME_AMARELO; cBot = C_CREME;
    cFita = C_PESSEGO; cLaco = C_LARANJA_TELHA; cLacoLuz = C_AMARELO_LUZ;
  } else if (lojaAtual == 3) {
    cTop = 0xFEBD; cMid = C_UI_DESTAQUE; cBot = C_ESPUMA;
    cFita = C_ROSA_CHQ; cLaco = C_ROSA_CHQ; cLacoLuz = C_CREME;
  }
  desenharFundoPastelLojaFruFru(cTop, cMid, cBot, cFita, cLaco, cLacoLuz);

  const bool temAbas = (lojaAtual == 1 || lojaAtual == 2);
  int totalItens = obterTotalItensLoja();
  int switchIdx = temAbas ? totalItens : -1;
  int sairIdx = temAbas ? (totalItens + 1) : totalItens;
  if (itemSelecionadoLoja < 0 || itemSelecionadoLoja > sairIdx) {
    itemSelecionadoLoja = 0;
  }

  ItemCatalogo itemAt;
  bool temItemValido = false;
  if (temAbas && itemSelecionadoLoja < totalItens) {
    temItemValido = obterItemLojaAtual(itemSelecionadoLoja, itemAt);
  }

  if (temAbas) {
    // Topo compacto com 2 linhas: [Icone] [Contador] [Moedas] + Pílulas [LOJA] [MEUS]
    gfx->fillRoundRect(50, 25, 22, 15, 5, C_OUTLINE_ROSA);
    gfx->fillRoundRect(51, 26, 20, 13, 4, C_ESPUMA);
    int iconTipo = (lojaAtual == 2 && temItemValido && itemEhBanho(itemAt)) ? 5 : lojaAtual;
    desenharIconeLojaMini(61, 32, iconTipo);

    char idxPill[10];
    if (itemSelecionadoLoja < totalItens) snprintf(idxPill, sizeof(idxPill), "%d/%d", itemSelecionadoLoja + 1, totalItens);
    else if (itemSelecionadoLoja == switchIdx) snprintf(idxPill, sizeof(idxPill), "ABA");
    else snprintf(idxPill, sizeof(idxPill), "SAIR");
    gfx->fillRoundRect(75, 25, 41, 15, 5, C_OUTLINE_ROSA);
    gfx->fillRoundRect(76, 26, 39, 13, 4, C_CREME);
    printCentralizado(75, 41, 29, 1, C_OUTLINE_ROSA, idxPill);

    desenharSaldoMoedas(120, 25);

    // Pílulas alternáveis LOJA (Vitrine do Dia) e MEUS (Inventário Bitmask)
    bool aba0Ativa = (abaLoja == 0);
    gfx->fillRoundRect(64, 42, 52, 13, 5, aba0Ativa ? C_OUTLINE_ROSA : C_UI_BORDA);
    gfx->fillRoundRect(65, 43, 50, 11, 4, aba0Ativa ? C_ROSA_CHQ : C_CREME);
    printCentralizado(64, 52, 45, 1, aba0Ativa ? C_ESPUMA : C_OUTLINE_ROSA, "LOJA");

    gfx->fillRoundRect(124, 42, 52, 13, 5, !aba0Ativa ? C_OUTLINE_ROSA : C_UI_BORDA);
    gfx->fillRoundRect(125, 43, 50, 11, 4, !aba0Ativa ? C_ROSA_CHQ : C_CREME);
    printCentralizado(124, 52, 45, 1, !aba0Ativa ? C_ESPUMA : C_OUTLINE_ROSA, "MEUS");
  } else {
    // Topo Restaurante (aba única)
    gfx->fillRoundRect(52, 29, 26, 17, 6, C_OUTLINE_ROSA);
    gfx->fillRoundRect(53, 30, 24, 15, 5, C_ESPUMA);
    desenharIconeLojaMini(65, 37, lojaAtual);

    char idxPill[10];
    if (itemSelecionadoLoja < sairIdx) snprintf(idxPill, sizeof(idxPill), "%d/%d", itemSelecionadoLoja + 1, totalItens);
    else snprintf(idxPill, sizeof(idxPill), "SAIR");
    gfx->fillRoundRect(82, 30, 42, 15, 5, C_OUTLINE_ROSA);
    gfx->fillRoundRect(83, 31, 40, 13, 4, C_CREME);
    printCentralizado(82, 42, 34, 1, C_OUTLINE_ROSA, idxPill);

    desenharSaldoMoedas(130, 30);
  }

  // Moldura da Vitrine Central com borda de raridade (para itens de Móveis/Boutique)
  int cardY = temAbas ? 57 : 53;
  int cardH = temAbas ? 71 : 74;
  uint16_t cAura = C_ROSA_DOCE;
  uint16_t cCardOut = C_OUTLINE_ROSA;
  uint16_t cCardIn = C_UI_BORDA;
  if (temItemValido) {
    if (itemAt.raridade == RAR_ESPECIAL) {
      cAura = C_CREME_AMARELO;
      cCardOut = 0xB3C3;
      cCardIn = C_OURO;
    } else if (itemAt.raridade == RAR_RARO) {
      cAura = C_CEU_PASTEL_3;
      cCardOut = 0x345B;
      cCardIn = C_AGUA_RASA;
    } else {
      cAura = C_LAVANDA_2;
      cCardOut = 0x8C55;
      cCardIn = C_LILAS;
    }
  }

  if (itemSelecionadoLoja < sairIdx) {
    gfx->fillRoundRect(45, cardY - 2, 150, cardH + 4, 12, cAura);
  }
  gfx->fillRoundRect(48, cardY, 144, cardH, 10, cCardOut);
  gfx->fillRoundRect(50, cardY + 2, 140, cardH - 4, 9, cCardIn);
  gfx->fillRoundRect(53, cardY + 5, 134, cardH - 10, 8, C_ESPUMA);

  if (temAbas) {
    if (temItemValido) {
      desenharPreviewItemCatalogo(itemAt);
      desenharSeloRaridadeCard(itemAt.raridade);
    } else if (itemSelecionadoLoja == switchIdx) {
      desenharIconeTrocaAba(120, 92, abaLoja == 0);
    } else {
      desenharIconeSaidaPorta(120, 92);
    }
  } else {
    if (itemSelecionadoLoja < sairIdx) {
      gfx->fillEllipse(120, 111, 34, 7, C_UI_BORDA);
      gfx->fillEllipse(120, 110, 30, 5, C_UI_FUNDO);
      desenharComidaPreview(120, 102, itemSelecionadoLoja);
    } else {
      desenharIconeSaidaPorta(120, 90);
    }
  }

  int arrowY = temAbas ? 92 : 90;
  gfx->fillTriangle(34, arrowY, 44, arrowY - 7, 44, arrowY + 7, C_OUTLINE_ROSA);
  gfx->fillTriangle(206, arrowY, 196, arrowY - 7, 196, arrowY + 7, C_OUTLINE_ROSA);

  if (animFelizLoja > 0) {
    desenharSprite8x8(icone_coracao, 60, 64 - (animFelizLoja % 6), 2);
    desenharSprite8x8(icone_coracao, 164, 66 - (animFelizLoja % 5), 2);
  }

  const char *nomeItem = "ILHA";
  int precoItem = 0;
  bool jaComprado = false;
  bool estaEquipado = false;

  if (temAbas) {
    if (temItemValido) {
      nomeItem = itemAt.nome;
      precoItem = (int)itemAt.preco;
      jaComprado = estaItemDesbloqueado(itemAt);
      estaEquipado = estaItemEquipado(itemAt);
    } else if (itemSelecionadoLoja == switchIdx) {
      nomeItem = (abaLoja == 0) ? "MEUS ITENS" : "VITRINE DIA";
    }
  } else if (itemSelecionadoLoja < sairIdx) {
    nomeItem = NOMES_COMIDAS[itemSelecionadoLoja];
    precoItem = PRECOS_COMIDAS[itemSelecionadoLoja];
  }

  int lenNome = (int)strlen(nomeItem);
  uint8_t tsNome = (lenNome <= 10) ? 2 : 1;
  printCentralizado(36, 168, (tsNome == 2) ? 133 : 136, tsNome, C_OUTLINE_ROSA, nomeItem);

  // Badge visual de status: moeda + valor / check menta / estrela dourada (ou msg temporaria)
  if (animMsgLoja > 0) {
    int wMsg = (int)strlen(msgLoja) * 6 + 22;
    if (wMsg < 74) wMsg = 74;
    int bxMsg = 120 - (wMsg / 2);
    gfx->fillRoundRect(bxMsg, 152, wMsg, 17, 6, C_OUTLINE_ROSA);
    gfx->fillRoundRect(bxMsg + 1, 153, wMsg - 2, 15, 5, C_ROSA_CHQ);
    printCentralizado(bxMsg, wMsg, 157, 1, C_ESPUMA, msgLoja);
  } else if (temAbas && itemSelecionadoLoja == switchIdx) {
    gfx->fillRoundRect(78, 152, 84, 17, 6, C_OUTLINE_ROSA);
    gfx->fillRoundRect(79, 153, 82, 15, 5, C_LAVANDA_2);
    printCentralizado(78, 84, 157, 1, C_OUTLINE_ROSA, "TROCAR ABA");
  } else if (itemSelecionadoLoja < sairIdx) {
    if (temAbas && estaEquipado) {
      gfx->fillRoundRect(105, 152, 30, 17, 6, C_OUTLINE_ROSA);
      gfx->fillRoundRect(106, 153, 28, 15, 5, C_AMARELO_LUZ);
      desenharIconeEstrelaDourada(120, 160);
    } else if (temAbas && jaComprado) {
      gfx->fillRoundRect(105, 152, 30, 17, 6, C_OUTLINE_ROSA);
      gfx->fillRoundRect(106, 153, 28, 15, 5, C_MENTA_2);
      desenharIconeCheckMenta(120, 160);
    } else {
      char pBuf[10];
      snprintf(pBuf, sizeof(pBuf), "%d", precoItem);
      int lenP = (int)strlen(pBuf);
      int wP = 20 + lenP * 6 + 8;
      int bxP = 120 - (wP / 2);
      gfx->fillRoundRect(bxP, 152, wP, 17, 6, C_OUTLINE_ROSA);
      gfx->fillRoundRect(bxP + 1, 153, wP - 2, 15, 5, C_CREME);
      desenharMoedaIcone(bxP + 9, 160, 5);
      gfx->setTextColor(C_OUTLINE_ROSA);
      gfx->setTextSize(1);
      gfx->setCursor(bxP + 18, 157);
      gfx->print(pBuf);
    }
  }

  // Botao de acao compacto centralizado matematicamente pela largura do texto
  const char *acaoTxt = "COMPRAR";
  uint16_t corAcao = C_AMARELO_LUZ;
  uint16_t corTxtAcao = C_OUTLINE_ROSA;
  if (itemSelecionadoLoja >= sairIdx) {
    acaoTxt = "VOLTAR";
    corAcao = C_UI_FUNDO;
  } else if (temAbas && itemSelecionadoLoja == switchIdx) {
    acaoTxt = (abaLoja == 0) ? "VER MEUS" : "VER LOJA";
    corAcao = (abaLoja == 0) ? C_LILAS : C_AMARELO_LUZ;
  } else if (temAbas && estaEquipado) {
    acaoTxt = "EQUIPADO";
    corAcao = C_GRAMA_LUZ;
  } else if (temAbas && jaComprado) {
    acaoTxt = "USAR";
    corAcao = C_LILAS;
  }

  int wAcao = (int)strlen(acaoTxt) * 6 + 24;
  if (wAcao < 72) wAcao = 72;
  int bxAcao = 120 - (wAcao / 2);
  int yAcao = (itemSelecionadoLoja >= sairIdx) ? 166 : 176;
  gfx->fillRoundRect(bxAcao, yAcao, wAcao, 22, 8, C_OUTLINE_ROSA);
  gfx->fillRoundRect(bxAcao + 2, yAcao + 2, wAcao - 4, 18, 6, corAcao);
  printCentralizado(bxAcao, wAcao, yAcao + 7, 1, corTxtAcao, acaoTxt);

  desenharMolduraCircular();
}

void comprarOuEquiparLoja() {
  if (lojaAtual == 1 || lojaAtual == 2) {
    ItemCatalogo it;
    if (!obterItemLojaAtual(itemSelecionadoLoja, it)) return;

    if (abaLoja == 1 || estaItemDesbloqueado(it) || modoDebug) {
      equiparItemCatalogo(it);
      msgLoja = "EQUIPADO!";
      animMsgLoja = 14;
      salvarProgresso();
    } else if (moedas >= (int)it.preco) {
      moedas -= (int)it.preco;
      desbloquearItemCatalogo(it);
      equiparItemCatalogo(it);
      animFelizLoja = 14;
      msgLoja = "COMPRADO!";
      animMsgLoja = 14;
      salvarProgresso();
    } else {
      msgLoja = "SEM MOEDA";
      animMsgLoja = 14;
    }
  } else if (lojaAtual == 3) { // Restaurante
    int id = itemSelecionadoLoja;
    int preco = PRECOS_COMIDAS[id];
    if (modoDebug || moedas >= preco) {
      if (!modoDebug) moedas -= preco;
      int novaComida = id;
      if (comidaAtual != novaComida) {
        comidaAtual = novaComida;
        qtdComidaAtual = 3;
      } else {
        qtdComidaAtual += 3;
      }
      animFelizLoja = 16;
      msgLoja = "+3 ESTOQUE";
      animMsgLoja = 16;
      salvarProgresso();
    } else {
      msgLoja = "SEM MOEDA";
      animMsgLoja = 14;
    }
  }
}


void executarAcaoArmario() {
  int total = montarListaArmario(armarioListaBuf, 160);
  if (indiceArmario >= total) {
    iniciarTransicao(TRANS_FECHAR_ARMARIO);
    return;
  }
  ItemArmario it = armarioListaBuf[indiceArmario];
  if (!it.ehMovel) {
    if (lookEquipado[it.cat] == it.id && it.id != 0) {
      lookEquipado[it.cat] = 0; // Desequipa ao segurar novamente no item equipado
    } else {
      lookEquipado[it.cat] = it.id;
    }
  } else if (it.cat >= CAT_BANHO_BASE) {
    banhoEquipado[it.cat - CAT_BANHO_BASE] = it.id;
  } else if (it.cat == CAT_SALA_MESA) {
    mesaEquipado = (uint8_t)it.id;
  } else if (it.cat == CAT_SALA_ARMARIO) {
    armarioEquipado = (uint8_t)it.id;
  } else {
    if (movelEquipado[it.cat] == it.id && (it.cat == CAT_SALA_CAMA || it.cat == CAT_SALA_MOVEL) && it.id != 0) {
      movelEquipado[it.cat] = 0; // Volta ao item inicial / vazio
    } else {
      movelEquipado[it.cat] = it.id;
    }
  }
  salvarProgresso();
}


void executarAcaoBatismo() {
  if (batismoFase == 0) {
    nivel = 1;
    xp = 0;
    estagio = 0;
    rotaAdulto = ROTA_MIMADO;
    lookEquipado[0] = 0;
    lookEquipado[1] = 0;
    batismoFase = 1;
    batismoAnimTimer = ANIM_ECLOSAO_FRAMES;
  } else if (batismoFase == 2) {
    if (batismoCursor < 26) {
      if (batismoLen < 7) {
        batismoBuffer[batismoLen++] = (char)('A' + batismoCursor);
        batismoBuffer[batismoLen] = '\0';
      }
    } else if (batismoCursor == 26) {
      if (batismoLen > 0) {
        batismoLen--;
        batismoBuffer[batismoLen] = '\0';
      }
    } else {
      if (batismoLen == 0) {
        snprintf(nomePet, sizeof(nomePet), "TAMA");
      } else {
        snprintf(nomePet, sizeof(nomePet), "%s", batismoBuffer);
      }
      petX = 120.0f;
      petDestinoX = 120.0f;
      petAndando = false;
      cameraCasaX = 0.0f;
      menuSelecionado = 2;
      salvarProgresso();
      iniciarTransicao(TRANS_CENA, CENA_QUARTO);
    }
  }
}


void renderizarBatismo(bool piscando) {
  desenharFundoBercoPerolado();

  const int bercoX = 120;
  const int bercoY = 158;
  const int ovoY   = 128;

  if (batismoFase == 0) {
    desenharBercoTras(bercoX, bercoY);
    desenharOvoMagico(bercoX, ovoY, 0, 0, 0.0f, especiePet);
    desenharBercoFrente(bercoX, bercoY);

    // Setinhas sutis < e > nas laterais do berço para trocar entre os 3 ovos
    int swaySeta = (int)round(sin(tempoAnim * 3.6f) * 1.2f);
    gfx->setTextSize(2);
    gfx->setTextColor(C_OUTLINE_ROSA);
    gfx->setCursor(52 - swaySeta, 130);
    gfx->print("<");
    gfx->setCursor(178 + swaySeta, 130);
    gfx->print(">");

    // Pílula pequena e discreta na base escrita apenas "CHOCAR"
    gfx->fillRoundRect(86, 190, 68, 17, 8, C_OUTLINE_ROSA);
    gfx->fillRoundRect(88, 192, 64, 13, 6, C_ROSA_CHQ);
    printCentralizado(86, 68, 194, 1, C_ESPUMA, "CHOCAR");
  } else if (batismoFase == 1) {
    // Coreografia limpa e cinematográfica (~5.5s em 4 fases sem poluição de texto)
    float tSec = (float)(ANIM_ECLOSAO_FRAMES - batismoAnimTimer) * 0.05f;
    float glowPulse = 0.5f + 0.5f * sin(tempoAnim * 9.0f);

    if (tSec < 1.1f) {
      int offX = (tSec >= 0.12f && tSec < 0.48f)
        ? (int)round(sin(((tSec - 0.12f) / 0.36f) * 6.28318f * 1.5f) * 2.0f)
        : 0;
      int crackN = (tSec >= 0.55f) ? 1 : 0;

      desenharBercoTras(bercoX, bercoY);
      desenharOvoMagico(bercoX, ovoY, offX, crackN, glowPulse, especiePet);
      desenharBercoFrente(bercoX, bercoY);
    } else if (tSec < 2.3f) {
      float t2 = tSec - 1.1f;
      int offX = (t2 >= 0.05f && t2 < 0.45f)
        ? (int)round(sin(((t2 - 0.05f) / 0.40f) * 6.28318f * 2.0f) * 2.0f)
        : 0;

      for (int s = 0; s < 5; s++) {
        int sx = 72 + s * 24;
        int sy = 152 - (int)round(t2 * 38.0f + s * 10.0f);
        if (sy > 52) desenharEstrelaCruzFofa(sx, sy, (s % 2 == 0) ? 2 : 1, C_ESPUMA, C_AMARELO_LUZ);
      }

      desenharBercoTras(bercoX, bercoY);
      desenharOvoMagico(bercoX, ovoY, offX, 2, glowPulse, especiePet);
      desenharBercoFrente(bercoX, bercoY);
    } else if (tSec < 3.1f) {
      // Fase 3 (2.3s a 3.1s): Metade de baixo fica no berço, bebê salta com squash&stretch e metade de cima voa em arco parabólico!
      float t3 = (tSec - 2.3f) / 0.8f;
      if (t3 > 1.0f) t3 = 1.0f;

      int rBrilho = 28 + (int)round(t3 * 36.0f);
      gfx->fillCircle(bercoX, ovoY, rBrilho, blendColor565(obterCorBercoY(ovoY), C_LILAS, 0.32f));
      gfx->fillCircle(bercoX, ovoY, max(8, rBrilho - 10), blendColor565(obterCorBercoY(ovoY), C_ESPUMA, 0.45f));

      desenharBercoTras(bercoX, bercoY);

      // Cavidade interna escura atrás do bebê dentro da casca inferior
      gfx->fillEllipse(bercoX, ovoY + 2, 19, 5, blendColor565(C_OUTLINE_ROSA, C_CREME, 0.42f));

      // Bebê salta e sobe de dentro da casca inferior com squash & stretch
      float jumpArc = sin(t3 * 3.14159f) * 14.0f;
      int babyY = (int)round((bercoY + 4) - t3 * 12.0f - jumpArc);
      desenharPet25D(bercoX, babyY, 0.86f, sin(t3 * 3.14f) * 0.22f, t3 * 6.28f, true, true, false, false, blendColor565(C_OUTLINE_ROSA, C_PESSEGO, 0.40f));

      // Metade inferior da casca permanece encaixada dentro do berço
      desenharCascaBaixo(bercoX, ovoY, especiePet);
      desenharBercoFrente(bercoX, bercoY);

      // Metade superior voando em arco parabólico para cima e para a direita + leve inclinação
      int dxFly = (int)round(t3 * 68.0f);
      int dyFly = -(int)round(sin(t3 * 2.25f) * 44.0f + t3 * 32.0f);
      float tiltFly = t3 * 13.0f;
      desenharCascaCima(bercoX, ovoY, especiePet, dxFly, dyFly, tiltFly);

      // Partículas de brilho, estrelinhas '+' e corações explodem da fenda
      for (int i = 0; i < 12; i++) {
        float ang = -2.85f + (float)i * 0.52f;
        float dist = 14.0f + t3 * (44.0f + (i % 3) * 12.0f);
        int px = bercoX + (int)round(cos(ang) * dist);
        int py = ovoY + (int)round(sin(ang) * dist);
        if (px < 16 || px > 224 || py < 28 || py > 222) continue;
        if (i % 3 == 0) desenharCoracaoMini(px, py, C_ROSA_CHQ, C_ESPUMA);
        else desenharEstrelaCruzFofa(px, py, (i % 2 == 0) ? 2 : 1, C_ESPUMA, C_AMARELO_LUZ);
      }
    } else {
      // Fase 4 (3.1s a 5.5s): Celebração puramente visual com bebê feliz no berço, estrelas e corações!
      float t4 = tSec - 3.1f;

      int rAura = 44 + (int)round(sin(t4 * 4.0f) * 4.0f);
      gfx->fillCircle(bercoX, bercoY - 24, rAura, blendColor565(obterCorBercoY(bercoY - 24), C_CREME, 0.42f));

      desenharBercoTras(bercoX, bercoY);

      int jumpY = (int)round(fabsf(sin(t4 * 5.2f)) * 9.0f);
      bool olhoFeliz = (sin(t4 * 7.5f) > 0.25f);
      float yawFeliz = sin(t4 * 3.0f) * 0.28f;
      desenharPet25D(bercoX, bercoY + 1 - jumpY, 0.90f, yawFeliz, animBounce, true, olhoFeliz, false, false, blendColor565(C_OUTLINE_ROSA, C_PESSEGO, 0.40f));

      desenharBercoFrente(bercoX, bercoY);

      for (int s = 0; s < 7; s++) {
        float faseS = fmodf(t4 * 0.8f + s * 0.24f, 1.0f);
        int sx = 58 + s * 20 + (int)round(sin(t4 * 3.0f + s) * 4.0f);
        int sy = 152 - (int)round(faseS * 76.0f);
        if (s % 3 == 0) desenharCoracaoMini(sx, sy, C_ROSA_CHQ, C_ESPUMA);
        else desenharEstrelaCruzFofa(sx, sy, (s % 2 == 0) ? 2 : 1, C_ESPUMA, C_AMARELO_LUZ);
      }

      // Pequeno brilho/ícone de celebração no topo (sem placa de texto!)
      desenharEstrelaCruzFofa(120, 48, 3, C_ESPUMA, C_AMARELO_LUZ);
      desenharEstrelaCruzFofa(104, 52, 1, C_ESPUMA, C_ROSA_DOCE);
      desenharEstrelaCruzFofa(136, 52, 1, C_ESPUMA, C_MENTA_2);
    }
  } else {
    // Etapa 2: Batismo de Nome (centralizado e sem gênero)
    printCentralizado(0, 240, 36, 1, C_OUTLINE_ROSA, "QUAL MEU NOME?");

    float yawB = sin(tempoAnim * 2.2f) * 0.25f;
    desenharPet25D(76, 81, 0.56f, yawB, animBounce, false, piscando, false, false, C_UI_BORDA);

    // Pílula neutra da espécie
    gfx->fillRoundRect(110, 51, 58, 15, 5, C_OUTLINE_ROSA);
    gfx->fillRoundRect(111, 52, 56, 13, 4, C_MENTA_2);
    printCentralizado(110, 58, 55, 1, C_OUTLINE_ROSA, obterNomeEspecie(especiePet));

    // Tracinhos / nome sendo digitado (até 7 letras)
    gfx->fillRoundRect(58, 86, 124, 22, 7, C_OUTLINE_ROSA);
    gfx->fillRoundRect(60, 88, 120, 18, 6, C_ESPUMA);
    for (int i = 0; i < 7; i++) {
      int lx = 73 + i * 14;
      if (i < batismoLen) {
        char chStr[2] = {batismoBuffer[i], '\0'};
        gfx->setTextColor(C_OUTLINE_ROSA);
        gfx->setTextSize(2);
        gfx->setCursor(lx, 90);
        gfx->print(chStr);
      } else {
        uint16_t corTraco = (i == batismoLen && sin(tempoAnim * 8.0f) >= 0.0f) ? C_ROSA_CHQ : C_UI_BORDA;
        gfx->fillRect(lx, 103, 10, 2, corTraco);
      }
    }

    // Seletor limpo 7x4: A..Z (0..25), < (26), OK (27)
    for (int i = 0; i < 28; i++) {
      int col = i % 7;
      int row = i / 7;
      int cx = 37 + col * 24;
      int cy = 112 + row * 19;
      bool sel = (i == batismoCursor);
      uint16_t corBox = sel ? C_ROSA_CHQ : (i == 27 ? C_GRAMA_LUZ : (i == 26 ? C_LILAS : C_CREME));
      uint16_t corTxt = sel ? C_ESPUMA : C_OUTLINE_ROSA;
      gfx->fillRoundRect(cx, cy, 22, 17, 4, sel ? C_AMARELO_LUZ : C_OUTLINE_ROSA);
      gfx->fillRoundRect(cx + 1, cy + 1, 20, 15, 3, corBox);
      if (i < 26) {
        char lStr[2] = {(char)('A' + i), '\0'};
        printCentralizado(cx, 22, cy + 5, 1, corTxt, lStr);
      } else if (i == 26) {
        printCentralizado(cx, 22, cy + 5, 1, corTxt, "<");
      } else {
        printCentralizado(cx, 22, cy + 5, 1, corTxt, "OK");
      }
    }

    // Dica inferior centralizada em pílula arredondada sem vazar da tela redonda
    gfx->fillRoundRect(42, 190, 156, 15, 7, C_OUTLINE_ROSA);
    gfx->fillRoundRect(44, 192, 152, 11, 5, C_ROSA_CHQ);
    printCentralizado(42, 156, 194, 1, C_ESPUMA, "CLIQUE:MOVER SEGURE:OK");
  }

  desenharMolduraCircular();
}


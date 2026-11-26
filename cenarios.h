#pragma once

void desenharParede(int id, int x0, int y0, int w, int h, bool noite) {
  if (noite) {
    for (int x = x0; x < x0 + w; x += 16) {
      int seg1 = min(8, x0 + w - x);
      gfx->fillRect(x, y0, seg1, h, 0x3191);
      if (x + 8 < x0 + w) {
        int seg2 = min(8, x0 + w - (x + 8));
        gfx->fillRect(x + 8, y0, seg2, h, 0x212B);
      }
    }
    return;
  }

  if (id == 0) { // Listras Rosa
    for (int x = x0; x < x0 + w; x += 16) {
      int seg1 = min(8, x0 + w - x);
      gfx->fillRect(x, y0, seg1, h, C_UI_FUNDO);
      if (x + 8 < x0 + w) {
        int seg2 = min(8, x0 + w - (x + 8));
        gfx->fillRect(x + 8, y0, seg2, h, C_UI_DESTAQUE);
      }
    }
    if (h >= 90) gfx->drawFastHLine(x0, y0 + 1, w, C_ESPUMA);
  } else if (id == 1) { // Poá Amarelo / Creme
    gfx->fillRect(x0, y0, w, h, C_CREME);
    int yStart = (y0 == 0) ? 44 : (y0 + 10);
    for (int y = yStart; y < y0 + h - 4; y += 18) {
      int offsetX = (((y - yStart) / 18) % 2) * 9;
      for (int x = x0 + 10 + offsetX; x < x0 + w - 6; x += 18) {
        gfx->fillCircle(x, y, 4, C_AMARELO_LUZ);
        gfx->fillCircle(x, y, 2, C_AREIA);
        gfx->drawPixel(x - 1, y - 1, C_CREME);
      }
    }
  } else { // Tijolinho Lavanda
    gfx->fillRect(x0, y0, w, h, C_LAVANDA_2);
    if (h >= 90) {
      for (int r = 0; r < 6; r++) {
        int ry0 = y0 + (r * 92) / 6;
        int ry1 = y0 + ((r + 1) * 92) / 6;
        gfx->drawFastHLine(x0, ry0, w, C_LILAS);
        if (ry0 + 1 < ry1) gfx->drawFastHLine(x0, ry0 + 1, w, C_ESPUMA);
        int off = (r & 1) * 14;
        for (int x = x0 + off; x < x0 + w; x += 28) {
          gfx->drawFastVLine(x, ry0, ry1 - ry0, C_LILAS);
        }
      }
    } else {
      int yStart = (y0 == 0) ? 40 : y0;
      for (int y = yStart; y < y0 + h - 2; y += 14) {
        gfx->drawLine(x0, y, x0 + w - 1, y, C_LILAS);
        int off = (((y - yStart) / 14) % 2) * 14;
        int yBot = min(y + 14, y0 + h - 1);
        for (int x = x0 + off; x < x0 + w; x += 28) {
          gfx->drawLine(x, y, x, yBot, C_LILAS);
        }
      }
    }
  }
}

void desenharChao(int id, int x0, int y0, int w, int h, bool noite) {
  if (noite) {
    gfx->fillRect(x0, y0, w, h, 0x41B0);
    return;
  }

  if (id == 0) { // Lilás Liso
    gfx->fillRect(x0, y0, w, h, C_LILAS_PISO);
  } else if (id == 1) { // Tábuas de Madeira
    gfx->fillRect(x0, y0, w, h, C_MADEIRA_CLARA);
    for (int y = y0 + 10; y < y0 + h; y += 14) {
      gfx->drawLine(x0, y, x0 + w - 1, y, C_MADEIRA_LINHA);
      int off = (((y - y0) / 14) % 2) * 24;
      for (int x = x0 + off; x < x0 + w; x += 48) {
        gfx->drawLine(x, y - 10, x, y, C_MADEIRA_LINHA);
      }
    }
  } else { // Xadrez Rosa / Branco
    int tam = 15;
    for (int y = y0; y < y0 + h; y += tam) {
      int ch = min(tam, y0 + h - y);
      for (int x = x0; x < x0 + w; x += tam) {
        int cw = min(tam, x0 + w - x);
        bool par = ((((x - x0) / tam) + ((y - y0) / tam)) % 2 == 0);
        gfx->fillRect(x, y, cw, ch, par ? C_UI_FUNDO : C_ESPUMA);
      }
    }
  }
}

void desenharTapeteParam(int cx, int cy, const ItemCatalogo &it, bool noite = false, bool ehPreview = false) {
  (void)ehPreview;
  uint16_t cOut  = noite ? blendFast565(it.corContorno, C_NOITE_ROXO, 120) : it.corContorno;
  uint16_t cBase = noite ? blendFast565(it.corBase, C_NOITE_ROXO, 125) : it.corBase;
  uint16_t cSec  = noite ? blendFast565(it.corSec, C_NOITE_ROXO, 125) : it.corSec;
  uint16_t cSomb = blendFast565(cBase, cOut, 80);
  uint16_t cLuz  = blendFast565(cBase, C_ESPUMA, 95);
  uint16_t cMiolo = blendFast565(cSec, cBase, 95);

  if (it.silhueta == SIL_0) {
    // 0: Nuvem Pelúcia Sombreada (contorno colorido, sombra curva inferior, pelúcia e emblema)
    gfx->fillCircle(cx - 34, cy + 1, 14, cOut);
    gfx->fillCircle(cx - 12, cy - 5, 17, cOut);
    gfx->fillCircle(cx + 14, cy - 5, 17, cOut);
    gfx->fillCircle(cx + 34, cy + 1, 14, cOut);
    gfx->fillRoundRect(cx - 34, cy - 1, 68, 17, 8, cOut);

    gfx->fillCircle(cx - 34, cy + 1, 13, cSomb);
    gfx->fillCircle(cx - 12, cy - 5, 16, cSomb);
    gfx->fillCircle(cx + 14, cy - 5, 16, cSomb);
    gfx->fillCircle(cx + 34, cy + 1, 13, cSomb);
    gfx->fillRoundRect(cx - 34, cy - 1, 68, 15, 7, cSomb);

    gfx->fillCircle(cx - 34, cy - 1, 13, cBase);
    gfx->fillCircle(cx - 12, cy - 7, 16, cBase);
    gfx->fillCircle(cx + 14, cy - 7, 16, cBase);
    gfx->fillCircle(cx + 34, cy - 1, 13, cBase);
    gfx->fillRoundRect(cx - 34, cy - 3, 68, 15, 7, cBase);

    gfx->fillEllipse(cx, cy + 1, 27, 7, cMiolo);
    gfx->drawPixel(cx - 24, cy - 7, cSomb);
    gfx->drawPixel(cx - 13, cy - 13, cSomb);
    gfx->drawPixel(cx + 15, cy - 13, cSomb);
    gfx->drawPixel(cx + 26, cy - 6, cSomb);
    desenharDetalheEmblema(cx, cy + 1, (it.detalhe == DET_NENHUM) ? DET_ESTRELA : it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_1) {
    // 1: Redondo / Oval c/ Borda Rendada e franjinhas
    uint16_t cFranja = noite ? 0x41B0 : C_CREME;
    for (int fy = cy - 6; fy <= cy + 6; fy += 3) {
      gfx->drawFastHLine(cx - 55, fy, 4, cOut);
      gfx->drawFastHLine(cx - 54, fy + 1, 3, cFranja);
      gfx->drawFastHLine(cx + 51, fy, 4, cOut);
      gfx->drawFastHLine(cx + 51, fy + 1, 3, cFranja);
    }
    gfx->fillEllipse(cx, cy + 2, 52, 16, cOut);
    gfx->fillEllipse(cx, cy, 51, 15, cOut);
    gfx->fillEllipse(cx, cy, 49, 13, cSomb);
    gfx->fillEllipse(cx, cy - 1, 45, 10, cBase);
    gfx->fillEllipse(cx, cy - 1, 34, 7, cMiolo);
    uint16_t cPonto = noite ? 0x9CD3 : C_ESPUMA;
    for (int dx = -36; dx <= 36; dx += 12) {
      gfx->drawPixel(cx + dx, cy - 9, cPonto);
      gfx->drawPixel(cx + dx, cy + 7, cPonto);
    }
    gfx->drawPixel(cx - 42, cy - 1, cPonto);
    gfx->drawPixel(cx + 42, cy - 1, cPonto);
    desenharDetalheEmblema(cx, cy - 1, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_2) {
    // 2: Coração Fofo acolchoado com 2 tons internos e brilho
    gfx->fillCircle(cx - 20, cy - 3, 21, cOut);
    gfx->fillCircle(cx + 20, cy - 3, 21, cOut);
    gfx->fillTriangle(cx - 41, cy, cx + 41, cy, cx, cy + 22, cOut);

    gfx->fillCircle(cx - 20, cy - 5, 20, cOut);
    gfx->fillCircle(cx + 20, cy - 5, 20, cOut);
    gfx->fillTriangle(cx - 40, cy - 2, cx + 40, cy - 2, cx, cy + 20, cOut);

    gfx->fillCircle(cx - 20, cy - 5, 18, cBase);
    gfx->fillCircle(cx + 20, cy - 5, 18, cBase);
    gfx->fillTriangle(cx - 38, cy - 2, cx + 38, cy - 2, cx, cy + 18, cBase);

    gfx->fillCircle(cx - 20, cy - 5, 13, cLuz);
    gfx->fillCircle(cx + 20, cy - 5, 13, cLuz);
    gfx->fillTriangle(cx - 32, cy - 3, cx + 32, cy - 3, cx, cy + 13, cLuz);

    gfx->fillCircle(cx - 19, cy - 4, 8, cMiolo);
    gfx->fillCircle(cx + 19, cy - 4, 8, cMiolo);
    gfx->fillTriangle(cx - 22, cy - 2, cx + 22, cy - 2, cx, cy + 8, cMiolo);
    if (!noite) {
      gfx->drawPixel(cx - 28, cy - 12, C_ESPUMA);
      gfx->drawPixel(cx + 28, cy - 12, C_ESPUMA);
    }
    desenharDetalheEmblema(cx, cy, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_3) {
    // 3: Ursinho / Gatinho pelúcia fofo com orelhinhas
    bool ehGato = (it.itemId == 4 || it.itemId == 18);
    if (ehGato) {
      gfx->fillTriangle(cx - 38, cy - 5, cx - 32, cy - 21, cx - 14, cy - 13, cOut);
      gfx->fillTriangle(cx + 38, cy - 5, cx + 32, cy - 21, cx + 14, cy - 13, cOut);
      gfx->fillTriangle(cx - 35, cy - 6, cx - 31, cy - 18, cx - 17, cy - 12, cBase);
      gfx->fillTriangle(cx + 35, cy - 6, cx + 31, cy - 18, cx + 17, cy - 12, cBase);
      gfx->fillTriangle(cx - 32, cy - 8, cx - 30, cy - 15, cx - 22, cy - 11, cSec);
      gfx->fillTriangle(cx + 32, cy - 8, cx + 30, cy - 15, cx + 22, cy - 11, cSec);
    } else {
      gfx->fillCircle(cx - 28, cy - 12, 11, cOut);
      gfx->fillCircle(cx + 28, cy - 12, 11, cOut);
      gfx->fillCircle(cx - 28, cy - 12, 9, cBase);
      gfx->fillCircle(cx + 28, cy - 12, 9, cBase);
      gfx->fillCircle(cx - 28, cy - 12, 5, cSec);
      gfx->fillCircle(cx + 28, cy - 12, 5, cSec);
    }
    gfx->fillEllipse(cx, cy + 2, 46, 15, cOut);
    gfx->fillEllipse(cx, cy, 45, 14, cOut);
    gfx->fillEllipse(cx, cy, 43, 12, cBase);
    gfx->fillEllipse(cx, cy + 2, 26, 7, cMiolo);
    // Olhinhos/bochechinhas suaves + emblema
    gfx->fillCircle(cx - 15, cy - 2, 2, cOut);
    gfx->fillCircle(cx + 15, cy - 2, 2, cOut);
    gfx->fillEllipse(cx - 23, cy + 2, 4, 2, C_ROSA_DOCE);
    gfx->fillEllipse(cx + 23, cy + 2, 4, 2, C_ROSA_DOCE);
    gfx->fillEllipse(cx, cy + 1, 5, 3, cSec);
    gfx->drawPixel(cx, cy, C_ESPUMA);
  } else {
    // 4: Retangular Xadrez c/ Franjinhas
    uint16_t cFranja = noite ? 0x41B0 : C_CREME;
    for (int fy = cy - 10; fy <= cy + 10; fy += 4) {
      gfx->drawFastHLine(cx - 50, fy, 4, cOut);
      gfx->drawFastHLine(cx - 49, fy + 1, 3, cFranja);
      gfx->drawFastHLine(cx + 46, fy, 4, cOut);
      gfx->drawFastHLine(cx + 46, fy + 1, 3, cFranja);
    }
    gfx->fillRoundRect(cx - 46, cy - 13, 92, 27, 5, cOut);
    gfx->fillRoundRect(cx - 44, cy - 11, 88, 23, 4, cBase);
    int rows = 3, cols = 8;
    int x0 = cx - 42, y0 = cy - 9, w = 84, h = 19;
    for (int r = 0; r < rows; r++) {
      int ry0 = y0 + (r * h) / rows;
      int rh = y0 + ((r + 1) * h) / rows - ry0;
      for (int c = 0; c < cols; c++) {
        int rx0 = x0 + (c * w) / cols;
        int rw = x0 + ((c + 1) * w) / cols - rx0;
        if (((r + c) & 1) == 1) {
          gfx->fillRect(rx0, ry0, rw, rh, cMiolo);
        }
      }
    }
    gfx->drawFastHLine(cx - 42, cy - 11, 84, cLuz);
    if (it.detalhe != DET_NENHUM) {
      gfx->fillCircle(cx, cy, 6, cOut);
      gfx->fillCircle(cx, cy, 5, C_ESPUMA);
      desenharDetalheEmblema(cx, cy, it.detalhe, cBase, cSec, cOut);
    }
  }
}

void desenharTapete(int id, int cx, int cy, bool noite = false) {
  ItemCatalogo it;
  if (buscarItemMoveis(CAT_SALA_TAPETE, (uint8_t)id, it)) {
    desenharTapeteParam(cx, cy, it, noite, false);
  }
}

void desenharJanela(int id, int cx, int cy, bool noite = false, int clima = -1) {
  int jx = cx - 36;
  int jy = cy - 33;
  if (jx + 82 < 0 || jx - 10 > 240) return;

  if (clima < 0) clima = climaAtual;

  uint16_t corMoldOut = noite ? 0x4A6E : ((movelEquipado[0] == 2) ? 0xBD5A : ((movelEquipado[0] == 1) ? 0xD509 : 0xC9CF));
  uint16_t corMoldIn  = noite ? 0x3191 : ((movelEquipado[0] == 2) ? C_LILAS : ((movelEquipado[0] == 1) ? C_MADEIRA_CLARA : C_UI_FUNDO));
  uint16_t corGrade   = noite ? 0x4A6E : ((movelEquipado[0] == 0) ? C_UI_DESTAQUE : C_ESPUMA);
  gfx->fillRoundRect(jx, jy, 72, 67, 9, corMoldOut);
  gfx->fillRoundRect(jx + 2, jy + 2, 68, 63, 7, corMoldIn);
  if (!noite) gfx->drawFastHLine(jx + 9, jy + 2, 54, C_ESPUMA);

  int vx0 = jx + 5;
  int vy0 = jy + 5;
  int vw = 62;
  int vh = 57;

  // Degradê suave linha a linha dentro do vidro arredondado
  for (int dy = 0; dy < vh; dy++) {
    int inset = (dy < 2 || dy >= vh - 2) ? 2 : ((dy < 4 || dy >= vh - 4) ? 1 : 0);
    int py = vy0 + dy;
    int xStart = max(0, vx0 + inset);
    int xEnd = min(240, vx0 + vw - inset);
    if (py >= 0 && py < 240 && xEnd > xStart) {
      float t = (float)dy / (float)(vh - 1);
      gfx->drawFastHLine(xStart, py, xEnd - xStart, obterCorCeuClima(clima, t));
    }
  }

  if (clima == 0) { // DIA: sol com halo translúcido e nuvens fofas translúcidas
    uint16_t skySol = obterCorCeuClima(0, 14.0f / (float)vh);
    gfx->fillCircle(vx0 + 48, vy0 + 14, 11, blendColor565(skySol, C_AMARELO_LUZ, 0.22f));
    gfx->fillCircle(vx0 + 48, vy0 + 14, 9, blendColor565(skySol, C_AMARELO_LUZ, 0.44f));
    gfx->fillCircle(vx0 + 48, vy0 + 14, 7, C_OURO);
    gfx->fillCircle(vx0 + 48, vy0 + 14, 5, C_AMARELO_LUZ);
    // Nuvens suaves translúcidas em camadas
    uint16_t skyN1 = obterCorCeuClima(0, 20.0f / (float)vh);
    uint16_t cMist1 = blendColor565(skyN1, C_ESPUMA, 0.45f);
    uint16_t cBody1 = blendColor565(skyN1, C_ESPUMA, 0.88f);
    gfx->fillCircle(vx0 + 16, vy0 + 21, 7, cMist1);
    gfx->fillCircle(vx0 + 22, vy0 + 19, 8, cMist1);
    gfx->fillCircle(vx0 + 28, vy0 + 22, 6, cMist1);
    gfx->fillCircle(vx0 + 16, vy0 + 19, 5, cBody1);
    gfx->fillCircle(vx0 + 22, vy0 + 17, 6, C_ESPUMA);
    gfx->fillCircle(vx0 + 28, vy0 + 20, 4, cBody1);
    uint16_t skyN2 = obterCorCeuClima(0, 43.0f / (float)vh);
    gfx->fillCircle(vx0 + 44, vy0 + 43, 5, blendColor565(skyN2, C_ESPUMA, 0.55f));
    gfx->fillCircle(vx0 + 50, vy0 + 42, 6, blendColor565(skyN2, C_ESPUMA, 0.80f));
    gfx->fillCircle(vx0 + 49, vy0 + 41, 4, C_ESPUMA);
  } else if (clima == 1) { // PÔR DO SOL: sol alaranjado com halo suave + nuvens pêssego
    uint16_t skySol = obterCorCeuClima(1, 40.0f / (float)vh);
    gfx->fillCircle(vx0 + 42, vy0 + 40, 13, blendColor565(skySol, C_AMARELO_LUZ, 0.25f));
    gfx->fillCircle(vx0 + 42, vy0 + 40, 10, blendColor565(skySol, C_AMARELO_LUZ, 0.48f));
    gfx->fillCircle(vx0 + 42, vy0 + 40, 8, C_LARANJA_TELHA);
    gfx->fillCircle(vx0 + 42, vy0 + 40, 5, C_AMARELO_LUZ);
    uint16_t skyN = obterCorCeuClima(1, 16.0f / (float)vh);
    gfx->fillCircle(vx0 + 16, vy0 + 16, 6, blendColor565(skyN, C_PESSEGO, 0.55f));
    gfx->fillCircle(vx0 + 22, vy0 + 15, 7, blendColor565(skyN, C_CREME, 0.72f));
    gfx->fillCircle(vx0 + 22, vy0 + 14, 5, C_CREME);
  } else if (clima == 2) { // NOITE: lua crescente com halo suave + estrelas cintilantes
    uint16_t skyLua = obterCorCeuClima(2, 16.0f / (float)vh);
    gfx->fillCircle(vx0 + 18, vy0 + 16, 10, blendColor565(skyLua, C_AMARELO_LUZ, 0.20f));
    gfx->fillCircle(vx0 + 18, vy0 + 16, 8, blendColor565(skyLua, C_AMARELO_LUZ, 0.38f));
    gfx->fillCircle(vx0 + 18, vy0 + 16, 6, C_AMARELO_LUZ);
    gfx->fillCircle(vx0 + 21, vy0 + 14, 5, skyLua);
    bool piscA = (sin(tempoAnim * 5.0f) >= 0.0f);
    uint16_t cCruz = piscA ? C_ESPUMA : C_AMARELO_LUZ;
    gfx->drawPixel(vx0 + 46, vy0 + 12, cCruz);
    gfx->drawPixel(vx0 + 45, vy0 + 12, blendColor565(skyLua, cCruz, 0.5f));
    gfx->drawPixel(vx0 + 47, vy0 + 12, blendColor565(skyLua, cCruz, 0.5f));
    gfx->drawPixel(vx0 + 46, vy0 + 11, blendColor565(skyLua, cCruz, 0.5f));
    gfx->drawPixel(vx0 + 46, vy0 + 13, blendColor565(skyLua, cCruz, 0.5f));
    gfx->drawPixel(vx0 + 52, vy0 + 22, piscA ? C_AMARELO_LUZ : C_NOITE_UVA);
    gfx->drawPixel(vx0 + 38, vy0 + 20, C_ESPUMA);
    gfx->drawPixel(vx0 + 44, vy0 + 42, piscA ? C_AMARELO_LUZ : C_ESPUMA);
    gfx->drawPixel(vx0 + 14, vy0 + 40, piscA ? C_NOITE_UVA : C_ESPUMA);
  } else { // CHUVA: nuvens cheias translúcidas + gotinhas finas e espalhadas dentro do vidro
    uint16_t skyC = obterCorCeuClima(3, 14.0f / (float)vh);
    uint16_t cNuvSombra = blendColor565(skyC, 0x7392, 0.65f);
    uint16_t cNuvTopo = blendColor565(skyC, 0xCE7C, 0.85f);
    gfx->fillCircle(vx0 + 14, vy0 + 15, 6, cNuvSombra);
    gfx->fillCircle(vx0 + 21, vy0 + 13, 8, cNuvTopo);
    gfx->fillCircle(vx0 + 29, vy0 + 15, 6, cNuvSombra);
    gfx->fillCircle(vx0 + 42, vy0 + 14, 6, cNuvSombra);
    gfx->fillCircle(vx0 + 49, vy0 + 12, 7, cNuvTopo);
    gfx->fillCircle(vx0 + 54, vy0 + 15, 5, cNuvSombra);
    int gxMin = vx0 + 2, gxMax = vx0 + vw - 3;
    int gyMin = vy0 + 17, gyMax = vy0 + vh - 3;
    for (int i = 0; i < 10; i++) {
      int rx = vx0 + 3 + (int)winGotaX[i];
      int ry = vy0 + 17 + (int)winGotaY[i];
      uint16_t skyG = obterCorCeuClima(3, (float)(ry - vy0) / (float)vh);
      uint16_t corG = blendColor565(skyG, C_ESPUMA, (i % 2 == 0) ? 0.68f : 0.48f);
      for (int s = 0; s < 4; s++) {
        int pxG = rx - (s / 2);
        int pyG = ry + s;
        if (pxG >= gxMin && pxG <= gxMax && pyG >= gyMin && pyG <= gyMax && pxG >= 0 && pxG < 240 && pyG >= 0 && pyG < 240) {
          gfx->drawPixel(pxG, pyG, corG);
        }
      }
    }
  }

  // Grades da janela por cima do clima/vidro
  gfx->fillRect(cx - 2, vy0, 4, vh, corGrade);
  // Brilho diagonal sutil no vidro antes da grade central
  if (!noite) {
    uint16_t cBrilho1 = blendColor565(obterCorCeuClima(clima, 0.25f), C_ESPUMA, 0.35f);
    uint16_t cBrilho2 = blendColor565(obterCorCeuClima(clima, 0.65f), C_ESPUMA, 0.30f);
    for (int s = 0; s < 14; s++) {
      gfx->drawPixel(vx0 + 8 + s, vy0 + 21 - s, cBrilho1);
      gfx->drawPixel(vx0 + 13 + s, vy0 + 21 - s, cBrilho1);
      if (s < 10) gfx->drawPixel(vx0 + 38 + s, vy0 + 48 - s, cBrilho2);
    }
  }
  gfx->fillRect(vx0, cy - 2, vw, 4, corGrade);

  // Cortinas desativadas temporariamente; apenas floreira equipada é desenhada
  if (id == 2) { // Floreira com Flores e brilho na madeira
    gfx->fillCircle(jx + 14, jy + 58, 6, C_GRAMA_VIVA);
    gfx->fillCircle(jx + 26, jy + 56, 7, C_GRAMA_LUZ);
    gfx->fillCircle(jx + 40, jy + 57, 6, C_GRAMA_VIVA);
    gfx->fillCircle(jx + 54, jy + 57, 7, C_GRAMA_LUZ);
    gfx->fillCircle(jx + 13, jy + 55, 3, C_ROSA_CHQ);
    gfx->drawPixel(jx + 13, jy + 55, C_AMARELO_LUZ);
    gfx->fillCircle(jx + 28, jy + 53, 3, C_AMARELO_LUZ);
    gfx->drawPixel(jx + 28, jy + 53, C_ROSA_CHQ);
    gfx->fillCircle(jx + 52, jy + 54, 3, C_ESPUMA);
    gfx->drawPixel(jx + 52, jy + 54, C_AMARELO_LUZ);

    gfx->fillRoundRect(jx - 2, jy + 61, 76, 12, 3, 0xC465);
    gfx->fillRect(jx, jy + 63, 72, 8, C_MADEIRA_CLARA);
    gfx->drawFastHLine(jx, jy + 63, 72, 0xF6D5);
    gfx->drawLine(jx, jy + 67, jx + 71, jy + 67, C_MADEIRA_LINHA);
  }
}

void desenharCamaParam(int cx, int groundY, const ItemCatalogo &it, bool ehPreview = false) {
  bool emQuarto = !ehPreview && (cenaAtual == CENA_QUARTO);
  uint16_t corSom = (emQuarto && dormindo) ? 0x212B : ((emQuarto && movelEquipado[1] == 1) ? C_MADEIRA_LINHA : ((emQuarto && movelEquipado[1] == 2) ? 0xDCB6 : 0xAD78));
  uint16_t cOut  = it.corContorno;
  uint16_t cBase = it.corBase;
  uint16_t cSec  = it.corSec;
  uint16_t cLuz  = blendFast565(cBase, C_ESPUMA, 110);
  uint16_t cSomb = blendFast565(cBase, cOut, 95);

  if (!ehPreview) {
    desenharSombraDither3D(cx, groundY + 1, 19, 4, corSom);
  }

  if (it.silhueta == SIL_0) {
    // 0: Almofadão Estofado (acolchoado fofo com costura, brilho e detalhe)
    gfx->fillRoundRect(cx - 18, groundY - 12, 36, 12, 6, cOut);
    gfx->fillEllipse(cx, groundY - 4, 16, 5, cSomb);
    gfx->fillEllipse(cx, groundY - 8, 17, 7, cBase);
    gfx->fillEllipse(cx, groundY - 9, 14, 5, cLuz);
    gfx->fillEllipse(cx, groundY - 10, 9, 3, cSec);
    gfx->drawFastHLine(cx - 6, groundY - 11, 12, C_ESPUMA);
    for (int dx = -12; dx <= 12; dx += 6) {
      gfx->drawPixel(cx + dx, groundY - 4, C_ESPUMA);
    }
    desenharDetalheEmblema(cx, groundY - 5, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_1) {
    // 1: Poltrona Princesa (encosto coroado, capitonê, braços torneados e gema)
    int y = groundY - 29;
    gfx->fillRect(cx - 12, groundY - 4, 4, 4, cOut);
    gfx->fillRect(cx + 8, groundY - 4, 4, 4, cOut);
    gfx->drawPixel(cx - 11, groundY - 3, cSec);
    gfx->drawPixel(cx + 9, groundY - 3, cSec);

    gfx->fillRoundRect(cx - 14, y - 1, 28, 23, 7, cOut);
    gfx->fillCircle(cx, y - 1, 7, cOut);
    gfx->fillRoundRect(cx - 12, y + 1, 24, 19, 6, cBase);
    gfx->fillCircle(cx, y, 5, cLuz);
    gfx->fillRoundRect(cx - 11, y + 3, 22, 12, 4, cLuz);
    gfx->drawPixel(cx - 5, y + 7, cOut);
    gfx->drawPixel(cx + 5, y + 7, cOut);
    gfx->drawPixel(cx - 5, y + 6, C_ESPUMA);
    gfx->drawPixel(cx + 5, y + 6, C_ESPUMA);

    gfx->fillRoundRect(cx - 16, groundY - 16, 32, 13, 5, cOut);
    gfx->fillRoundRect(cx - 14, groundY - 15, 28, 10, 4, cBase);
    gfx->fillRoundRect(cx - 14, groundY - 15, 28, 6, 3, cLuz);
    gfx->drawFastHLine(cx - 11, groundY - 14, 22, C_ESPUMA);
    gfx->drawFastHLine(cx - 13, groundY - 7, 26, cSomb);
    // Braços arredondados
    for (int side = -1; side <= 1; side += 2) {
      int ax = (side < 0) ? (cx - 17) : (cx + 9);
      gfx->fillRoundRect(ax, groundY - 20, 8, 16, 4, cOut);
      gfx->fillRoundRect(ax + 1, groundY - 19, 6, 14, 3, cBase);
      gfx->fillRoundRect(ax + 1, groundY - 19, 5, 10, 2, cLuz);
      gfx->drawPixel(ax + 3, groundY - 17, C_ESPUMA);
    }
    desenharDetalheEmblema(cx, y + 1, (it.detalhe == DET_NENHUM) ? DET_ESTRELA : it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_2) {
    // 2: Cama Nuvem Fofa (cabeceira nuvem fofinha + colchão macio + travesseiro)
    int y = groundY - 25;
    gfx->fillCircle(cx - 11, y + 4, 8, cOut);
    gfx->fillCircle(cx, y + 1, 9, cOut);
    gfx->fillCircle(cx + 11, y + 4, 8, cOut);
    gfx->fillCircle(cx - 11, y + 4, 6, cLuz);
    gfx->fillCircle(cx, y + 1, 7, C_ESPUMA);
    gfx->fillCircle(cx + 11, y + 4, 6, cLuz);

    gfx->fillRoundRect(cx - 18, groundY - 15, 36, 15, 7, cOut);
    gfx->fillRoundRect(cx - 16, groundY - 13, 32, 11, 6, cBase);
    gfx->fillRoundRect(cx - 16, groundY - 13, 32, 6, 4, cLuz);
    gfx->fillRoundRect(cx - 11, groundY - 17, 16, 8, 4, cOut);
    gfx->fillRoundRect(cx - 10, groundY - 16, 14, 6, 3, C_ESPUMA);
    gfx->drawFastHLine(cx - 8, groundY - 15, 8, cSec);
    desenharDetalheEmblema(cx + 7, groundY - 6, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_3) {
    // 3: Cama Gatinho c/ Orelhinhas
    int y = groundY - 26;
    gfx->fillTriangle(cx - 15, y + 8, cx - 13, y - 4, cx - 3, y + 5, cOut);
    gfx->fillTriangle(cx + 15, y + 8, cx + 13, y - 4, cx + 3, y + 5, cOut);
    gfx->fillTriangle(cx - 13, y + 7, cx - 12, y - 1, cx - 5, y + 5, cBase);
    gfx->fillTriangle(cx + 13, y + 7, cx + 12, y - 1, cx + 5, y + 5, cBase);
    gfx->fillTriangle(cx - 12, y + 6, cx - 11, y + 1, cx - 7, y + 5, cSec);
    gfx->fillTriangle(cx + 12, y + 6, cx + 11, y + 1, cx + 7, y + 5, cSec);

    gfx->fillRoundRect(cx - 16, y + 3, 32, 16, 6, cOut);
    gfx->fillRoundRect(cx - 14, y + 5, 28, 12, 5, cLuz);
    gfx->drawPixel(cx - 6, y + 10, cOut);
    gfx->drawPixel(cx + 6, y + 10, cOut);
    gfx->drawPixel(cx, y + 11, C_ROSA_CHQ);
    gfx->drawFastHLine(cx - 11, y + 11, 3, cSomb);
    gfx->drawFastHLine(cx + 9, y + 11, 3, cSomb);

    gfx->fillRoundRect(cx - 18, groundY - 13, 36, 13, 6, cOut);
    gfx->fillRoundRect(cx - 16, groundY - 11, 32, 9, 5, cBase);
    gfx->fillRoundRect(cx - 16, groundY - 11, 32, 5, 4, cLuz);
    gfx->fillRoundRect(cx - 10, groundY - 15, 14, 7, 3, cOut);
    gfx->fillRoundRect(cx - 9, groundY - 14, 12, 5, 2, C_CREME);
    desenharDetalheEmblema(cx + 8, groundY - 6, it.detalhe, cBase, cSec, cOut);
  } else {
    // 4: Sofazinho Retrô (perninhas inclinadas, encosto arredondado com frisos e almofadinhas)
    int y = groundY - 24;
    gfx->drawLine(cx - 12, groundY - 4, cx - 14, groundY, cOut);
    gfx->drawLine(cx - 11, groundY - 4, cx - 13, groundY, C_MADEIRA_CLARA);
    gfx->drawLine(cx + 12, groundY - 4, cx + 14, groundY, cOut);
    gfx->drawLine(cx + 11, groundY - 4, cx + 13, groundY, C_MADEIRA_CLARA);

    gfx->fillRoundRect(cx - 17, y, 34, 18, 7, cOut);
    gfx->fillRoundRect(cx - 15, y + 2, 30, 14, 6, cBase);
    gfx->drawFastHLine(cx - 12, y + 3, 24, cLuz);
    gfx->drawFastVLine(cx - 5, y + 4, 9, cSomb);
    gfx->drawFastVLine(cx + 5, y + 4, 9, cSomb);

    // Assento reto estofado + 2 almofadas
    gfx->fillRoundRect(cx - 18, groundY - 13, 36, 10, 4, cOut);
    gfx->fillRoundRect(cx - 16, groundY - 12, 32, 8, 3, cLuz);
    gfx->fillRect(cx - 15, groundY - 7, 30, 3, cSomb);
    gfx->fillRoundRect(cx - 14, groundY - 16, 9, 7, 2, cOut);
    gfx->fillRect(cx - 13, groundY - 15, 7, 5, cSec);
    gfx->fillRoundRect(cx + 5, groundY - 16, 9, 7, 2, cOut);
    gfx->fillRect(cx + 6, groundY - 15, 7, 5, cSec);
    desenharDetalheEmblema(cx, groundY - 10, it.detalhe, cBase, cSec, cOut);
  }
}

void desenharMovelDir(int id, int x, int y) {
  ItemCatalogo it;
  if (buscarItemMoveis(CAT_SALA_CAMA, (uint8_t)id, it)) {
    desenharCamaParam(x + 2, y + 30, it, false);
  }
}

void desenharMovelEsq(int id, int x, int y) {
  if (id == 0) return;

  if (id == 1) { // Aquário com moldura madeira 2 tons, pedrinhas, planta, peixe nadando e bolhas
    gfx->fillEllipse(x + 6, y + 36, 17, 4, 0xAD78);
    // Base / aparador de madeira
    gfx->fillRoundRect(x - 12, y + 18, 36, 18, 3, 0x92A7);
    gfx->fillRect(x - 10, y + 20, 32, 6, C_MADEIRA_CLARA);
    gfx->drawFastHLine(x - 10, y + 20, 32, 0xF6D5);
    gfx->fillRect(x - 5, y + 22, 22, 3, 0xEDD0);
    gfx->fillCircle(x + 6, y + 23, 1, C_AMARELO_LUZ);
    gfx->fillRect(x - 8, y + 26, 5, 10, C_MADEIRA_LINHA);
    gfx->fillRect(x + 15, y + 26, 5, 10, C_MADEIRA_LINHA);

    // Vidro e água
    gfx->fillRoundRect(x - 10, y - 2, 32, 21, 5, 0x345B);
    gfx->fillRoundRect(x - 8, y, 28, 17, 4, C_CEU_PASTEL_3);
    gfx->fillRoundRect(x - 7, y + 4, 26, 12, 3, C_AGUA_RASA);
    gfx->drawFastHLine(x - 6, y + 4, 24, C_ESPUMA);

    // Pedrinhas coloridas + plantinha verde no fundo
    gfx->fillRect(x - 6, y + 14, 4, 2, C_ROSA_DOCE);
    gfx->fillRect(x, y + 14, 5, 2, C_CREME_AMARELO);
    gfx->fillRect(x + 7, y + 14, 4, 2, C_LILAS);
    gfx->fillRect(x + 13, y + 14, 4, 2, C_PESSEGO);
    gfx->fillRect(x - 4, y + 9, 2, 6, 0x2C4A);
    gfx->drawFastVLine(x - 3, y + 8, 6, C_GRAMA_VIVA);
    gfx->drawPixel(x - 5, y + 10, C_GRAMA_LUZ);
    gfx->fillRect(x + 14, y + 10, 2, 5, 0x2C4A);
    gfx->drawFastVLine(x + 14, y + 9, 5, C_GRAMA_LUZ);

    // Peixinho nadando suavemente + 2 bolhinhas subindo
    int swimDx = (int)round(sin(tempoAnim * 2.2f) * 3.0f);
    int fx = x + 6 + swimDx, fy = y + 9;
    gfx->fillCircle(fx, fy, 3, 0x81E3);
    gfx->fillCircle(fx, fy, 2, C_LARANJA_TELHA);
    gfx->fillTriangle(fx - 3, fy, fx - 6, fy - 3, fx - 6, fy + 3, 0x81E3);
    gfx->fillTriangle(fx - 3, fy, fx - 5, fy - 2, fx - 5, fy + 2, C_LARANJA_TELHA);
    gfx->drawPixel(fx + 1, fy - 1, C_ESPUMA);
    int bRise = ((int)(tempoAnim * 5.0f)) % 6;
    gfx->drawPixel(fx + 4, y + 8 - bRise, C_ESPUMA);
    gfx->drawPixel(fx + 2, y + 5 - (bRise / 2), C_CEU_PASTEL_3);

    // Reflexo diagonal branco no vidro
    gfx->drawLine(x - 5, y + 2, x - 2, y + 5, C_ESPUMA);
    gfx->drawLine(x - 4, y + 1, x + 1, y + 6, C_ESPUMA);
  } else if (id == 2) { // Estante de Livros arredondada + plantinha + estrelinha + livros com frisos
    gfx->fillEllipse(x + 6, y + 36, 17, 4, 0xAD78);
    // Vasinho de planta + detalhe estrelinha no topo
    gfx->fillCircle(x + 8, y - 6, 5, 0x2C4A);
    gfx->fillCircle(x + 12, y - 7, 4, 0x2C4A);
    gfx->fillCircle(x + 8, y - 6, 4, C_GRAMA_VIVA);
    gfx->fillCircle(x + 12, y - 7, 3, C_GRAMA_LUZ);
    gfx->drawPixel(x + 11, y - 8, C_ESPUMA);
    gfx->fillRoundRect(x + 5, y - 3, 9, 6, 2, 0x81E3);
    gfx->fillRect(x + 6, y - 2, 7, 4, C_LARANJA_TELHA);
    gfx->drawFastHLine(x - 4, y - 1, 5, C_AMARELO_LUZ);
    gfx->drawFastVLine(x - 2, y - 3, 5, C_AMARELO_LUZ);
    gfx->drawPixel(x - 2, y - 1, C_ESPUMA);

    // Moldura arredondada superior + lateral 3D
    gfx->fillRoundRect(x - 11, y + 1, 34, 36, 4, 0x92A7);
    gfx->fillRect(x - 9, y + 3, 30, 32, C_MADEIRA_CLARA);
    gfx->drawFastHLine(x - 8, y + 3, 28, 0xF6D5);
    gfx->fillRect(x + 18, y + 5, 3, 28, 0xBBE9);
    gfx->fillRect(x - 7, y + 7, 25, 11, C_MADEIRA_LINHA);
    gfx->fillRect(x - 7, y + 21, 25, 11, C_MADEIRA_LINHA);

    // Prateleira superior (livros com lombadas e frisos)
    gfx->fillRect(x - 6, y + 8, 4, 10, C_ROSA_CHQ);
    gfx->drawFastHLine(x - 6, y + 10, 4, C_ESPUMA);
    gfx->fillRect(x - 1, y + 9, 4, 9, C_AMARELO_LUZ);
    gfx->drawFastHLine(x - 1, y + 12, 4, C_CREME);
    gfx->fillRect(x + 4, y + 8, 5, 10, C_AGUA_RASA);
    gfx->drawFastHLine(x + 4, y + 10, 5, C_ESPUMA);
    gfx->fillRect(x + 10, y + 10, 4, 8, C_LILAS);
    gfx->drawPixel(x + 12, y + 12, C_ESPUMA);

    // Prateleira inferior + livrinho inclinado
    gfx->fillRect(x - 5, y + 22, 5, 10, C_GRAMA_LUZ);
    gfx->drawFastHLine(x - 5, y + 24, 5, C_ESPUMA);
    gfx->fillRect(x + 1, y + 23, 4, 9, C_VERMELHO_TEL);
    gfx->drawFastHLine(x + 1, y + 26, 4, C_CREME);
    gfx->fillRect(x + 6, y + 22, 5, 10, C_UI_DESTAQUE);
    gfx->drawFastHLine(x + 6, y + 24, 5, 0xC9CF);
    gfx->drawLine(x + 12, y + 23, x + 15, y + 31, C_ROXO_TELHA);
    gfx->drawLine(x + 13, y + 23, x + 16, y + 31, C_LILAS);
  }
}


inline void desenharDiscoFastH(int cx, int cy, int r, uint16_t cor) {
  if (r <= 0 || cx + r < 0 || cx - r >= 240 || cy + r < 0 || cy - r >= 240) return;
  int r2 = r * r;
  for (int dy = -r; dy <= r; dy++) {
    int y = cy + dy;
    if (y < 0 || y >= 240) continue;
    int dxMax = r;
    int target = r2 - dy * dy;
    while (dxMax * dxMax > target) dxMax--;
    int x0 = cx - dxMax;
    int x1 = cx + dxMax;
    if (x1 < 0 || x0 >= 240) continue;
    if (x0 < 0) x0 = 0;
    if (x1 >= 240) x1 = 239;
    gfx->drawFastHLine(x0, y, x1 - x0 + 1, cor);
  }
}

void desenharNuvemClima(int x, int y, int escala, int clima) {
  if (x < -40 || x > 280) return;
  uint16_t cCeu = obterCorCeuClima(clima, 0.45f);
  uint16_t cSombra = 0xC75F, cTopo = C_ESPUMA;
  uint8_t aHalo = 87, aBase = 191, aBody = 224;
  if (clima == 1) {
    cSombra = 0xEC92; cTopo = 0xFF77;
  } else if (clima == 2) {
    cSombra = 0x310C; cTopo = 0x7398;
    aHalo = 46; aBase = 119; aBody = 140;
  } else if (clima == 3) {
    cSombra = 0x7392; cTopo = 0xCE7C;
    aHalo = 102; aBase = 184; aBody = 217;
  }

  uint16_t cHalo = blendFast565(cCeu, cTopo, aHalo);
  uint16_t cBase = blendFast565(cCeu, cSombra, aBase);
  uint16_t cCorpo = blendFast565(cCeu, cTopo, aBody);
  int rC = max(3, 7 * escala / 2);
  int rR = max(3, 6 * escala / 2);
  int rL = max(2, 5 * escala / 2);
  int dxR = 8 * escala / 2;
  int dxL = 7 * escala / 2;

  // Camada externa macia translúcida via drawFastHLine + blendFast565
  desenharDiscoFastH(x, y + 1, rC + 2, cHalo);
  desenharDiscoFastH(x + dxR, y + 1, rR + 2, cHalo);
  desenharDiscoFastH(x - dxL, y + 2, rL + 2, cHalo);

  // Base sombreada suave
  desenharDiscoFastH(x, y + 2, rC, cBase);
  desenharDiscoFastH(x + dxR, y + 2, rR, cBase);
  desenharDiscoFastH(x - dxL, y + 3, rL, cBase);
  int x0Base = max(0, x - dxL - rL + 2);
  int x1Base = min(239, x + dxR + rR - 2);
  int pyBase = y + rC + 1;
  if (x1Base >= x0Base && pyBase >= 0 && pyBase < 108) {
    gfx->drawFastHLine(x0Base, pyBase, x1Base - x0Base + 1, cHalo);
  }

  // Topo fofo iluminado
  desenharDiscoFastH(x, y, rC, cCorpo);
  desenharDiscoFastH(x + dxR, y, rR, cCorpo);
  desenharDiscoFastH(x - dxL, y + 1, rL, cCorpo);
  desenharDiscoFastH(x - 1, y - 2, max(2, rC - 2), cTopo);
  desenharDiscoFastH(x + dxR - 1, y - 1, max(2, rR - 2), cTopo);
}

void desenharNuvem(int x, int y, int escala) {
  desenharNuvemClima(x, y, escala, 0);
}

void desenharLinhaPontilhada(int x0, int y0, int x1, int y1, uint16_t cor) {
  float dx = x1 - x0;
  float dy = y1 - y0;
  float dist = sqrt(dx * dx + dy * dy);
  int passos = (int)(dist / 7.0);
  if (passos < 1) passos = 1;
  for (int i = 1; i < passos; i++) {
    int px = x0 + (int)(dx * i / passos);
    int py = y0 + (int)(dy * i / passos);
    gfx->fillCircle(px, py, 2, cor);
  }
}

void desenharEstrelinhaMapa(int cx, int cy) {
  // Estrelinha amarela com contorno âmbar usando drawPixel
  gfx->drawPixel(cx, cy - 4, 0xB3C3);
  gfx->drawPixel(cx - 1, cy - 3, 0xB3C3);
  gfx->drawPixel(cx + 1, cy - 3, 0xB3C3);
  gfx->drawPixel(cx - 3, cy - 2, 0xB3C3);
  gfx->drawPixel(cx + 3, cy - 2, 0xB3C3);
  gfx->drawPixel(cx - 4, cy - 1, 0xB3C3);
  gfx->drawPixel(cx + 4, cy - 1, 0xB3C3);
  gfx->drawPixel(cx - 3, cy, 0xB3C3);
  gfx->drawPixel(cx + 3, cy, 0xB3C3);
  gfx->drawPixel(cx - 3, cy + 2, 0xB3C3);
  gfx->drawPixel(cx + 3, cy + 2, 0xB3C3);
  gfx->drawPixel(cx, cy + 2, 0xB3C3);

  gfx->drawPixel(cx, cy - 3, C_AMARELO_LUZ);
  gfx->fillRect(cx - 1, cy - 2, 3, 2, C_AMARELO_LUZ);
  gfx->fillRect(cx - 3, cy - 1, 7, 1, C_AMARELO_LUZ);
  gfx->fillRect(cx - 2, cy, 5, 1, C_OURO);
  gfx->drawPixel(cx - 2, cy + 1, C_AMARELO_LUZ);
  gfx->drawPixel(cx - 1, cy + 1, C_OURO);
  gfx->drawPixel(cx + 1, cy + 1, C_OURO);
  gfx->drawPixel(cx + 2, cy + 1, C_AMARELO_LUZ);
  gfx->drawPixel(cx, cy - 1, C_ESPUMA);
}

void desenharMiniCasinha(int cx, int cy, uint16_t corTelhado, int tipo, bool selecionada) {
  if (selecionada) {
    gfx->fillCircle(cx, cy - 2, 16, C_UI_DESTAQUE);
    gfx->drawCircle(cx, cy - 2, 17, C_ROSA_CHQ);
    gfx->drawCircle(cx, cy - 2, 18, 0xC9CF);
  }

  gfx->fillEllipse(cx, cy + 9, 10, 4, 0xAD78);

  if (tipo == 4) {
    // Tendinha fofa de circo/praia (Arcade) com listras rosa e ciano + estrelinha amarela
    gfx->fillRoundRect(cx - 10, cy - 3, 20, 12, 2, 0x345B);
    gfx->fillRect(cx - 8, cy - 2, 3, 9, C_ROSA_CHQ);
    gfx->fillRect(cx - 5, cy - 2, 3, 9, C_AGUA_RASA);
    gfx->fillRect(cx - 2, cy - 2, 4, 9, C_CREME);
    gfx->fillRect(cx + 2, cy - 2, 3, 9, C_AGUA_RASA);
    gfx->fillRect(cx + 5, cy - 2, 3, 9, C_ROSA_CHQ);
    gfx->fillRect(cx - 1, cy + 2, 2, 5, 0x345B);

    gfx->fillTriangle(cx - 12, cy - 2, cx + 12, cy - 2, cx, cy - 12, 0x345B);
    gfx->fillTriangle(cx - 10, cy - 3, cx + 10, cy - 3, cx, cy - 10, C_AGUA_RASA);
    gfx->fillTriangle(cx - 4, cy - 3, cx + 4, cy - 3, cx, cy - 10, C_ROSA_CHQ);
    gfx->fillCircle(cx - 6, cy - 2, 2, C_ROSA_CHQ);
    gfx->fillCircle(cx, cy - 2, 2, C_ESPUMA);
    gfx->fillCircle(cx + 6, cy - 2, 2, C_AGUA_RASA);
    desenharEstrelinhaMapa(cx, cy - 14);
    return;
  }

  uint16_t corOutTeto = (tipo == 1) ? 0x69D5 : ((tipo == 2) ? 0x92A7 : 0xC9CF);
  gfx->fillRoundRect(cx - 9, cy - 3, 18, 12, 2, 0x8C55);
  gfx->fillRoundRect(cx - 7, cy - 2, 14, 9, 1, C_CREME);
  gfx->fillRect(cx - 2, cy + 2, 4, 5, C_UI_BORDA);

  gfx->fillTriangle(cx - 12, cy - 2, cx + 12, cy - 2, cx, cy - 12, corOutTeto);
  gfx->fillTriangle(cx - 9, cy - 3, cx + 9, cy - 3, cx, cy - 10, corTelhado);

  if (tipo == 0) {
    gfx->fillCircle(cx - 2, cy - 6, 1, C_UI_DESTAQUE);
    gfx->fillCircle(cx + 2, cy - 6, 1, C_UI_DESTAQUE);
  } else if (tipo == 1) {
    gfx->fillCircle(cx - 3, cy - 12, 2, C_ROSA_CHQ);
    gfx->fillCircle(cx + 3, cy - 12, 2, C_ROSA_CHQ);
    gfx->fillCircle(cx, cy - 12, 2, C_UI_DESTAQUE);
  } else if (tipo == 2) {
    gfx->fillRect(cx - 6, cy + 1, 3, 3, C_AMARELO_LUZ);
    gfx->fillRect(cx + 3, cy + 1, 3, 3, C_AMARELO_LUZ);
  } else if (tipo == 3) {
    gfx->fillRect(cx - 7, cy - 2, 3, 3, C_ESPUMA);
    gfx->fillRect(cx - 1, cy - 2, 3, 3, C_ESPUMA);
    gfx->fillRect(cx + 5, cy - 2, 2, 3, C_ESPUMA);
  }
}


int obterCocoMaisProximo(float &distOut) {
  int melhor = -1;
  float minD = 9999.0f;
  for (int i = 0; i < 3; i++) {
    if (cocoSlot[i]) {
      float d = fabs(petX - (float)cocosPosX[i]);
      if (d < minD) {
        minD = d;
        melhor = i;
      }
    }
  }
  distOut = minD;
  return melhor;
}

int obterPrimeiroCocoAtivo() {
  for (int i = 0; i < 3; i++) {
    if (cocoSlot[i]) return i;
  }
  return -1;
}

void adicionarUmCoco(unsigned long agora) {
  if (qtdCocos >= 3) return;
  for (int i = 0; i < 3; i++) {
    if (!cocoSlot[i]) {
      cocoSlot[i] = true;
      qtdCocos++;
      break;
    }
  }
  if (!sujeiraAtiva) {
    sujeiraAtiva = true;
    tempoComSujeira = 0;
    timerSujeira = agora;
  }
}

void limparCocoSlot(int idx) {
  if (idx < 0 || idx >= 3 || !cocoSlot[idx]) return;
  cocoSlot[idx] = false;
  if (qtdCocos > 0) qtdCocos--;
  tempoCom3Cocos = 0;
  animLimpaCocoX = cocosPosX[idx];
  animLimpaCocoY = cocosPosY[idx];
  animLimpaCocoTimer = 14;
  moedas += 5;
  ultimaMoedaGanha = 5;
  animMoeda = 15;
  ganharXP(10);
  salvarProgresso();
}

int obterEstacaoProximaQuarto() {
  int melhor = -1;
  float menorDist = 20.0f;
  for (int i = 0; i < 5; i++) {
    float d = fabs(petX - (float)estacoesQuartoX[i]);
    if (d <= menorDist) {
      menorDist = d;
      melhor = i;
    }
  }

  float dBan = fabs(petX - banheiraX);
  float dCoco = 9999.0f;
  int cProx = obterCocoMaisProximo(dCoco);

  // Prioridade sobre a banheira se o pet estiver mais perto do cocô (<= 24px)
  if (cProx >= 0 && dCoco <= 24.0f && (dBan > 24.0f || dCoco <= dBan) && dCoco <= menorDist + 4.0f) {
    melhor = 6;
  } else if (dBan <= 24.0f && dBan <= menorDist) {
    melhor = 5;
  }
  return melhor;
}

int proximoMenuQuarto(int atual) {
  if (atual == 5) {
    return (qtdCocos > 0) ? 6 : 0;
  }
  if (atual >= 6) return 0;
  return atual + 1;
}

float obterDestinoEstacaoQuarto(int est) {
  if (est == 6) {
    int cIdx = obterPrimeiroCocoAtivo();
    return (cIdx >= 0) ? (float)cocosPosX[cIdx] : banheiraX;
  }
  if (est == 5) return banheiraX;
  return (float)estacoesQuartoX[constrain(est, 0, 4)];
}

int obterPredioProximoIlha() {
  int melhor = -1;
  float menorDist = 28.0f;
  for (int i = 0; i < 5; i++) {
    float d = fabs(petIlhaX - (float)locaisIlhaX[i]);
    if (d <= menorDist) {
      menorDist = d;
      melhor = i;
    }
  }
  return melhor;
}

// Retorna 0..4 (Prédio), 10 (NPC ! OI), 11 (Concha ! PEGAR), ou -1
int obterAlvoInteracaoIlha() {
  int predio = -1;
  float dDoor = 9999.0f;
  for (int i = 0; i < 5; i++) {
    float d = fabs(petIlhaX - (float)locaisIlhaX[i]);
    if (d <= 28.0f && d < dDoor) {
      dDoor = d;
      predio = i;
    }
  }
  float dConcha = conchaAtiva ? fabs(petIlhaX - conchaX) : 9999.0f;
  float dNpc = (npcAtivo && animNpcTimer <= 0.0f) ? fabs(petIlhaX - npcX) : 9999.0f;

  if (conchaAtiva && dConcha <= 24.0f && (predio < 0 || dConcha <= dDoor)) return 11;
  if (predio >= 0 && !(npcAtivo && animNpcTimer <= 0.0f && dNpc < dDoor)) return predio;
  if (npcAtivo && animNpcTimer <= 0.0f && dNpc <= 36.0f) return 10;
  return -1;
}

void desenharBalaoMola(int petCenterX, int petTopY, int balaoId, const char *texto) {
  if (balaoId < 0) {
    ultimoBalaoId = -1;
    return;
  }
  if (balaoId != ultimoBalaoId) {
    ultimoBalaoId = balaoId;
    balaoMolaT = 0.0f;
  }
  if (balaoMolaT < 1.0f) {
    balaoMolaT = min(1.0f, balaoMolaT + 0.14f);
  }

  float mola = 1.0f - cos(balaoMolaT * 3.14159f * 2.2f) * exp(-balaoMolaT * 3.8f);
  float bob = sin(animBounce * 0.7f) * 2.0f;
  int len = strlen(texto);
  int wFull = max(56, len * 6 + 14);
  int wAnim = max(20, (int)(wFull * min(1.18f, max(0.35f, mola))));
  int hAnim = 18;

  int bx = petCenterX - (wAnim / 2);
  if (bx < 34) bx = 34;
  if (bx + wAnim > 206) bx = 206 - wAnim;

  int by = petTopY - 24 - (int)(mola * 6.0f) + (int)bob;
  if (by < 44) by = 44;

  int tipX = constrain(petCenterX, bx + 7, bx + wAnim - 7);
  gfx->fillTriangle(tipX - 4, by + hAnim - 1, tipX + 4, by + hAnim - 1, tipX, by + hAnim + 5, 0xB3C3);
  gfx->fillRoundRect(bx, by, wAnim, hAnim, 7, 0xB3C3);
  gfx->fillRoundRect(bx + 2, by + 2, wAnim - 4, hAnim - 4, 5, C_AMARELO_LUZ);
  gfx->fillRect(bx + 5, by + 3, max(2, wAnim - 10), 2, C_ESPUMA);
  gfx->fillTriangle(tipX - 2, by + hAnim - 2, tipX + 2, by + hAnim - 2, tipX, by + hAnim + 3, C_AMARELO_LUZ);

  if (balaoMolaT >= 0.22f) {
    gfx->setTextColor(0x81E3);
    gfx->setTextSize(1);
    gfx->setCursor(bx + (wAnim - len * 6) / 2, by + 6);
    gfx->print(texto);
  }
}

void desenharParedesLaterais3D(int idParede, bool noite, int camX) {
  // Perspectiva de 1 ponto nas paredes laterais do Quarto (100% inteira com drawFastVLine)
  // Quina esquerda: world x = 48; Quina direita: world x = 192; d = 0..48
  uint16_t corQuina    = noite ? 0x18C7 : ((idParede == 1) ? 0xD509 : ((idParede == 2) ? 0xBD5A : C_UI_BORDA));
  uint16_t corCanto    = noite ? 0x18C7 : ((idParede == 1) ? 0xFF36 : ((idParede == 2) ? 0xE6BD : 0xF5B8));
  uint16_t corRodape   = noite ? 0x3191 : ((idParede == 1) ? C_AREIA : ((idParede == 2) ? C_LILAS : C_UI_BORDA));
  uint16_t corRodLuz   = noite ? 0x4A6E : C_ESPUMA;
  uint16_t corRodOut   = noite ? 0x18C7 : ((idParede == 1) ? 0xD509 : ((idParede == 2) ? 0xBD5A : 0xC9CF));

  for (int lado = 0; lado < 2; lado++) {
    int wxStart = (lado == 0) ? 0 : 192;
    int wxEnd   = (lado == 0) ? 48 : 240;
    for (int wx = wxStart; wx < wxEnd; wx++) {
      int sx = wx - camX;
      if (sx < 0 || sx >= 240) continue;
      int d = (lado == 0) ? (48 - wx) : (wx - 192);
      int yBot  = 136 + (d * 30) / 48;
      int yBase = yBot - 4;
      int yTop  = 40 - (d * 30) / 48;
      int hCol  = yBase - yTop;
      int colProf = (d < 8) ? 0 : ((d < 18) ? 1 : ((d < 32) ? 2 : 3));
      bool seamV = (d == 8 || d == 18 || d == 32);

      if (noite || idParede == 0) {
        // Listras verticais em perspectiva (encaixam paridade nas quinas: esq col=0 -> par!=0; dir col=17 -> par==0)
        bool par = (lado == 0) ? ((colProf & 1) != 0) : ((colProf & 1) == 0);
        uint16_t corFaixa = noite ? (par ? 0x3191 : 0x212B) : (par ? C_UI_FUNDO : C_UI_DESTAQUE);
        gfx->drawFastVLine(sx, 40, yBase - 40, corFaixa);
        if (!noite) {
          int yCrown = yTop + 1;
          if (yCrown >= 40 && yCrown < yBase) gfx->drawPixel(sx, yCrown, C_ESPUMA);
        }
      } else if (idParede == 1) {
        // Poá amarelo sobre fundo creme em perspectiva alinhado às 5 fileiras do fundo
        gfx->drawFastVLine(sx, 40, yBase - 40, C_CREME);
        int dotR = (colProf == 0) ? 2 : ((colProf == 1) ? 3 : 4);
        int dCenter = (colProf == 0) ? 4 : ((colProf == 1) ? 13 : ((colProf == 2) ? 25 : 40));
        if (abs(d - dCenter) <= dotR) {
          for (int r = 0; r < 5; r++) {
            if (((colProf + r) & 1) != 0) continue;
            int ry0 = yTop + (r * hCol) / 5;
            int ry1 = yTop + ((r + 1) * hCol) / 5;
            int yMid = (ry0 + ry1) / 2;
            if (yMid - dotR >= 41 && yMid + dotR < yBase) {
              int absDx = abs(d - dCenter);
              int hw = (absDx == 0) ? dotR : max(0, dotR - (absDx + 1) / 2);
              gfx->drawFastVLine(sx, yMid - hw, hw * 2 + 1, C_AMARELO_LUZ);
              if (absDx <= 1 && yMid >= 42 && yMid < yBase - 1) {
                gfx->drawPixel(sx, yMid, C_AREIA);
                if (hw >= 1) gfx->drawPixel(sx, yMid - 1, C_CREME);
              }
            }
          }
        }
      } else {
        // Tijolinho lavanda: N=6 fileiras convergindo para o ponto de fuga com relevo sutil
        for (int r = 0; r < 6; r++) {
          int ry0 = yTop + (r * hCol) / 6;
          int ry1 = yTop + ((r + 1) * hCol) / 6;
          int drawY0 = max(40, ry0);
          int drawY1 = min(yBase, ry1);
          if (drawY1 <= drawY0) continue;
          bool juntaV = seamV && (((colProf + r) & 1) == 0);
          gfx->drawFastVLine(sx, drawY0, drawY1 - drawY0, juntaV ? C_LILAS : C_LAVANDA_2);
          if (ry0 >= 40 && ry0 < yBase) gfx->drawPixel(sx, ry0, C_LILAS);
          if (ry0 + 1 >= 40 && ry0 + 1 < drawY1 && !juntaV) gfx->drawPixel(sx, ry0 + 1, C_ESPUMA);
        }
      }

      // Sombreamento sutil de canto na própria família de cor da parede (zero dithering roxo)
      if (d > 0 && d <= 4) {
        for (int y = 40 + ((d + 1) & 1); y < yBase; y += 2) {
          if (d <= 2 || ((wx + y) & 1) == 0) gfx->drawPixel(sx, y, corCanto);
        }
      }
      // Rodapé com moldura acompanhando exatamente yBot(x) diagonal
      gfx->drawPixel(sx, yBase, corRodLuz);
      gfx->drawFastVLine(sx, yBase + 1, 2, corRodape);
      gfx->drawPixel(sx, yBot - 1, corRodOut);
    }
  }

  int c1 = 48 - camX;
  int c2 = 191 - camX;
  if (c1 >= 0 && c1 < 240) gfx->drawFastVLine(c1, 40, 96, corQuina);
  if (c2 >= 0 && c2 < 240) gfx->drawFastVLine(c2, 40, 96, corQuina);
}

void desenharChaoPerspectiva3D(int idChao, bool noite, int camX) {
  for (int y = 136; y < 240; y++) {
    int xLw = (y < 166) ? (48 - ((y - 136) * 48) / 30) : 0;
    int xRw = (y < 166) ? (192 + ((y - 136) * 48) / 30) : 240;
    int xL = max(0, xLw - camX);
    int xR = min(240, xRw - camX);
    int w = xR - xL;
    if (w <= 0) continue;

    if (noite) {
      gfx->fillRect(xL, y, w, 1, 0x41B0);
    } else if (idChao == 0) {
      gfx->fillRect(xL, y, w, 1, C_LILAS_PISO);
      if (y < 154) {
        for (int x = xL + (((xL + camX) ^ y) & 1); x < xR; x += 2) {
          int wx = x + camX;
          if (y < 144 || ((wx + y) % 4 == 0)) gfx->drawPixel(x, y, C_LILAS);
        }
      }
    } else if (idChao == 1) {
      gfx->fillRect(xL, y, w, 1, C_MADEIRA_CLARA);
      if (y == 143 || y == 152 || y == 164 || y == 179 || y == 198 || y == 221) {
        gfx->fillRect(xL, y, w, 1, C_MADEIRA_LINHA);
      }
    } else {
      // Xadrez em perspectiva de 1 ponto 100% em matemática inteira (zero float)
      int dy = y - 102;
      int tileZ = 290 / dy;
      int tileW = max(8, (12 * dy) / 34);
      int offset0 = 20 * tileW;
      for (int x = xL; x < xR; ) {
        int wx = x + camX;
        int shifted = (wx - 120) + offset0;
        int tileX = shifted / tileW;
        int nextX = (120 - camX) + (tileX + 1) * tileW - offset0;
        if (nextX <= x) nextX = x + 1;
        if (nextX > xR) nextX = xR;
        bool par = ((tileX + tileZ) & 1) == 0;
        gfx->fillRect(x, y, nextX - x, 1, par ? C_UI_FUNDO : C_ESPUMA);
        x = nextX;
      }
    }

    if (y < 143) {
      uint16_t corAo = noite ? 0x212B : ((idChao == 1) ? 0xC465 : ((idChao == 2) ? 0xF5B8 : 0xD597));
      for (int x = xL + (((xL + camX) ^ y) & 1); x < xR; x += 2) {
        int wx = x + camX;
        if (y < 139 || ((wx & 3) == 0)) {
          gfx->drawPixel(x, y, corAo);
        }
      }
    }
  }

  // Linhas radiais de tábuas de madeira convergindo ao ponto de fuga (120 - camX, 95)
  if (!noite && idChao == 1) {
    int minX = 0 - camX;
    for (int col = -3; col <= 3; col++) {
      int xTop = 120 + col * 24 - camX;
      int xBot = 120 + col * 62 - camX;
      int yBot = 239;
      if (xTop < minX && xBot < minX) continue;
      if (xBot < minX && xTop != xBot) {
        int dyClip = ((minX - xTop) * (239 - 136)) / (xBot - xTop);
        xBot = minX;
        yBot = 136 + dyClip;
      }
      gfx->drawLine(xTop, 136, xBot, yBot, C_MADEIRA_LINHA);
    }
  }
}

void desenharMesaParam(int cx, int cy, const ItemCatalogo &it, bool ehPreview = false) {
  bool emQuarto = !ehPreview && (cenaAtual == CENA_QUARTO);
  uint16_t corSom = (emQuarto && dormindo) ? 0x212B : ((emQuarto && movelEquipado[1] == 1) ? C_MADEIRA_LINHA : ((emQuarto && movelEquipado[1] == 2) ? 0xDCB6 : 0xAD78));
  uint16_t cOut  = it.corContorno;
  uint16_t cBase = it.corBase;
  uint16_t cSec  = it.corSec;
  uint16_t cLuz  = blendFast565(cBase, C_ESPUMA, 105);
  uint16_t cSomb = blendFast565(cBase, cOut, 95);

  if (!ehPreview) {
    desenharSombraDither3D(cx, cy + 16, 17, 5, corSom);
  }

  // Pé / base comum mantendo EXATAMENTE a altura do tampo em (cx, cy - 1)
  if (it.silhueta == SIL_0) {
    // 0: Redonda c/ Toalhinha rendada
    gfx->fillRoundRect(cx - 4, cy + 2, 8, 14, 2, 0x92A7);
    gfx->fillRect(cx - 2, cy + 3, 4, 12, C_MADEIRA_CLARA);
    gfx->drawFastVLine(cx - 2, cy + 3, 12, 0xF6D5);
    gfx->fillEllipse(cx, cy + 15, 10, 3, 0x92A7);
    gfx->fillEllipse(cx, cy + 15, 8, 2, C_MADEIRA_CLARA);

    gfx->fillEllipse(cx, cy + 2, 20, 8, 0x92A7);
    gfx->fillEllipse(cx, cy + 1, 18, 7, cSec);
    gfx->fillEllipse(cx, cy - 1, 20, 7, cOut);
    gfx->fillEllipse(cx, cy - 1, 18, 6, cBase);
    gfx->fillEllipse(cx, cy - 2, 16, 5, C_ESPUMA);
    gfx->drawFastHLine(cx - 10, cy - 6, 20, cLuz);
    for (int dx = -14; dx <= 14; dx += 7) {
      gfx->drawPixel(cx + dx, cy + 4, C_ESPUMA);
      if (abs(dx) <= 7) gfx->drawPixel(cx + dx + 3, cy + 5, cOut);
    }
    desenharDetalheEmblema(cx, cy + 4, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_1) {
    // 1: Madeira Clássica Torneada (tampo chanfrado + saia + pé torneado)
    gfx->fillRoundRect(cx - 4, cy + 2, 8, 14, 2, cOut);
    gfx->fillRect(cx - 2, cy + 3, 4, 12, cBase);
    gfx->drawFastVLine(cx - 2, cy + 3, 12, cLuz);
    gfx->fillRoundRect(cx - 4, cy + 8, 8, 2, 1, cSec);
    gfx->fillEllipse(cx, cy + 15, 11, 3, cOut);
    gfx->fillEllipse(cx, cy + 15, 9, 2, cBase);

    gfx->fillEllipse(cx, cy + 2, 20, 8, cOut);
    gfx->fillEllipse(cx, cy + 1, 18, 7, cSomb);
    gfx->fillEllipse(cx, cy - 1, 20, 7, cOut);
    gfx->fillEllipse(cx, cy - 1, 18, 6, cBase);
    gfx->fillEllipse(cx, cy - 2, 14, 4, cLuz);
    gfx->drawFastHLine(cx - 8, cy - 5, 16, C_ESPUMA);
    desenharDetalheEmblema(cx, cy + 5, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_2) {
    // 2: Mesa Nuvem (tampo fofinho recortado em nuvem + perninhas pastel)
    gfx->fillRoundRect(cx - 10, cy + 3, 5, 13, 2, cOut);
    gfx->fillRect(cx - 9, cy + 4, 3, 11, cLuz);
    gfx->fillRoundRect(cx + 5, cy + 3, 5, 13, 2, cOut);
    gfx->fillRect(cx + 6, cy + 4, 3, 11, cLuz);
    gfx->fillRoundRect(cx - 8, cy + 8, 16, 3, 1, cSec);

    gfx->fillCircle(cx - 12, cy, 7, cOut);
    gfx->fillCircle(cx + 12, cy, 7, cOut);
    gfx->fillCircle(cx, cy - 2, 10, cOut);
    gfx->fillEllipse(cx, cy, 19, 7, cOut);
    gfx->fillCircle(cx - 12, cy, 5, cBase);
    gfx->fillCircle(cx + 12, cy, 5, cBase);
    gfx->fillCircle(cx, cy - 2, 8, cLuz);
    gfx->fillEllipse(cx, cy - 1, 17, 5, cBase);
    gfx->fillEllipse(cx, cy - 2, 13, 3, C_ESPUMA);
    desenharDetalheEmblema(cx, cy + 4, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_3) {
    // 3: Mesa Flor / Pétala (tampo em pétalas + haste com folhinha)
    gfx->fillRoundRect(cx - 3, cy + 2, 6, 14, 2, 0x2C4A);
    gfx->fillRect(cx - 2, cy + 3, 4, 12, C_GRAMA_LUZ);
    gfx->fillEllipse(cx - 6, cy + 10, 5, 2, 0x2C4A);
    gfx->fillEllipse(cx - 6, cy + 10, 4, 1, C_GRAMA_LUZ);
    gfx->fillEllipse(cx, cy + 15, 10, 3, 0x2C4A);
    gfx->fillEllipse(cx, cy + 15, 8, 2, C_GRAMA_LUZ);

    for (int k = -2; k <= 2; k++) {
      int px = cx + k * 7;
      int py = cy + ((abs(k) == 2) ? 1 : ((k == 0) ? -2 : 0));
      gfx->fillCircle(px, py, 7, cOut);
      gfx->fillCircle(px, py, 5, cBase);
    }
    gfx->fillEllipse(cx, cy - 1, 17, 6, cBase);
    gfx->fillEllipse(cx, cy - 2, 12, 4, cLuz);
    desenharDetalheEmblema(cx, cy + 4, it.detalhe, cBase, cSec, cOut);
  } else {
    // 4: Mesa Coração (tampo formato coração + arco central)
    gfx->fillRoundRect(cx - 9, cy + 3, 4, 13, 2, cOut);
    gfx->fillRoundRect(cx + 5, cy + 3, 4, 13, 2, cOut);
    gfx->fillRect(cx - 8, cy + 4, 2, 11, cLuz);
    gfx->fillRect(cx + 6, cy + 4, 2, 11, cLuz);
    gfx->fillRoundRect(cx - 9, cy + 13, 18, 3, 1, cOut);

    gfx->fillCircle(cx - 9, cy - 2, 9, cOut);
    gfx->fillCircle(cx + 9, cy - 2, 9, cOut);
    gfx->fillTriangle(cx - 18, cy, cx + 18, cy, cx, cy + 8, cOut);
    gfx->fillCircle(cx - 9, cy - 2, 7, cBase);
    gfx->fillCircle(cx + 9, cy - 2, 7, cBase);
    gfx->fillTriangle(cx - 16, cy, cx + 16, cy, cx, cy + 6, cBase);
    gfx->fillEllipse(cx, cy - 2, 13, 4, cLuz);
    desenharDetalheEmblema(cx, cy + 4, it.detalhe, cBase, cSec, cOut);
  }
}

void desenharMesaComida3D(int cx, int cy) {
  ItemCatalogo it;
  if (buscarItemMoveis(CAT_SALA_MESA, mesaEquipado, it)) {
    desenharMesaParam(cx, cy, it, false);
  }

  // Prato de porcelana + comida 16x16 exatamente em (cx - 8, cy - 17)
  gfx->fillEllipse(cx, cy - 3, 11, 4, 0xDB96);
  gfx->fillEllipse(cx, cy - 3, 9, 2, C_CREME);
  gfx->drawFastHLine(cx - 6, cy - 4, 5, C_ESPUMA);
  desenharSpriteComida(constrain(comidaAtual, 0, TOTAL_COMIDAS - 1), cx - 8, cy - 17, 1);
}

void desenharArmarioParam(int cx, int groundY, const ItemCatalogo &it, bool ehPreview = false) {
  bool emQuarto = !ehPreview && (cenaAtual == CENA_QUARTO);
  uint16_t corSom = (emQuarto && dormindo) ? 0x212B : ((emQuarto && movelEquipado[1] == 1) ? C_MADEIRA_LINHA : ((emQuarto && movelEquipado[1] == 2) ? 0xDCB6 : 0xAD78));
  uint16_t cOut  = it.corContorno;
  uint16_t cBase = it.corBase;
  uint16_t cSec  = it.corSec;
  uint16_t cLuz  = blendFast565(cBase, C_ESPUMA, 105);
  uint16_t cSomb = blendFast565(cBase, cOut, 90);
  int cy = groundY - 25;

  if (!ehPreview) {
    desenharSombraDither3D(cx + 2, groundY, 19, 4, corSom);
  }

  // Pezinhos torneados apoiados em groundY
  gfx->fillCircle(cx - 10, groundY - 1, 2, cOut);
  gfx->fillCircle(cx + 8, groundY - 1, 2, cOut);
  gfx->drawPixel(cx - 10, groundY - 2, cSec);
  gfx->drawPixel(cx + 8, groundY - 2, cSec);

  // Profundidade lateral direita 3D
  gfx->fillRoundRect(cx + 9, cy - 20, 9, 44, 2, cOut);
  gfx->fillRect(cx + 11, cy - 18, 5, 40, cSomb);
  gfx->drawFastVLine(cx + 11, cy - 18, 40, cBase);

  if (it.silhueta == SIL_0) {
    // 0: Guarda-Roupa 2 Portas clássico
    gfx->fillRoundRect(cx - 14, cy - 22, 26, 47, 4, cOut);
    gfx->fillRoundRect(cx - 12, cy - 20, 22, 43, 3, cBase);
    gfx->drawFastVLine(cx - 12, cy - 19, 41, C_ESPUMA);

    gfx->fillRoundRect(cx - 15, cy - 24, 28, 7, 3, cOut);
    gfx->fillRoundRect(cx - 13, cy - 23, 24, 4, 2, cSec);
    gfx->drawFastHLine(cx - 11, cy - 23, 20, cLuz);

    gfx->fillRoundRect(cx - 10, cy - 14, 8, 28, 2, cOut);
    gfx->fillRoundRect(cx, cy - 14, 8, 28, 2, cOut);
    gfx->fillRect(cx - 9, cy - 13, 6, 26, cLuz);
    gfx->fillRect(cx + 1, cy - 13, 6, 26, cLuz);
    gfx->fillCircle(cx - 3, cy, 2, 0xB3C3);
    gfx->fillCircle(cx + 2, cy, 2, 0xB3C3);
    gfx->drawPixel(cx - 3, cy, C_AMARELO_LUZ);
    gfx->drawPixel(cx + 2, cy, C_AMARELO_LUZ);

    gfx->fillRoundRect(cx - 10, cy + 16, 18, 5, 2, cOut);
    gfx->fillRect(cx - 9, cy + 17, 16, 3, cSec);
    gfx->fillRect(cx - 3, cy + 18, 4, 1, C_AMARELO_LUZ);
    desenharDetalheEmblema(cx - 1, cy - 25, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_1) {
    // 1: Estante Aberta c/ Livros e Mini Pelúcia
    gfx->fillRoundRect(cx - 14, cy - 22, 26, 47, 4, cOut);
    gfx->fillRoundRect(cx - 12, cy - 20, 22, 43, 3, cBase);
    gfx->fillRect(cx - 10, cy - 17, 18, 12, cSomb);
    gfx->fillRect(cx - 10, cy - 2, 18, 13, cSomb);
    // Prateleira superior: livrinhos coloridos
    gfx->fillRect(cx - 9, cy - 16, 4, 11, C_ROSA_CHQ);
    gfx->fillRect(cx - 4, cy - 15, 4, 10, C_AMARELO_LUZ);
    gfx->fillRect(cx + 1, cy - 16, 4, 11, C_AGUA_RASA);
    gfx->fillRect(cx - 9, cy - 14, 4, 1, C_ESPUMA);
    gfx->fillRect(cx + 1, cy - 14, 4, 1, C_ESPUMA);
    // Prateleira do meio: mini pelúcia fofa + vasinho
    gfx->fillCircle(cx - 4, cy + 6, 4, cOut);
    gfx->fillCircle(cx - 7, cy + 3, 2, cOut);
    gfx->fillCircle(cx - 1, cy + 3, 2, cOut);
    gfx->fillCircle(cx - 4, cy + 6, 3, cSec);
    gfx->fillCircle(cx - 7, cy + 3, 1, cSec);
    gfx->fillCircle(cx - 1, cy + 3, 1, cSec);
    gfx->fillRect(cx + 2, cy + 5, 5, 6, C_GRAMA_LUZ);
    // Gaveta inferior
    gfx->fillRoundRect(cx - 10, cy + 14, 18, 7, 2, cOut);
    gfx->fillRect(cx - 9, cy + 15, 16, 5, cLuz);
    gfx->fillRect(cx - 3, cy + 17, 4, 1, C_AMARELO_LUZ);
    desenharDetalheEmblema(cx - 1, cy - 23, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_2) {
    // 2: Cômoda / Penteadeira c/ Espelhinho oval no topo
    gfx->fillRoundRect(cx - 14, cy - 4, 26, 29, 4, cOut);
    gfx->fillRoundRect(cx - 12, cy - 2, 22, 25, 3, cBase);
    // Espelhinho oval superior
    gfx->fillEllipse(cx - 1, cy - 14, 10, 11, cOut);
    gfx->fillEllipse(cx - 1, cy - 14, 8, 9, cSec);
    gfx->fillEllipse(cx - 1, cy - 14, 6, 7, C_CEU_PASTEL_3);
    gfx->drawLine(cx - 4, cy - 17, cx + 1, cy - 12, C_ESPUMA);
    // Mini frasco na bancada
    gfx->fillRect(cx + 5, cy - 7, 4, 4, C_ROSA_CHQ);
    // 3 Gavetas frontais
    for (int g = 0; g < 3; g++) {
      int gy = cy + 1 + g * 7;
      gfx->fillRoundRect(cx - 10, gy, 18, 6, 2, cOut);
      gfx->fillRect(cx - 9, gy + 1, 16, 4, cLuz);
      gfx->fillCircle(cx - 1, gy + 3, 1, cSec);
    }
    desenharDetalheEmblema(cx - 1, cy - 25, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_3) {
    // 3: Armário Arco Princesa
    gfx->fillCircle(cx - 1, cy - 14, 13, cOut);
    gfx->fillRoundRect(cx - 14, cy - 14, 26, 39, 4, cOut);
    gfx->fillCircle(cx - 1, cy - 14, 11, cBase);
    gfx->fillRoundRect(cx - 12, cy - 14, 22, 37, 3, cBase);
    gfx->drawFastVLine(cx - 12, cy - 13, 35, C_ESPUMA);
    // Portas em arco
    gfx->fillRoundRect(cx - 10, cy - 13, 8, 28, 3, cOut);
    gfx->fillRoundRect(cx, cy - 13, 8, 28, 3, cOut);
    gfx->fillRect(cx - 9, cy - 11, 6, 25, cLuz);
    gfx->fillRect(cx + 1, cy - 11, 6, 25, cLuz);
    gfx->fillCircle(cx - 3, cy + 2, 2, 0xB3C3);
    gfx->fillCircle(cx + 2, cy + 2, 2, 0xB3C3);
    gfx->drawFastHLine(cx - 10, cy + 17, 18, cSec);
    desenharDetalheEmblema(cx - 1, cy - 23, (it.detalhe == DET_NENHUM) ? DET_ESTRELA : it.detalhe, cBase, cSec, cOut);
  } else {
    // 4: Armário Gatinho c/ Orelhas no topo
    gfx->fillTriangle(cx - 13, cy - 18, cx - 10, cy - 29, cx - 2, cy - 21, cOut);
    gfx->fillTriangle(cx + 11, cy - 18, cx + 8, cy - 29, cx, cy - 21, cOut);
    gfx->fillTriangle(cx - 11, cy - 19, cx - 9, cy - 26, cx - 4, cy - 21, cBase);
    gfx->fillTriangle(cx + 9, cy - 19, cx + 7, cy - 26, cx + 2, cy - 21, cBase);
    gfx->fillTriangle(cx - 10, cy - 20, cx - 9, cy - 24, cx - 6, cy - 21, cSec);
    gfx->fillTriangle(cx + 8, cy - 20, cx + 7, cy - 24, cx + 4, cy - 21, cSec);

    gfx->fillRoundRect(cx - 14, cy - 21, 26, 46, 5, cOut);
    gfx->fillRoundRect(cx - 12, cy - 19, 22, 42, 4, cBase);
    // Olhinhos e narizinho suaves no topo + portinhas
    gfx->drawPixel(cx - 6, cy - 15, cOut);
    gfx->drawPixel(cx + 4, cy - 15, cOut);
    gfx->drawPixel(cx - 1, cy - 14, C_ROSA_CHQ);

    gfx->fillRoundRect(cx - 10, cy - 9, 8, 23, 2, cOut);
    gfx->fillRoundRect(cx, cy - 9, 8, 23, 2, cOut);
    gfx->fillRect(cx - 9, cy - 8, 6, 21, cLuz);
    gfx->fillRect(cx + 1, cy - 8, 6, 21, cLuz);
    gfx->fillCircle(cx - 3, cy + 2, 1, cSec);
    gfx->fillCircle(cx + 2, cy + 2, 1, cSec);
    gfx->fillRoundRect(cx - 10, cy + 16, 18, 5, 2, cOut);
    gfx->fillRect(cx - 9, cy + 17, 16, 3, cSec);
    desenharDetalheEmblema(cx - 1, cy - 21, it.detalhe, cBase, cSec, cOut);
  }
}

void desenharGuardaRoupa3D(int cx, int cy) {
  ItemCatalogo it;
  if (buscarItemMoveis(CAT_SALA_ARMARIO, armarioEquipado, it)) {
    desenharArmarioParam(cx, cy + 25, it, false);
  }
}

void desenharPortaArredondada3D(int x, int y) {
  // Alinhada à inclinação real da parede direita (yBot: y+31 na esq -> y+46 na dir)
  uint16_t corOutPorta = 0x5DF3;
  gfx->fillTriangle(x, y, x + 24, y + 6, x + 24, y + 46, corOutPorta);
  gfx->fillTriangle(x, y, x + 24, y + 46, x, y + 31, corOutPorta);
  gfx->fillCircle(x + 12, y + 3, 12, corOutPorta);

  gfx->fillTriangle(x + 1, y + 1, x + 22, y + 7, x + 22, y + 44, C_MENTA_1);
  gfx->fillTriangle(x + 1, y + 1, x + 22, y + 44, x + 1, y + 30, C_MENTA_1);
  gfx->fillCircle(x + 12, y + 4, 11, C_MENTA_1);

  gfx->fillTriangle(x + 3, y + 3, x + 20, y + 8, x + 20, y + 42, C_MENTA_2);
  gfx->fillTriangle(x + 3, y + 3, x + 20, y + 42, x + 3, y + 30, C_MENTA_2);
  gfx->fillCircle(x + 12, y + 5, 9, C_MENTA_2);

  // Janelinha circular com reflexo + maçaneta dourada + soleira alinhada ao chão
  gfx->fillCircle(x + 12, y + 11, 5, corOutPorta);
  gfx->fillCircle(x + 12, y + 11, 4, C_AGUA_RASA);
  gfx->drawLine(x + 10, y + 9, x + 13, y + 12, C_CEU_PASTEL_3);
  gfx->drawPixel(x + 10, y + 10, C_ESPUMA);
  gfx->fillCircle(x + 6, y + 22, 2, 0xB3C3);
  gfx->drawPixel(x + 6, y + 22, C_AMARELO_LUZ);
  gfx->drawLine(x, y + 31, x + 24, y + 46, corOutPorta);
  gfx->drawLine(x, y + 30, x + 24, y + 45, 0xEDD0);
}

void desenharBanheiraEstilo(int estilo, int cx, int cy, bool noite, bool comSombra = true) {
  if (cx < -50 || cx > 290) return;
  if (comSombra) {
    desenharSombraDither3D(cx, cy + 16, 36, 7, noite ? 0x212B : 0xAD78);
  }

  if (estilo == 1) {
    // 1: CONCHA - Concha perolada rosa-algodão (0xC9CF), frisos suaves e água menta iridescente
    uint16_t cOut = noite ? 0x69D5 : 0xC9CF;
    uint16_t cCorpo = noite ? 0x93B5 : C_ROSA_DOCE;
    uint16_t cTopo = noite ? C_LILAS : C_ESPUMA;
    gfx->fillRoundRect(cx - 16, cy + 8, 32, 7, 3, cOut);
    gfx->fillRoundRect(cx - 14, cy + 9, 28, 5, 2, cCorpo);

    for (int k = 0; k < 5; k++) {
      int sx = cx - 22 + k * 11;
      int sy = cy - 10 + abs(k - 2);
      gfx->fillCircle(sx, sy, 8, cOut);
    }
    gfx->fillRoundRect(cx - 32, cy - 6, 64, 17, 9, cOut);
    gfx->fillRoundRect(cx - 30, cy - 4, 60, 13, 8, cCorpo);
    for (int k = 0; k < 5; k++) {
      int sx = cx - 22 + k * 11;
      int sy = cy - 10 + abs(k - 2);
      gfx->fillCircle(sx, sy, 6, cTopo);
      gfx->drawFastVLine(sx, cy - 3, 10, cOut);
    }

    gfx->fillEllipse(cx, cy - 6, 30, 8, cOut);
    gfx->fillEllipse(cx, cy - 6, 28, 7, cTopo);
    gfx->fillEllipse(cx, cy - 6, 24, 5, noite ? 0x1A66 : 0x2C4A);
    gfx->fillEllipse(cx, cy - 6, 23, 4, noite ? 0x2C4A : C_MENTA_2);
    gfx->fillEllipse(cx - 4, cy - 7, 12, 2, noite ? C_MENTA_1 : C_AGUA_RASA);
    gfx->fillCircle(cx + 12, cy - 7, 2, C_ESPUMA);
    gfx->drawPixel(cx - 11, cy - 6, C_AMARELO_LUZ);
    gfx->fillCircle(cx, cy + 5, 2, cOut);
    gfx->drawPixel(cx, cy + 5, C_ESPUMA);
  } else if (estilo == 2) {
    // 2: OFURO - Tina japonesa de madeira clara/caramelo (0x92A7) com bambu e vapor animado
    uint16_t cOut = noite ? 0x6224 : 0x92A7;
    uint16_t cMad = noite ? 0x8305 : C_MADEIRA_CLARA;
    uint16_t cRim = noite ? C_AREIA_SOMBRA : C_AREIA;
    gfx->fillRoundRect(cx - 28, cy - 9, 56, 23, 8, cOut);
    gfx->fillRoundRect(cx - 26, cy - 7, 52, 19, 7, cMad);
    gfx->fillRoundRect(cx - 25, cy + 3, 50, 8, 5, noite ? 0x6224 : C_AREIA_SOMBRA);
    for (int sx = cx - 18; sx <= cx + 18; sx += 9) {
      gfx->drawFastVLine(sx, cy - 3, 13, cOut);
    }
    gfx->fillRect(cx - 26, cy - 1, 52, 2, 0xB3C3);
    gfx->drawFastHLine(cx - 25, cy - 1, 50, C_CREME_AMARELO);
    gfx->fillRect(cx - 26, cy + 5, 52, 2, 0xB3C3);
    gfx->drawFastHLine(cx - 25, cy + 5, 50, C_CREME_AMARELO);

    gfx->fillEllipse(cx, cy - 8, 28, 8, cOut);
    gfx->fillEllipse(cx, cy - 8, 26, 7, cRim);
    gfx->fillEllipse(cx, cy - 8, 22, 5, 0x345B);
    gfx->fillEllipse(cx, cy - 8, 21, 4, noite ? C_MAR_PROFUNDO : C_AGUA_RASA);
    gfx->fillEllipse(cx - 4, cy - 9, 10, 2, noite ? C_AGUA_RASA : C_CEU_PASTEL_3);

    for (int w = 0; w < 3; w++) {
      int bx = cx - 12 + w * 12;
      int rise = (int)fmod(tempoAnim * 6.0f + w * 2.0f, 6.0f);
      for (int k = 0; k < 6; k++) {
        int wx = bx + (int)round(sin(tempoAnim * 4.0f + k * 0.8f + w) * 1.4f);
        int wy = cy - 12 - k - rise;
        gfx->drawPixel(wx, wy, (k < 3) ? C_ESPUMA : C_CEU_PASTEL_3);
      }
    }
  } else if (estilo == 3) {
    // 3: NUVEM - Banheira fofinha nuvem azul-celeste/branca (0x345B) com espuma e estrelinhas
    uint16_t cOut = 0x345B;
    uint16_t cCorpo = noite ? C_NUVEM_AZUL : C_ESPUMA;
    uint16_t cSomb = noite ? C_MAR_PROFUNDO : C_CEU_PASTEL_3;
    gfx->fillCircle(cx - 20, cy + 5, 9, cOut);
    gfx->fillCircle(cx, cy + 6, 10, cOut);
    gfx->fillCircle(cx + 20, cy + 5, 9, cOut);
    gfx->fillCircle(cx - 26, cy - 3, 8, cOut);
    gfx->fillCircle(cx + 26, cy - 3, 8, cOut);
    gfx->fillRoundRect(cx - 30, cy - 8, 60, 19, 9, cOut);

    gfx->fillCircle(cx - 20, cy + 5, 7, cSomb);
    gfx->fillCircle(cx, cy + 6, 8, cSomb);
    gfx->fillCircle(cx + 20, cy + 5, 7, cSomb);
    gfx->fillCircle(cx - 26, cy - 3, 6, cCorpo);
    gfx->fillCircle(cx + 26, cy - 3, 6, cCorpo);
    gfx->fillRoundRect(cx - 28, cy - 6, 56, 15, 8, cCorpo);

    gfx->fillEllipse(cx, cy - 8, 31, 9, cOut);
    gfx->fillEllipse(cx, cy - 8, 28, 7, cCorpo);
    gfx->fillEllipse(cx, cy - 8, 24, 5, noite ? C_MAR_PROFUNDO : C_AGUA_RASA);
    // Espuma transbordando
    for (int f = -2; f <= 2; f++) {
      int fx = cx + f * 10;
      int fy = cy - 9 + (abs(f) & 1);
      gfx->fillCircle(fx, fy, 5, 0x8C55);
      gfx->fillCircle(fx, fy, 4, C_ESPUMA);
    }
    gfx->drawPixel(cx - 14, cy - 11, C_AMARELO_LUZ);
    gfx->drawPixel(cx + 15, cy - 10, C_AMARELO_LUZ);
    gfx->drawPixel(cx + 2, cy - 12, C_AMARELO_LUZ);
  } else if (estilo == 4) {
    // 4: PRINCESA - Banheira lavanda-pastel com arco dourado (0x69D5, 0xB3C3), espuma rosada e lacinho
    uint16_t cOut = 0x69D5;
    uint16_t cCorpo = noite ? 0x5A33 : C_LAVANDA_2;
    uint16_t cSomb = noite ? 0x41B0 : C_LILAS;
    gfx->fillCircle(cx - 23, cy + 12, 4, 0xB3C3);
    gfx->fillCircle(cx - 23, cy + 12, 2, C_OURO);
    gfx->fillCircle(cx + 23, cy + 12, 4, 0xB3C3);
    gfx->fillCircle(cx + 23, cy + 12, 2, C_OURO);

    gfx->fillRoundRect(cx - 32, cy - 8, 64, 22, 10, cOut);
    gfx->fillRoundRect(cx - 30, cy - 6, 60, 18, 9, cCorpo);
    gfx->fillRoundRect(cx - 28, cy + 3, 56, 8, 5, cSomb);
    gfx->drawFastHLine(cx - 24, cy, 49, 0xB3C3);
    gfx->drawFastHLine(cx - 22, cy + 1, 45, C_AMARELO_LUZ);

    gfx->fillEllipse(cx, cy - 8, 33, 9, cOut);
    gfx->fillEllipse(cx, cy - 8, 30, 7, cCorpo);
    gfx->fillEllipse(cx, cy - 8, 25, 5, 0xC9CF);
    gfx->fillEllipse(cx, cy - 8, 24, 4, noite ? 0x812A : C_ROSA_DOCE);
    gfx->fillCircle(cx - 10, cy - 9, 4, C_ESPUMA);
    gfx->fillCircle(cx + 9, cy - 9, 4, C_ESPUMA);
    gfx->fillCircle(cx, cy - 8, 5, C_UI_FUNDO);
    // Lacinho rosa + gema dourada na frente
    desenharLacoFofo(cx, cy + 2, C_ROSA_CHQ, C_UI_DESTAQUE, 0xC9CF, 0xC9CF, 1);
    gfx->drawPixel(cx, cy + 2, C_AMARELO_LUZ);
  } else {
    // 0: CLASSICA - Banheira branca de porcelana com pezinhos/torneira dourados e patinho amarelo
    gfx->fillCircle(cx - 23, cy + 12, 4, 0xB3C3);
    gfx->fillCircle(cx - 23, cy + 12, 2, C_OURO);
    gfx->drawPixel(cx - 24, cy + 11, C_AMARELO_LUZ);
    gfx->fillCircle(cx + 23, cy + 12, 4, 0xB3C3);
    gfx->fillCircle(cx + 23, cy + 12, 2, C_OURO);
    gfx->drawPixel(cx + 22, cy + 11, C_AMARELO_LUZ);

    uint16_t corBanheira = noite ? C_NUVEM_AZUL : C_ESPUMA;
    uint16_t corSombraBan = noite ? C_MAR_PROFUNDO : C_CEU_PASTEL_3;
    uint16_t corOutBan = noite ? 0x345B : 0x8C55;
    gfx->fillRoundRect(cx - 32, cy - 8, 64, 22, 10, corOutBan);
    gfx->fillRoundRect(cx - 30, cy - 6, 60, 18, 9, corBanheira);
    gfx->fillRoundRect(cx - 28, cy + 3, 56, 8, 5, corSombraBan);
    gfx->fillEllipse(cx, cy - 8, 34, 10, corOutBan);
    gfx->fillEllipse(cx, cy - 8, 31, 8, corBanheira);

    gfx->fillEllipse(cx, cy - 8, 27, 7, 0x345B);
    gfx->fillEllipse(cx, cy - 8, 26, 6, noite ? C_MAR_PROFUNDO : C_AGUA_RASA);
    gfx->fillEllipse(cx - 4, cy - 9, 14, 3, noite ? C_AGUA_RASA : C_CEU_PASTEL_3);
    gfx->drawPixel(cx - 10, cy - 10, C_ESPUMA);
    gfx->drawPixel(cx + 8, cy - 8, C_ESPUMA);

    gfx->fillRoundRect(cx + 24, cy - 17, 6, 9, 2, 0xB3C3);
    gfx->fillRect(cx + 25, cy - 16, 4, 7, C_OURO);
    gfx->fillRect(cx + 21, cy - 17, 6, 3, 0xB3C3);
    gfx->fillRect(cx + 22, cy - 16, 4, 1, C_AMARELO_LUZ);

    int duckBob = (int)round(sin(animBounce * 0.9f) * 1.4f);
    int dx = cx + 10;
    int dy = cy - 10 + duckBob;
    gfx->fillEllipse(dx, dy + 2, 5, 3, 0xB3C3);
    gfx->fillEllipse(dx, dy + 2, 4, 2, C_AMARELO_LUZ);
    gfx->fillCircle(dx - 2, dy - 2, 3, 0xB3C3);
    gfx->fillCircle(dx - 2, dy - 2, 2, C_AMARELO_LUZ);
    gfx->fillRect(dx - 6, dy - 2, 3, 2, C_LARANJA_TELHA);
    gfx->drawPixel(dx - 3, dy - 3, 0xB3C3);
    gfx->drawPixel(dx + 1, dy + 1, C_ESPUMA);
  }
}

void desenharBanheira25D(int cx, int cy, bool noite) {
  desenharBanheiraEstilo(banhoEquipado[0], cx, cy, noite, true);
}

void obterPaletaAzulejoBanho(int estilo, bool noite, uint16_t &cA, uint16_t &cB, uint16_t &cGrout, uint16_t &cTrim, uint16_t &cTrimOut) {
  if (noite) {
    cA = 0x18C7; cB = 0x212B; cGrout = 0x1085; cTrim = 0x3191; cTrimOut = 0x1085;
    if (estilo == 1) { cA = 0x4190; cB = 0x51D3; cTrim = 0x69D5; }
    else if (estilo == 3) { cA = 0x314E; cB = 0x41B2; cTrim = 0x69D5; }
    else if (estilo == 4) { cA = 0x498C; cB = 0x520E; cTrim = 0x8305; }
    return;
  }
  switch (estilo) {
    case 1: // ROSA DOCE
      cA = C_UI_FUNDO; cB = C_ROSA_DOCE; cGrout = 0xC9CF; cTrim = C_ROSA_CHQ; cTrimOut = 0xC9CF;
      break;
    case 2: // PISCINA
      cA = C_AGUA_RASA; cB = C_ESPUMA; cGrout = C_CEU_PASTEL_3; cTrim = C_CEU_PASTEL_3; cTrimOut = 0x345B;
      break;
    case 3: // LAVANDA
      cA = C_LAVANDA_2; cB = C_CREME; cGrout = C_LILAS; cTrim = C_LILAS; cTrimOut = 0x69D5;
      break;
    case 4: // CREME RETRO
      cA = C_CREME_AMARELO; cB = C_PESSEGO; cGrout = 0x92A7; cTrim = C_LARANJA_TELHA; cTrimOut = 0x92A7;
      break;
    default: // 0: MENTA
      cA = C_CEU_PASTEL_3; cB = C_MENTA_2; cGrout = C_NUVEM_AZUL; cTrim = C_AGUA_RASA; cTrimOut = 0x345B;
      break;
  }
}

void desenharAzulejoBanhoPreview(int estilo, int x, int y, int w, int h, bool noite) {
  uint16_t cA, cB, cGrout, cTrim, cTrimOut;
  obterPaletaAzulejoBanho(estilo, noite, cA, cB, cGrout, cTrim, cTrimOut);
  gfx->fillRoundRect(x - 1, y - 1, w + 2, h + 2, 4, cTrimOut);
  int yBodyH = h - 6;
  for (int ty = 0; ty < yBodyH; ty += 14) {
    int th = min(14, yBodyH - ty);
    for (int tx = 0; tx < w; tx += 16) {
      int tw = min(16, w - tx);
      bool par = (((tx / 16) + (ty / 14)) & 1) == 0;
      uint16_t col = (estilo == 1) ? (((tx / 16) & 1) == 0 ? cA : cB) : (par ? cA : cB);
      gfx->fillRect(x + tx, y + ty, tw, th, col);
      if (estilo == 1) {
        gfx->fillRect(x + tx + tw / 2 - 1, y + ty + th / 2 - 1, 2, 2, C_ESPUMA);
      } else if (estilo == 3 && par && tw >= 8 && th >= 8) {
        gfx->drawPixel(x + tx + tw / 2, y + ty + th / 2, C_ESPUMA);
        gfx->drawPixel(x + tx + tw / 2, y + ty + th / 2 - 1, C_AMARELO_LUZ);
      }
      if (tx + tw < w) gfx->drawFastVLine(x + tx + tw - 1, y + ty, th, cGrout);
    }
    gfx->drawFastHLine(x, y + ty + th - 1, w, cGrout);
  }
  gfx->fillRect(x, y + yBodyH, w, 5, cTrim);
  if (estilo == 2) {
    for (int wx = 0; wx < w; wx += 8) {
      gfx->drawFastHLine(x + wx, y + yBodyH, min(4, w - wx), C_ESPUMA);
    }
  } else if (estilo == 4) {
    gfx->drawFastHLine(x, y + yBodyH + 2, w, C_CREME);
  }
  gfx->drawFastHLine(x, y + h - 1, w, cTrimOut);
}

void desenharEspelhoBanho(int estilo, int mx, int my, bool noite) {
  if (mx <= -36 || mx >= 276) return;
  uint16_t cVidro = noite ? C_MAR_PROFUNDO : C_CEU_PASTEL_3;
  uint16_t cBrilho = noite ? C_AGUA_RASA : C_ESPUMA;
  if (estilo == 1) {
    // 1: CORACAO (+25%)
    gfx->fillCircle(mx - 10, my - 6, 14, 0xC9CF);
    gfx->fillCircle(mx + 10, my - 6, 14, 0xC9CF);
    gfx->fillTriangle(mx - 24, my - 2, mx + 24, my - 2, mx, my + 23, 0xC9CF);

    gfx->fillCircle(mx - 10, my - 6, 11, C_ROSA_CHQ);
    gfx->fillCircle(mx + 10, my - 6, 11, C_ROSA_CHQ);
    gfx->fillTriangle(mx - 20, my - 2, mx + 20, my - 2, mx, my + 19, C_ROSA_CHQ);

    gfx->fillCircle(mx - 9, my - 6, 9, 0x345B);
    gfx->fillCircle(mx + 9, my - 6, 9, 0x345B);
    gfx->fillTriangle(mx - 16, my - 2, mx + 16, my - 2, mx, my + 15, 0x345B);

    gfx->fillCircle(mx - 9, my - 6, 8, cVidro);
    gfx->fillCircle(mx + 9, my - 6, 8, cVidro);
    gfx->fillTriangle(mx - 14, my - 2, mx + 14, my - 2, mx, my + 13, cVidro);
    gfx->drawLine(mx - 12, my - 8, mx - 5, my - 13, cBrilho);
    gfx->drawLine(mx - 10, my + 1, mx + 3, my - 10, cBrilho);
    gfx->drawPixel(mx + 6, my + 5, cBrilho);
    gfx->drawPixel(mx - 12, my - 14, C_ESPUMA);
    gfx->drawPixel(mx + 12, my - 14, C_ESPUMA);
  } else if (estilo == 2) {
    // 2: GATINHO (+25%)
    gfx->fillTriangle(mx - 22, my - 7, mx - 18, my - 29, mx - 4, my - 19, 0x92A7);
    gfx->fillTriangle(mx + 22, my - 7, mx + 18, my - 29, mx + 4, my - 19, 0x92A7);
    gfx->fillTriangle(mx - 19, my - 9, mx - 16, my - 25, mx - 6, my - 17, C_CREME);
    gfx->fillTriangle(mx + 19, my - 9, mx + 16, my - 25, mx + 6, my - 17, C_CREME);
    gfx->fillTriangle(mx - 16, my - 12, mx - 15, my - 21, mx - 10, my - 16, C_ROSA_DOCE);
    gfx->fillTriangle(mx + 16, my - 12, mx + 15, my - 21, mx + 10, my - 16, C_ROSA_DOCE);

    gfx->fillCircle(mx, my, 25, 0x92A7);
    gfx->fillCircle(mx, my, 22, C_CREME);
    gfx->fillCircle(mx, my, 19, 0x345B);
    gfx->fillCircle(mx, my, 18, cVidro);
    gfx->drawLine(mx - 10, my - 7, mx - 3, my - 13, cBrilho);
    gfx->drawLine(mx - 11, my + 3, mx + 5, my - 12, cBrilho);
    gfx->drawPixel(mx + 8, my + 7, cBrilho);
    // Bigodinhos na borda creme inferior
    gfx->drawFastHLine(mx - 18, my + 12, 3, 0x92A7);
    gfx->drawFastHLine(mx + 16, my + 12, 3, 0x92A7);
    gfx->drawPixel(mx, my + 19, C_ROSA_CHQ);
  } else if (estilo == 3) {
    // 3: REAL (+25%)
    gfx->fillEllipse(mx, my, 22, 26, 0xB3C3);
    gfx->fillCircle(mx - 20, my, 4, 0xB3C3);
    gfx->fillCircle(mx + 20, my, 4, 0xB3C3);
    gfx->fillEllipse(mx, my, 20, 24, C_OURO);
    gfx->fillCircle(mx - 19, my, 2, C_AMARELO_LUZ);
    gfx->fillCircle(mx + 19, my, 2, C_AMARELO_LUZ);
    gfx->fillEllipse(mx, my, 16, 20, 0x345B);
    gfx->fillEllipse(mx, my, 15, 19, cVidro);
    gfx->drawLine(mx - 9, my - 10, mx - 3, my - 15, cBrilho);
    gfx->drawLine(mx - 10, my + 2, mx + 5, my - 12, cBrilho);
    gfx->drawPixel(mx + 7, my + 10, cBrilho);
    // Estrelinha dourada ornamentada no topo
    gfx->drawFastHLine(mx - 4, my - 26, 9, 0xB3C3);
    gfx->drawFastVLine(mx, my - 29, 8, 0xB3C3);
    gfx->drawFastHLine(mx - 3, my - 26, 7, C_AMARELO_LUZ);
    gfx->drawFastVLine(mx, my - 28, 6, C_AMARELO_LUZ);
    gfx->drawPixel(mx, my - 26, C_ESPUMA);
    gfx->drawPixel(mx, my + 22, C_ROSA_CHQ);
  } else {
    // 0: REDONDO (+25%)
    gfx->fillCircle(mx, my, 26, 0xC9CF);
    gfx->fillCircle(mx, my, 23, C_UI_FUNDO);
    gfx->fillCircle(mx, my, 21, 0x345B);
    gfx->fillCircle(mx, my, 20, cVidro);
    gfx->drawLine(mx - 11, my - 8, mx - 3, my - 15, cBrilho);
    gfx->drawLine(mx - 12, my + 3, mx + 6, my - 14, cBrilho);
    gfx->drawPixel(mx + 8, my + 8, cBrilho);
    gfx->drawPixel(mx - 14, my - 14, C_ESPUMA);
    gfx->drawPixel(mx + 14, my + 14, C_ESPUMA);
  }
}

void desenharPrateleiraBanho(int estilo, int pxS, int pyS, bool noite) {
  (void)noite;
  if (pxS <= -36 || pxS >= 276) return;
  if (estilo == 1) {
    // 1: BOLHAS - Prateleira 40px, saboneteira azul pump + saboneteira rosa + salzinho + 5 bolhas animadas
    gfx->fillRoundRect(pxS - 20, pyS, 40, 5, 2, 0x8C55);
    gfx->fillRect(pxS - 18, pyS + 1, 36, 3, C_CREME);

    // Saboneteira azul translúcida com pump
    gfx->fillRoundRect(pxS - 16, pyS - 15, 14, 15, 3, 0x345B);
    gfx->fillRect(pxS - 15, pyS - 14, 12, 13, C_CEU_PASTEL_3);
    gfx->fillRect(pxS - 15, pyS - 10, 12, 9, C_MENTA_2);
    gfx->drawFastHLine(pxS - 15, pyS - 10, 12, C_AGUA_RASA);
    gfx->fillRect(pxS - 10, pyS - 19, 3, 4, 0x8C55);
    gfx->fillRect(pxS - 13, pyS - 20, 9, 2, 0x345B);
    gfx->drawFastHLine(pxS - 12, pyS - 20, 7, C_ESPUMA);
    gfx->fillRect(pxS - 13, pyS - 9, 8, 5, C_ESPUMA);
    gfx->drawPixel(pxS - 10, pyS - 8, C_ROSA_CHQ);
    gfx->drawPixel(pxS - 8, pyS - 8, C_ROSA_CHQ);
    gfx->drawFastHLine(pxS - 10, pyS - 7, 3, C_ROSA_CHQ);
    gfx->drawPixel(pxS - 9, pyS - 6, C_ROSA_CHQ);

    // Saboneteira rosa pequena ao lado
    gfx->fillRoundRect(pxS + 1, pyS - 11, 9, 11, 2, 0xC9CF);
    gfx->fillRect(pxS + 2, pyS - 10, 7, 9, C_ROSA_DOCE);
    gfx->fillRect(pxS + 4, pyS - 13, 3, 2, 0x8C55);
    gfx->drawPixel(pxS + 3, pyS - 8, C_ESPUMA);

    // Potinho de sais na direita
    gfx->fillRoundRect(pxS + 12, pyS - 8, 7, 8, 2, 0x345B);
    gfx->fillRect(pxS + 13, pyS - 7, 5, 6, C_ESPUMA);
    gfx->fillRect(pxS + 12, pyS - 9, 7, 2, C_AGUA_RASA);

    // 5 bolhinhas ciano/brancas subindo animadas (cálculo inteiro leve)
    int tTick = (int)(tempoAnim * 10.0f);
    for (int b = 0; b < 5; b++) {
      int rise = (tTick + b * 4) & 15;
      int sway = ((tTick / 3 + b) & 3) - 1;
      int bx = pxS - 14 + b * 7 + sway;
      int by = pyS - 18 - rise;
      if ((b & 1) == 0) {
        gfx->drawCircle(bx, by, 2, 0x345B);
        gfx->drawPixel(bx, by, C_AGUA_RASA);
        gfx->drawPixel(bx - 1, by - 1, C_ESPUMA);
      } else {
        gfx->drawPixel(bx, by, C_ESPUMA);
        gfx->drawPixel(bx + 1, by, C_AGUA_RASA);
      }
    }
  } else if (estilo == 2) {
    // 2: BOTANICO - Prateleira larga de madeira (42px), 2 vasinhos (um pendente longo) + velinha aromática
    gfx->fillRoundRect(pxS - 21, pyS, 42, 5, 2, 0x92A7);
    gfx->fillRect(pxS - 19, pyS + 1, 38, 3, 0xEDD0);

    // Vasinho 1 (esquerda): plantinha com folhinhas pendentes longas
    gfx->fillRoundRect(pxS - 18, pyS - 10, 11, 10, 2, 0x92A7);
    gfx->fillRect(pxS - 17, pyS - 9, 9, 8, C_PESSEGO);
    gfx->fillRect(pxS - 18, pyS - 11, 11, 2, 0xBBE9);
    gfx->fillCircle(pxS - 13, pyS - 15, 4, 0x2C4A);
    gfx->fillCircle(pxS - 16, pyS - 13, 3, 0x2C4A);
    gfx->fillCircle(pxS - 10, pyS - 13, 3, 0x2C4A);
    gfx->fillCircle(pxS - 13, pyS - 15, 3, C_GRAMA_VIVA);
    gfx->fillCircle(pxS - 16, pyS - 13, 2, C_GRAMA_LUZ);
    gfx->fillCircle(pxS - 10, pyS - 13, 2, C_GRAMA_LUZ);
    gfx->drawFastVLine(pxS - 16, pyS - 9, 19, 0x2C4A);
    gfx->drawPixel(pxS - 17, pyS + 3, C_GRAMA_LUZ);
    gfx->drawPixel(pxS - 15, pyS + 7, C_GRAMA_VIVA);
    gfx->drawPixel(pxS - 17, pyS + 10, C_GRAMA_LUZ);
    gfx->drawFastVLine(pxS - 11, pyS - 9, 15, 0x2C4A);
    gfx->drawPixel(pxS - 10, pyS + 2, C_GRAMA_LUZ);
    gfx->drawPixel(pxS - 12, pyS + 5, C_GRAMA_VIVA);

    // Vasinho 2 (centro): suculenta fofa
    gfx->fillRoundRect(pxS - 3, pyS - 8, 9, 8, 2, 0x345B);
    gfx->fillRect(pxS - 2, pyS - 7, 7, 6, C_MENTA_2);
    gfx->fillCircle(pxS + 1, pyS - 11, 3, 0x2C4A);
    gfx->fillCircle(pxS - 1, pyS - 10, 2, C_GRAMA_LUZ);
    gfx->fillCircle(pxS + 3, pyS - 10, 2, C_GRAMA_VIVA);

    // Velinha aromática à direita com brilho suave
    gfx->fillRoundRect(pxS + 10, pyS - 11, 9, 11, 2, 0x8C55);
    gfx->fillRect(pxS + 11, pyS - 10, 7, 9, C_CREME);
    gfx->fillRect(pxS + 11, pyS - 5, 7, 2, C_ROSA_DOCE);
    int flm = (((int)(tempoAnim * 6.0f)) & 1);
    gfx->drawPixel(pxS + 14, pyS - 12, 0x92A7);
    gfx->fillCircle(pxS + 14, pyS - 15 - flm, 3, C_CREME_AMARELO);
    gfx->fillRect(pxS + 13, pyS - 15 - flm, 3, 3, C_OURO);
    gfx->drawPixel(pxS + 14, pyS - 14 - flm, C_ESPUMA);
  } else if (estilo == 3) {
    // 3: PATINHOS - Prateleira 40px com 2 patinhos + esponja rosa + frasquinho perolado
    gfx->fillRoundRect(pxS - 20, pyS, 40, 5, 2, 0xC9CF);
    gfx->fillRect(pxS - 18, pyS + 1, 36, 3, C_UI_FUNDO);

    // Patinho maior (esquerda)
    int dx = pxS - 12, dy = pyS - 4;
    gfx->fillEllipse(dx, dy + 1, 6, 3, 0xB3C3);
    gfx->fillEllipse(dx, dy + 1, 5, 2, C_AMARELO_LUZ);
    gfx->fillCircle(dx - 2, dy - 3, 3, 0xB3C3);
    gfx->fillCircle(dx - 2, dy - 3, 2, C_AMARELO_LUZ);
    gfx->fillRect(dx - 6, dy - 3, 3, 2, C_LARANJA_TELHA);
    gfx->drawPixel(dx - 3, dy - 4, 0x81E3);

    // Mini patinho (centro-esquerda)
    int d2x = pxS - 1, d2y = pyS - 3;
    gfx->fillEllipse(d2x, d2y + 1, 4, 2, 0xB3C3);
    gfx->fillEllipse(d2x, d2y + 1, 3, 1, C_OURO);
    gfx->fillCircle(d2x - 1, d2y - 2, 2, 0xB3C3);
    gfx->drawPixel(d2x - 1, d2y - 2, C_AMARELO_LUZ);
    gfx->drawPixel(d2x - 3, d2y - 2, C_LARANJA_TELHA);

    // Esponja rosa (centro-direita)
    gfx->fillCircle(pxS + 6, pyS - 5, 4, 0xC9CF);
    gfx->fillCircle(pxS + 4, pyS - 3, 3, C_ROSA_CHQ);
    gfx->fillCircle(pxS + 8, pyS - 3, 3, C_ROSA_CHQ);
    gfx->fillCircle(pxS + 6, pyS - 5, 3, C_ROSA_DOCE);
    gfx->drawPixel(pxS + 5, pyS - 6, C_ESPUMA);

    // Frasquinho perolado (direita)
    gfx->fillRoundRect(pxS + 12, pyS - 11, 7, 11, 2, 0x8C55);
    gfx->fillRect(pxS + 13, pyS - 10, 5, 9, C_ESPUMA);
    gfx->fillRect(pxS + 12, pyS - 12, 7, 2, 0x69D5);
    gfx->drawPixel(pxS + 14, pyS - 8, C_UI_DESTAQUE);
  } else {
    // 0: FRASCOS - Prateleira 40px com 3 frascos coloridos de alturas variadas + potinho de algodão
    gfx->fillRoundRect(pxS - 20, pyS, 40, 5, 2, 0x8C55);
    gfx->fillRect(pxS - 18, pyS + 1, 36, 3, C_CREME);

    // Frasco rosa alto (esq)
    gfx->fillRoundRect(pxS - 17, pyS - 16, 9, 16, 2, 0xC9CF);
    gfx->fillRect(pxS - 16, pyS - 14, 7, 13, C_ROSA_CHQ);
    gfx->fillRect(pxS - 14, pyS - 19, 3, 3, C_ESPUMA);
    gfx->drawPixel(pxS - 15, pyS - 12, C_ESPUMA);

    // Frasco amarelo médio (centro-esq)
    gfx->fillRoundRect(pxS - 6, pyS - 12, 8, 12, 2, 0xB3C3);
    gfx->fillRect(pxS - 5, pyS - 10, 6, 9, C_AMARELO_LUZ);
    gfx->fillRect(pxS - 4, pyS - 15, 4, 3, C_OURO);
    gfx->drawPixel(pxS - 4, pyS - 8, C_ESPUMA);

    // Frasco menta elegante (centro-dir)
    gfx->fillRoundRect(pxS + 4, pyS - 14, 7, 14, 2, 0x2C4A);
    gfx->fillRect(pxS + 5, pyS - 12, 5, 11, C_MENTA_2);
    gfx->fillRect(pxS + 6, pyS - 17, 3, 3, 0x345B);
    gfx->drawPixel(pxS + 6, pyS - 10, C_ESPUMA);

    // Potinho de algodão (direita)
    gfx->fillRoundRect(pxS + 12, pyS - 9, 7, 9, 2, 0x345B);
    gfx->fillRect(pxS + 13, pyS - 8, 5, 7, C_ESPUMA);
    gfx->fillCircle(pxS + 15, pyS - 9, 2, C_ESPUMA);
    gfx->fillRect(pxS + 12, pyS - 7, 7, 2, C_ROSA_DOCE);
  }
}

void desenharPisoBanhoPreview(int estilo, int x, int y, int w, int h, bool noite) {
  int est = constrain(estilo, 0, 4);
  uint16_t cOut = 0x345B;
  if (est == 0) cOut = 0x2C4A;
  else if (est == 1) cOut = 0xC9CF;
  else if (est == 3) cOut = 0x92A7;
  else if (est == 4) cOut = 0x69D5;

  gfx->fillRoundRect(x - 2, y - 2, w + 4, h + 4, 4, cOut);
  gfx->fillRect(x, y, w, h, C_CREME);

  if (est == 3) {
    int rows = 4;
    for (int r = 0; r < rows; r++) {
      int ry0 = y + (r * h) / rows;
      int ry1 = y + ((r + 1) * h) / rows;
      int rh = ry1 - ry0;
      uint16_t cA = noite ? 0x6224 : 0xEDD0;
      uint16_t cB = noite ? 0x51C3 : 0xF6D5;
      for (int c = 0; c < 4; c++) {
        int rx0 = x + (c * w) / 4;
        int rx1 = x + ((c + 1) * w) / 4;
        uint16_t cor = (((c + r) & 1) == 0) ? cA : cB;
        gfx->fillRect(rx0, ry0, rx1 - rx0, rh, cor);
        if (c > 0 && ((c + r) & 1) == 0) gfx->drawFastVLine(rx0, ry0, rh, 0xBBE9);
      }
      if (r < rows - 1) gfx->drawFastHLine(x, ry1 - 1, w, 0xBBE9);
    }
    gfx->drawFastHLine(x + 6, y + 4, w - 12, C_AMARELO_LUZ);
  } else {
    uint16_t cA = C_MENTA_2, cB = C_CREME;
    if (est == 1) { cA = noite ? 0x4190 : C_ROSA_DOCE; cB = noite ? 0x51D3 : C_UI_FUNDO; }
    else if (est == 2) { cA = noite ? 0x212B : C_AGUA_RASA; cB = noite ? 0x3191 : C_CEU_PASTEL_3; }
    else if (est == 4) { cA = noite ? 0x314E : C_LAVANDA_2; cB = noite ? 0x41B2 : C_CREME; }
    else if (noite) { cA = 0x1947; cB = 0x3191; }

    int rows = 4, cols = 6;
    for (int r = 0; r < rows; r++) {
      int ry0 = y + (r * h) / rows;
      int ry1 = y + ((r + 1) * h) / rows;
      int rh = ry1 - ry0;
      for (int c = 0; c < cols; c++) {
        int rx0 = x + (c * w) / cols;
        int rx1 = x + ((c + 1) * w) / cols;
        uint16_t cor = (((r + c) & 1) == 0) ? cA : cB;
        gfx->fillRect(rx0, ry0, rx1 - rx0, rh, cor);
      }
      if (r < rows - 1) gfx->drawFastHLine(x, ry1 - 1, w, cOut);
    }
    gfx->drawFastHLine(x + 8, y + 3, w - 16, C_ESPUMA);
  }
}

void desenharPrivadaEstilo(int estilo, int px, int py, bool noite, bool comSombra = true) {
  if (px < -38 || px > 278) return;
  int est = constrain(estilo, 0, 3);
  if (comSombra) desenharSombraDither3D(px + 1, py + 23, 17, 5, noite ? 0x212B : 0xAD78);

  uint16_t cOut = (est == 1) ? 0x345B : ((est == 3) ? 0x69D5 : 0x8C55);
  uint16_t cCorpo = noite ? 0x5372 : C_ESPUMA;
  uint16_t cBase = noite ? 0x41B0 : C_CREME;
  uint16_t cRimOut = 0xC9CF, cRimIn = C_UI_FUNDO;
  if (est == 1) {
    cCorpo = noite ? 0x4231 : C_ESPUMA;
    cBase = noite ? 0x3191 : C_CEU_PASTEL_3;
    cRimOut = 0x345B; cRimIn = C_CEU_PASTEL_3;
  } else if (est == 2) {
    cCorpo = noite ? 0x51D3 : C_CREME;
    cBase = noite ? 0x4190 : C_UI_FUNDO;
    cRimOut = 0xC9CF; cRimIn = C_ROSA_DOCE;
  } else if (est == 3) {
    cCorpo = noite ? 0x41B2 : C_CREME;
    cBase = noite ? 0x314E : C_LAVANDA_2;
    cRimOut = 0xC9CF; cRimIn = C_ROSA_CHQ;
  }

  // Caixa acoplada (+15% encorpada)
  if (est == 1) {
    gfx->fillCircle(px - 6, py - 23, 7, cOut);
    gfx->fillCircle(px + 6, py - 23, 7, cOut);
    gfx->fillCircle(px, py - 25, 8, cOut);
    gfx->fillRoundRect(px - 11, py - 23, 22, 23, 4, cOut);
    gfx->fillCircle(px - 6, py - 23, 5, cCorpo);
    gfx->fillCircle(px + 6, py - 23, 5, cCorpo);
    gfx->fillCircle(px, py - 25, 6, cCorpo);
    gfx->fillRoundRect(px - 9, py - 21, 18, 19, 3, cCorpo);
    gfx->fillRect(px - 1, py - 24, 3, 3, 0xB3C3);
    gfx->drawPixel(px, py - 23, C_AMARELO_LUZ);
  } else {
    gfx->fillRoundRect(px - 11, py - 26, 22, 26, 4, cOut);
    gfx->fillRoundRect(px - 9, py - 24, 18, 22, 3, cCorpo);
    if (est == 2) {
      gfx->fillTriangle(px - 11, py - 24, px - 4, py - 24, px - 9, py - 32, cOut);
      gfx->fillTriangle(px - 10, py - 24, px - 5, py - 24, px - 9, py - 29, C_ROSA_DOCE);
      gfx->fillTriangle(px + 4, py - 24, px + 11, py - 24, px + 9, py - 32, cOut);
      gfx->fillTriangle(px + 5, py - 24, px + 10, py - 24, px + 9, py - 29, C_ROSA_DOCE);
      gfx->drawPixel(px - 4, py - 16, 0x8C55);
      gfx->drawPixel(px + 4, py - 16, 0x8C55);
      gfx->drawPixel(px, py - 15, C_ROSA_CHQ);
      gfx->drawFastHLine(px - 8, py - 15, 2, 0xC9CF);
      gfx->drawFastHLine(px + 7, py - 15, 2, 0xC9CF);
    } else if (est == 3) {
      gfx->fillRoundRect(px - 12, py - 28, 24, 6, 3, 0xB3C3);
      gfx->fillRoundRect(px - 10, py - 27, 20, 4, 2, C_OURO);
      gfx->fillRect(px - 4, py - 32, 9, 4, 0xB3C3);
      gfx->drawPixel(px - 3, py - 33, C_AMARELO_LUZ);
      gfx->drawPixel(px, py - 34, C_AMARELO_LUZ);
      gfx->drawPixel(px + 3, py - 33, C_AMARELO_LUZ);
      gfx->fillRect(px - 3, py - 31, 7, 2, C_AMARELO_LUZ);
      gfx->drawPixel(px, py - 31, C_ROSA_CHQ);
    } else {
      gfx->fillRoundRect(px - 12, py - 28, 24, 6, 3, 0xC9CF);
      gfx->fillRoundRect(px - 10, py - 27, 20, 4, 2, C_ROSA_CHQ);
      gfx->fillRect(px - 3, py - 26, 6, 2, C_AMARELO_LUZ);
    }
  }
  gfx->fillRect(px - 13, py - 19, 3, 2, (est == 3 || est == 1) ? 0xB3C3 : 0xC9CF);
  gfx->drawPixel(px - 13, py - 19, (est == 3 || est == 1) ? C_OURO : C_ROSA_CHQ);

  // Pedestal e bojo (+15% encorpados)
  gfx->fillRoundRect(px - 9, py + 6, 18, 16, 4, cOut);
  gfx->fillRoundRect(px - 7, py + 7, 14, 13, 3, cBase);
  if (est == 3) gfx->drawFastHLine(px - 6, py + 16, 12, C_OURO);

  gfx->fillEllipse(px + 1, py + 5, 16, 10, cOut);
  gfx->fillEllipse(px + 1, py + 4, 14, 8, cCorpo);
  gfx->fillEllipse(px + 1, py + 1, 14, 7, cRimOut);
  gfx->fillEllipse(px + 1, py + 1, 12, 5, cRimIn);
  gfx->fillEllipse(px + 1, py + 1, 8, 3, noite ? 0x212B : C_AGUA_RASA);
  gfx->drawPixel(px - 7, py + 3, C_ESPUMA);
  gfx->drawPixel(px - 6, py - 19, C_UI_DESTAQUE);
}

void desenharPrivada25D(int px, int py, bool noite) {
  desenharPrivadaEstilo(banhoEquipado[5], px, py, noite, true);
}

void desenharPiaBanho(int estilo, int sx, int sy, bool noite, bool comSombra = true) {
  if (sx < -36 || sx > 276) return;
  int est = constrain(estilo, 0, 3);
  if (comSombra) desenharSombraDither3D(sx, sy + 22, 16, 4, noite ? 0x212B : 0xAD78);

  uint16_t cOut = 0x8C55, cBase = noite ? 0x41B0 : C_ESPUMA, cSom = noite ? 0x3191 : C_CREME;
  uint16_t cCubaOut = 0x345B, cAgua = noite ? C_MAR_PROFUNDO : C_AGUA_RASA;
  uint16_t cTornOut = 0x8C55, cTorn = C_CEU_PASTEL_3;

  if (est == 1) {
    cOut = 0xC9CF; cBase = noite ? 0x51D3 : C_ROSA_DOCE; cSom = noite ? 0x4190 : C_UI_FUNDO;
    cTornOut = 0xB3C3; cTorn = C_OURO;
  } else if (est == 2) {
    cOut = 0x92A7; cBase = noite ? 0x6224 : 0xEDD0; cSom = noite ? 0x51C3 : 0xBBE9;
    cCubaOut = 0x2C4A; cTornOut = 0x2C4A; cTorn = C_GRAMA_LUZ;
  } else if (est == 3) {
    cOut = 0x69D5; cBase = noite ? 0x41B2 : C_LAVANDA_2; cSom = noite ? 0x314E : C_LILAS;
    cCubaOut = 0xC9CF; cTornOut = 0xB3C3; cTorn = C_AMARELO_LUZ;
  }

  // Torneira arqueada mais imponente
  gfx->fillRoundRect(sx - 2, sy - 18, 5, 10, 2, cTornOut);
  gfx->fillRect(sx - 1, sy - 17, 3, 8, cTorn);
  gfx->fillRect(sx - 5, sy - 18, 6, 3, cTornOut);
  gfx->drawFastHLine(sx - 4, sy - 17, 4, C_ESPUMA);
  gfx->drawPixel(sx + 4, sy - 14, cTornOut);

  // Pedestal ou gabinete (+15% encorpado)
  if (est == 1 || est == 2) {
    gfx->fillRoundRect(sx - 13, sy, 26, 22, 3, cOut);
    gfx->fillRect(sx - 11, sy + 2, 22, 18, cBase);
    gfx->fillRect(sx - 11, sy + 13, 22, 7, cSom);
    if (est == 1) {
      gfx->drawFastHLine(sx - 10, sy + 10, 20, cOut);
      gfx->drawPixel(sx - 5, sy + 6, C_AMARELO_LUZ);
      gfx->drawPixel(sx + 5, sy + 6, C_AMARELO_LUZ);
      gfx->drawPixel(sx - 5, sy + 16, C_AMARELO_LUZ);
      gfx->drawPixel(sx + 5, sy + 16, C_AMARELO_LUZ);
    } else {
      // Ofurô ripado com madeira quente e tábua superior cremosa
      gfx->drawFastVLine(sx - 6, sy + 3, 16, 0xBBE9);
      gfx->drawFastVLine(sx, sy + 3, 16, 0xBBE9);
      gfx->drawFastVLine(sx + 6, sy + 3, 16, 0xBBE9);
      gfx->drawFastHLine(sx - 10, sy + 3, 20, 0xF6D5);
    }
  } else {
    gfx->fillRoundRect(sx - 7, sy + 1, 14, 21, 3, cOut);
    gfx->fillRect(sx - 5, sy + 2, 10, 18, cBase);
    gfx->fillRoundRect(sx - 9, sy + 18, 18, 4, 2, cOut);
    gfx->fillRect(sx - 7, sy + 19, 14, 2, cSom);
    if (est == 3) {
      gfx->drawFastHLine(sx - 6, sy + 16, 12, C_OURO);
      desenharLacoFofo(sx, sy + 7, C_ROSA_CHQ, C_UI_DESTAQUE, 0xC9CF, 0xC9CF, 1);
    }
  }

  // Cuba oval maior 2.5D
  gfx->fillEllipse(sx, sy - 4, 16, 8, cOut);
  gfx->fillEllipse(sx, sy - 5, 14, 6, (est == 2) ? C_CREME : cBase);
  gfx->fillEllipse(sx, sy - 5, 10, 4, cCubaOut);
  gfx->fillEllipse(sx, sy - 5, 9, 3, cAgua);
  gfx->drawPixel(sx - 5, sy - 6, C_ESPUMA);

  // Saboneteira / frasquinho fofo na borda
  gfx->fillRoundRect(sx - 13, sy - 10, 6, 4, 1, 0xC9CF);
  gfx->fillRect(sx - 12, sy - 9, 4, 2, (est == 3) ? C_ROSA_CHQ : C_UI_DESTAQUE);
}

void desenharToalhaBanho(int estilo, int tx, int ty, bool noite) {
  if (tx < -30 || tx > 270) return;
  int est = constrain(estilo, 0, 3);

  uint16_t cRodOut = 0xB3C3, cRod = C_OURO;
  uint16_t cOut = 0x8C55, cBody = noite ? 0x5372 : C_UI_DESTAQUE, cStripe = C_ESPUMA, cSom = C_CEU_PASTEL_3;
  if (est == 1) {
    cRodOut = 0xC9CF; cRod = C_ROSA_DOCE;
    cOut = 0xC9CF; cBody = noite ? 0x51D3 : C_ROSA_DOCE; cStripe = C_UI_FUNDO; cSom = C_ROSA_CHQ;
  } else if (est == 2) {
    cRodOut = 0x345B; cRod = C_AGUA_RASA;
    cOut = 0x345B; cBody = noite ? 0x41B0 : C_ESPUMA; cStripe = noite ? 0x212B : C_AGUA_RASA; cSom = C_CEU_PASTEL_3;
  } else if (est == 3) {
    cRodOut = 0x92A7; cRod = C_MADEIRA_CLARA;
    cOut = 0xB3C3; cBody = noite ? 0x6224 : C_AMARELO_LUZ; cStripe = C_CREME_AMARELO; cSom = C_OURO;
  }

  // Barra larga ~30px com pontinhas redondas
  gfx->fillCircle(tx - 14, ty - 2, 2, cRodOut);
  gfx->fillCircle(tx + 14, ty - 2, 2, cRodOut);
  gfx->fillRoundRect(tx - 14, ty - 4, 28, 4, 2, cRodOut);
  gfx->fillRect(tx - 13, ty - 3, 26, 2, cRod);

  // Toalha larga (24px) e comprida (25px) com dobra e barrinha rendada
  gfx->fillRoundRect(tx - 12, ty, 24, 25, 3, cOut);
  gfx->fillRect(tx - 10, ty + 2, 20, 21, cBody);
  // Aba traseira com sombra suave à direita
  gfx->fillRect(tx + 7, ty + 2, 3, 20, cSom);

  if (est == 2) {
    gfx->fillRect(tx - 10, ty + 4, 20, 3, cStripe);
    gfx->fillRect(tx - 10, ty + 10, 20, 3, cStripe);
    gfx->fillRect(tx - 10, ty + 16, 20, 3, cStripe);
  } else {
    gfx->fillRect(tx - 10, ty + 16, 20, 4, cStripe);
    gfx->drawFastHLine(tx - 10, ty + 15, 20, cOut);
  }
  if (est == 1) {
    desenharLacoFofo(tx, ty + 8, C_ROSA_CHQ, C_UI_DESTAQUE, 0xC9CF, 0xC9CF, 1);
  } else if (est == 3) {
    gfx->fillCircle(tx, ty + 8, 4, C_OURO);
    gfx->fillCircle(tx, ty + 8, 3, C_AMARELO_LUZ);
    gfx->fillRect(tx - 1, ty + 9, 3, 2, C_LARANJA_TELHA);
    gfx->drawPixel(tx - 2, ty + 7, 0x81E3);
    gfx->drawPixel(tx + 2, ty + 7, 0x81E3);
  } else {
    gfx->drawFastVLine(tx - 5, ty + 4, 11, C_ESPUMA);
  }
  // Barrinha rendada na base
  for (int fx = tx - 9; fx <= tx + 9; fx += 3) {
    gfx->fillRect(fx, ty + 23, 2, 2, C_ESPUMA);
  }
}

void desenharTapeteBanho(int estToalha, int tx, int ty, bool noite) {
  if (tx < -40 || tx > 280) return;
  int est = constrain(estToalha, 0, 3);
  uint16_t cOut = 0x345B, cCor = noite ? 0x3191 : C_ESPUMA, cIn = noite ? 0x212B : C_CEU_PASTEL_3, cDet = C_UI_DESTAQUE;
  if (est == 1) {
    cOut = 0xC9CF; cCor = noite ? 0x51D3 : C_ROSA_DOCE; cIn = noite ? 0x4190 : C_UI_FUNDO; cDet = C_ROSA_CHQ;
  } else if (est == 2) {
    cOut = 0x345B; cCor = noite ? 0x3191 : C_ESPUMA; cIn = noite ? 0x212B : C_AGUA_RASA; cDet = C_CEU_PASTEL_3;
  } else if (est == 3) {
    cOut = 0xB3C3; cCor = noite ? 0x6224 : C_CREME_AMARELO; cIn = noite ? 0x51C3 : C_AMARELO_LUZ; cDet = C_LARANJA_TELHA;
  }

  gfx->fillEllipse(tx, ty, 30, 10, cOut);
  gfx->fillEllipse(tx, ty, 28, 8, cCor);
  if (est == 2) {
    gfx->fillEllipse(tx, ty, 24, 6, cIn);
    gfx->fillEllipse(tx, ty, 19, 4, cCor);
    gfx->fillEllipse(tx, ty, 13, 2, cIn);
  } else {
    gfx->fillEllipse(tx, ty, 22, 6, cIn);
    if (est == 1) {
      gfx->drawPixel(tx - 24, ty, C_ESPUMA);
      gfx->drawPixel(tx + 24, ty, C_ESPUMA);
      desenharLacoFofo(tx, ty + 6, C_ROSA_CHQ, C_UI_DESTAQUE, 0xC9CF, 0xC9CF, 1);
    } else if (est == 3) {
      gfx->fillCircle(tx, ty, 3, C_OURO);
      gfx->fillRect(tx - 1, ty, 3, 1, cDet);
    } else {
      gfx->drawFastHLine(tx - 14, ty - 2, 28, cDet);
      gfx->drawFastHLine(tx - 14, ty + 2, 28, cDet);
    }
  }
}

void desenharCoco25D(int sx, int sy, int idx, bool noite) {
  if (sx < -24 || sx > 264) return;
  desenharSombraDither3D(sx, sy + 5, 11, 3, noite ? 0x212B : 0xAD78);
  uint16_t corEscura = noite ? 0x6224 : C_MADEIRA_LINHA;
  uint16_t corBase = noite ? 0x8305 : C_MADEIRA_CLARA;

  gfx->fillEllipse(sx, sy + 1, 10, 5, 0x81E3);
  gfx->fillEllipse(sx, sy + 1, 8, 3, corEscura);
  gfx->fillEllipse(sx - 1, sy, 6, 2, corBase);
  gfx->fillEllipse(sx, sy - 3, 7, 4, 0x81E3);
  gfx->fillEllipse(sx, sy - 3, 5, 2, corBase);
  gfx->fillEllipse(sx, sy - 7, 4, 3, 0x81E3);
  gfx->fillEllipse(sx, sy - 7, 3, 2, corBase);
  gfx->fillTriangle(sx - 2, sy - 8, sx + 2, sy - 8, sx + 1, sy - 12, 0x81E3);
  gfx->drawPixel(sx, sy - 10, corBase);
  gfx->drawPixel(sx - 3, sy - 3, 0x81E3);
  gfx->drawPixel(sx + 2, sy - 3, 0x81E3);
  gfx->drawPixel(sx - 3, sy - 7, C_CREME);

  for (int w = 0; w < 2; w++) {
    int baseWx = sx - 4 + w * 8;
    int rise = ((int)(tempoAnim * 6.0f) + idx * 3 + w * 2) & 7;
    for (int k = 0; k < 5; k++) {
      int ox = baseWx + (int)roundf(sinf(tempoAnim * 4.5f + k + idx) * 1.4f);
      int oy = sy - 14 - k - (rise >> 1);
      if (oy >= 42) gfx->drawPixel(ox, oy, (k < 2) ? C_GRAMA_LUZ : C_LILAS);
    }
  }
}

void desenharBrilhoLimpaCoco(int camX) {
  if (animLimpaCocoTimer <= 0) return;
  int cx = animLimpaCocoX - camX;
  int cy = animLimpaCocoY - 6;
  int elapsed = 14 - animLimpaCocoTimer;
  int raio = 4 + (elapsed * 18) / 14;
  int riseY = (elapsed * 8) / 14;
  static const int8_t dxS[6] = {-1, 1, -1, 1, 0, 0};
  static const int8_t dyS[6] = {-1, -1, 1, 1, -1, 1};
  for (int i = 0; i < 6; i++) {
    int sx = cx + dxS[i] * raio;
    int sy = cy + (dyS[i] * raio * 2) / 3 - riseY;
    if (sx < 4 || sx > 235 || sy < 44 || sy > 235) continue;
    if ((i & 1) == 0) {
      desenharEstrelinhaMapa(sx, sy);
    } else {
      uint16_t cor = (((animLimpaCocoTimer + i) & 1) == 0) ? C_AMARELO_LUZ : C_ESPUMA;
      gfx->drawPixel(sx, sy, cor);
      gfx->drawPixel(sx - 1, sy, C_ROSA_CHQ);
      gfx->drawPixel(sx + 1, sy, C_ROSA_CHQ);
      gfx->drawPixel(sx, sy - 1, cor);
      gfx->drawPixel(sx, sy + 1, cor);
    }
  }
}

void desenharBanheiro25D(int camX, bool noite) {
  int bx0 = -240 - camX;
  if (bx0 >= 240 || bx0 + 240 <= 0) return;

  int estAz = constrain(banhoEquipado[1], 0, 4);
  uint16_t cA, cB, cGrout, cTrim, cTrimOut;
  obterPaletaAzulejoBanho(estAz, noite, cA, cB, cGrout, cTrim, cTrimOut);

  // 1. Parede de fundo do banheiro (world x = -192..-48, y = 40..136, N = 6 linhas)
  int backX0 = -192 - camX;
  int visL = max(0, backX0);
  int visR = min(240, backX0 + 144);
  if (visR > visL) {
    for (int r = 0; r < 6; r++) {
      int ry0 = 40 + (r * 92) / 6;
      int ry1 = 40 + ((r + 1) * 92) / 6;
      int th = ry1 - ry0;
      for (int x = visL; x < visR; ) {
        int wxPos = (x + camX) + 192;
        int tileCol = wxPos / 16;
        int nextX = min(visR, (-192 - camX) + (tileCol + 1) * 16);
        if (nextX <= x) nextX = x + 1;
        bool par = ((tileCol + r) & 1) == 0;
        uint16_t corAz = (estAz == 1) ? ((tileCol & 1) == 0 ? cA : cB) : (par ? cA : cB);
        gfx->fillRect(x, ry0, nextX - x, th, corAz);
        if (!noite && estAz == 1 && (nextX - x) >= 6) {
          gfx->fillRect(x + (nextX - x) / 2, ry0 + th / 2, 2, 2, C_ESPUMA);
        } else if (!noite && estAz == 3 && par && (nextX - x) >= 8) {
          gfx->drawPixel(x + (nextX - x) / 2, ry0 + th / 2, C_ESPUMA);
        }
        if (!noite && nextX < visR) {
          gfx->drawFastVLine(nextX - 1, ry0, th, cGrout);
        }
        x = nextX;
      }
      if (!noite) {
        gfx->drawFastHLine(visL, ry1 - 1, visR - visL, cGrout);
      }
    }
    gfx->fillRect(visL, 132, visR - visL, 3, cTrim);
    if (!noite && estAz == 2) {
      for (int x = visL; x < visR; x += 8) gfx->drawFastHLine(x, 132, min(4, visR - x), C_ESPUMA);
    } else if (!noite && estAz == 4) {
      gfx->drawFastHLine(visL, 133, visR - visL, C_CREME);
    }
    gfx->fillRect(visL, 135, visR - visL, 1, cTrimOut);
  }

  // 2. Paredes laterais 2.5D em perspectiva de 1 ponto real (matemática inteira pura)
  for (int lado = 0; lado < 2; lado++) {
    int wxIni = (lado == 0) ? -240 : -48;
    int wxFim = (lado == 0) ? -192 : 0;
    for (int wx = wxIni; wx < wxFim; wx++) {
      int sx = wx - camX;
      if (sx < 0 || sx >= 240) continue;
      int d = (lado == 0) ? (-192 - wx) : (wx + 48); // 0 perto do fundo, 48 perto da frente
      int yBot = 136 + (d * 30) / 48;
      int yBase = yBot - 4;
      int yTopFull = 40 - (d * 30) / 48;
      int hFull = yBase - yTopFull;
      int colProf = (d < 10) ? 0 : ((d < 24) ? 1 : ((d < 43) ? 2 : 3));
      bool seamCol = (!noite) && (d == 10 || d == 24 || d == 43);

      for (int r = 0; r < 6; r++) {
        int ry0 = max(40, yTopFull + (r * hFull) / 6);
        int ry1 = min(yBase, yTopFull + ((r + 1) * hFull) / 6);
        if (ry1 <= ry0) continue;
        bool par = (estAz == 1) ? ((colProf & 1) != 0) : (((colProf + r) & 1) != 0);
        uint16_t corAz = seamCol ? cGrout : (par ? cA : cB);
        gfx->drawFastVLine(sx, ry0, ry1 - ry0, corAz);
        if (!noite && ry1 < yBase) {
          gfx->drawPixel(sx, ry1 - 1, cGrout);
        }
      }

      if (d < 14) {
        for (int y = 40 + ((wx + 1) & 1); y < yBase; y += 2) {
          if (((wx + y) & 1) == 0) gfx->drawPixel(sx, y, cTrimOut);
        }
      }
      gfx->drawFastVLine(sx, yBase, 3, cTrim);
      gfx->drawPixel(sx, yBot - 1, cTrimOut);
    }
  }

  int bc1 = -192 - camX;
  int bc2 = -49 - camX;
  if (bc1 >= 0 && bc1 < 240) gfx->drawFastVLine(bc1, 40, 96, cTrimOut);
  if (bc2 >= 0 && bc2 < 240) gfx->drawFastVLine(bc2, 40, 96, cTrimOut);

  // 3. Piso 2.5D editável em matemática inteira pura (world x = -240..0)
  int estPiso = constrain(banhoEquipado[4], 0, 4);
  for (int y = 136; y < 240; y++) {
    int xLw = (y < 166) ? (-192 - ((y - 136) * 48) / 30) : -240;
    int xRw = (y < 166) ? (-48 + ((y - 136) * 48) / 30) : 0;
    int xL = max(0, xLw - camX);
    int xR = min(240, xRw - camX);
    if (xR <= xL) continue;

    int dy = y - 102;
    int tileZ = 290 / dy;
    int tileW = max(8, (8 * dy) / 33);

    if (estPiso == 3) {
      int plankRow = 580 / dy;
      uint16_t cMA = noite ? 0x6224 : 0xEDD0;
      uint16_t cMB = noite ? 0x51C3 : 0xF6D5;
      uint16_t cFriso = noite ? 0x4162 : 0xBBE9;
      bool seamY = ((580 / (dy + 1)) != plankRow) && !noite;
      if (seamY) {
        gfx->drawFastHLine(xL, y, xR - xL, cFriso);
      } else {
        int plankW = tileW * 2;
        for (int x = xL; x < xR; ) {
          int wxPos = (x + camX) + 120 + (plankRow & 1) * tileW + 20 * plankW;
          int tileX = wxPos / plankW;
          int rem = wxPos % plankW;
          int segW = min(xR - x, plankW - rem);
          if (segW < 1) segW = 1;
          uint16_t corMad = (((tileX + plankRow) & 1) == 0) ? cMA : cMB;
          gfx->drawFastHLine(x, y, segW, corMad);
          if (!noite && rem == 0) gfx->drawPixel(x, y, cFriso);
          x += segW;
        }
      }
    } else {
      uint16_t cPA, cPB;
      if (noite) {
        if (estPiso == 1) { cPA = 0x4190; cPB = 0x51D3; }
        else if (estPiso == 2) { cPA = 0x212B; cPB = 0x3191; }
        else if (estPiso == 4) { cPA = 0x314E; cPB = 0x41B2; }
        else { cPA = 0x1947; cPB = 0x3191; }
      } else {
        if (estPiso == 1) { cPA = C_ROSA_DOCE; cPB = C_UI_FUNDO; }
        else if (estPiso == 2) { cPA = C_AGUA_RASA; cPB = C_CEU_PASTEL_3; }
        else if (estPiso == 4) { cPA = C_LAVANDA_2; cPB = C_CREME; }
        else { cPA = C_MENTA_2; cPB = C_CREME; }
      }
      for (int x = xL; x < xR; ) {
        int wxPos = (x + camX) + 120 + 20 * tileW;
        int tileX = wxPos / tileW;
        int segW = min(xR - x, tileW - (wxPos % tileW));
        if (segW < 1) segW = 1;
        bool par = ((tileX + tileZ) & 1) == 0;
        gfx->drawFastHLine(x, y, segW, par ? cPA : cPB);
        x += segW;
      }
    }

    if (y < 145) {
      uint16_t corAo = noite ? 0x212B : C_AGUA_RASA;
      if (estPiso == 1 && !noite) corAo = 0xC9CF;
      else if (estPiso == 3 && !noite) corAo = 0xBBE9;
      else if (estPiso == 4 && !noite) corAo = 0x69D5;
      for (int x = xL + (((xL + camX) ^ y) & 1); x < xR; x += 2) {
        int wx = x + camX;
        if (y < 140 || ((wx & 3) == 0)) gfx->drawPixel(x, y, corAo);
      }
    }
  }

  // Coordenadas estritamente espelhadas em torno de CX = 120 (quando camX = -240)
  const int CX = 120;
  const int BANHO_OFF = camX + 240;
  const int DIST_LATERAL = 56;
  const int espelhoX = CX - BANHO_OFF;
  const int pratX    = (CX - 50) - BANHO_OFF;
  const int toalhaX  = (CX + 50) - BANHO_OFF;
  const int vasoX    = (CX - DIST_LATERAL) - BANHO_OFF;
  const int banheiraX = CX - BANHO_OFF;
  const int piaX     = (CX + DIST_LATERAL) - BANHO_OFF;

  // 4. Espelho maior (+25%) centralizado em CX
  desenharEspelhoBanho(banhoEquipado[2], espelhoX, 70, noite);

  // 5. Prateleira / Decoração (esq) e Toalha (dir) estritamente espelhadas
  desenharPrateleiraBanho(banhoEquipado[3], pratX, 84, noite);
  desenharToalhaBanho(banhoEquipado[7], toalhaX, 72, noite);

  // 6. Móveis de chão rente à parede do fundo + Tapetinho na frente da Banheira + Cocozinhos
  desenharPrivada25D(vasoX, 139, noite);
  desenharBanheira25D(banheiraX, 149, noite);
  desenharPiaBanho(banhoEquipado[6], piaX, 138, noite, true);
  desenharTapeteBanho(banhoEquipado[7], banheiraX, 177, noite);
  for (int c = 0; c < 3; c++) {
    if (cocoSlot[c]) {
      desenharCoco25D(cocosPosX[c] - camX, cocosPosY[c], c, noite);
    }
  }
}

void desenharDivisoriaCasa3D(int dx, bool noite) {
  if (dx < -20 || dx > 260) return;
  uint16_t corDivOut = noite ? 0x18C7 : 0x8C55;
  // Batente / divisória vertical fofa em x = 0 entre Banheiro e Quarto
  gfx->fillRect(dx - 5, 40, 10, 127, corDivOut);
  gfx->fillRect(dx - 3, 40, 6, 126, noite ? 0x3191 : C_CREME);
  gfx->fillRect(dx - 1, 46, 2, 118, noite ? 0x212B : C_UI_FUNDO);

  // Arco decorativo no topo da passagem
  gfx->fillRoundRect(dx - 15, 40, 30, 12, 4, corDivOut);
  gfx->fillRoundRect(dx - 13, 41, 26, 9, 3, noite ? 0x41B0 : C_UI_DESTAQUE);
  gfx->fillCircle(dx, 46, 4, 0xC9CF);
  gfx->fillCircle(dx, 46, 2, C_ROSA_CHQ);

  // Soleira discreta no chão
  gfx->fillRect(dx - 2, 166, 4, 74, noite ? 0x212B : 0xAD78);
  gfx->drawLine(dx - 2, 166, dx - 2, 239, corDivOut);
  gfx->drawLine(dx + 2, 166, dx + 2, 239, corDivOut);
}

void desenharSinalSujeiraPet(int px, int petTopY) {
  // 3 ondinhas/nuvenzinhas fofas de poeira animadas flutuando ao redor do pet
  static const int8_t offX[3] = {-22, 20, -14};
  static const int8_t offY[3] = {12, 4, -6};
  for (int i = 0; i < 3; i++) {
    int drift = ((int)(animBounce * 2.0f + i * 2)) % 5;
    int wx0 = px + offX[i] + (int)round(sin(animBounce * 1.1f + i * 1.7f) * 2.0f);
    int wy0 = petTopY + offY[i] - drift;
    // Nuvenzinha discreta de poeira
    gfx->fillCircle(wx0, wy0, 3, C_LILAS);
    gfx->fillCircle(wx0 + 3, wy0 - 1, 2, C_AREIA_SOMBRA);
    gfx->drawPixel(wx0 - 1, wy0 - 1, 0x69D5);
    // Ondinha acima da poeira com drawPixel
    for (int k = 0; k < 6; k++) {
      int ox = wx0 + (int)round(sin(animBounce * 1.5f + k * 0.9f + i) * 1.4f);
      int oy = wy0 - 4 - k;
      gfx->drawPixel(ox, oy, (k < 3) ? C_ROXO_TELHA : C_LILAS);
    }
  }
  // Gotinha/aviso discreto ao lado da cabeça
  int gx = px + 18;
  int gy = petTopY - 2 + (int)round(sin(animBounce * 1.5f) * 1.5f);
  gfx->fillTriangle(gx, gy - 4, gx - 3, gy + 1, gx + 3, gy + 1, 0x345B);
  gfx->fillCircle(gx, gy + 1, 3, 0x345B);
  gfx->fillCircle(gx, gy + 1, 2, C_AGUA_RASA);
  gfx->drawPixel(gx - 1, gy, C_ESPUMA);
}

void desenharBrilhoBanho(int cx, int cy) {
  float t = (float)(18 - animBrilhoBanho) / 18.0f;
  int dist = 10 + (int)(t * 24.0f);
  static const int8_t dxDir[6] = {-1, 1, -1, 1, 0, 0};
  static const int8_t dyDir[6] = {-1, -1, 0, 0, -1, 1};
  for (int i = 0; i < 6; i++) {
    int sx = cx + dxDir[i] * dist;
    int sy = cy - 18 + dyDir[i] * (dist / 2) - (int)(t * 10.0f);
    if (sy < 46) continue;
    if ((i % 2) == 0) {
      desenharEstrelinhaMapa(sx, sy);
    } else {
      uint16_t c = ((animBrilhoBanho + i) % 2 == 0) ? C_AMARELO_LUZ : C_ROSA_CHQ;
      gfx->drawPixel(sx, sy, C_ESPUMA);
      gfx->drawPixel(sx - 1, sy, c);
      gfx->drawPixel(sx + 1, sy, c);
      gfx->drawPixel(sx, sy - 1, c);
      gfx->drawPixel(sx, sy + 1, c);
    }
  }
}

void desenharEsponjaGigante(int sx, int sy) {
  // Esponja amarela gigante (58x40) com furinhos laranjas, contorno âmbar e espuma em lavanda/azul-claro
  gfx->fillRoundRect(sx - 30, sy - 20, 60, 40, 10, 0xB3C3);
  gfx->fillRoundRect(sx - 28, sy - 18, 56, 36, 9, C_AMARELO_LUZ);
  gfx->fillRoundRect(sx - 28, sy + 6, 56, 12, 6, C_OURO);

  // Furinhos laranjas da esponja
  static const int8_t fX[7] = {-18, -5, 10, 20, -12, 3, 15};
  static const int8_t fY[7] = {-9, -11, -7, -10, 4, 2, 7};
  static const uint8_t fR[7] = {4, 3, 5, 3, 4, 5, 3};
  for (int i = 0; i < 7; i++) {
    gfx->fillCircle(sx + fX[i], sy + fY[i], fR[i], C_LARANJA_TELHA);
    gfx->drawPixel(sx + fX[i] - 1, sy + fY[i] - 1, 0xB3C3);
  }

  // Brilho e espuma na base da esponja
  gfx->fillRect(sx - 20, sy - 15, 22, 3, C_ESPUMA);
  gfx->fillCircle(sx - 18, sy + 18, 6, C_ESPUMA);
  gfx->fillCircle(sx - 4, sy + 19, 7, C_ESPUMA);
  gfx->fillCircle(sx + 12, sy + 18, 6, C_ESPUMA);
  gfx->drawCircle(sx - 18, sy + 18, 6, 0x8C55);
  gfx->drawCircle(sx - 4, sy + 19, 7, 0x8C55);
  gfx->drawCircle(sx + 12, sy + 18, 6, 0x8C55);
}

void desenharAnimacaoBanhoTelaInteira(int px, int petTopY) {
  float prog = (float)(ANIM_BANHO_DURACAO - animBanhoTimer) / (float)ANIM_BANHO_DURACAO;

  // Dados das 28 bolhas grandes cobrindo a tela toda
  static const uint8_t bxTab[28] = {
    18, 44, 72, 98, 126, 154, 182, 214,
    28, 58, 86, 114, 142, 170, 198, 224,
    14, 52, 92, 132, 166, 206, 38, 76,
    118, 158, 192, 220
  };
  static const uint8_t byTab[28] = {
    218, 202, 226, 194, 212, 200, 224, 208,
    168, 152, 176, 144, 162, 150, 174, 158,
    116, 102, 124, 96, 112, 104, 68, 54,
    76, 48, 64, 86
  };
  static const uint8_t brTab[28] = {
    14, 18, 12, 20, 15, 17, 13, 19,
    16, 11, 21, 14, 18, 12, 16, 15,
    19, 13, 17, 22, 14, 18, 15, 12,
    20, 16, 13, 17
  };

  if (prog < 0.25f) {
    // Fase 1 (0%..25%): Pet pula na banheira e gira soltando gotinhas!
    float p1 = prog / 0.25f;
    for (int i = 0; i < 8; i++) {
      float ang = -3.14159f + (float)i * (3.14159f / 7.0f);
      float dist = 10.0f + p1 * 34.0f;
      int gx = px + (int)round(cos(ang) * dist);
      int gy = (petTopY + 24) + (int)round(sin(ang) * (dist * 0.65f)) + (int)(p1 * p1 * 18.0f);
      if (gx < 0 || gx >= 240 || gy < 0 || gy >= 240) continue;
      gfx->fillCircle(gx, gy, 3, (i % 2 == 0) ? C_AGUA_RASA : C_CEU_PASTEL_3);
      gfx->drawCircle(gx, gy, 3, 0x345B);
      gfx->drawPixel(gx - 1, gy - 1, C_ESPUMA);
    }
  } else if (prog < 0.75f) {
    // Fase 2 (25%..75%): Muralha de espuma + 28 bolhas grandes + Esponja amarela gigante
    float p2 = (prog - 0.25f) / 0.50f;
    float cover = min(1.0f, p2 * 2.2f);
    int foamTopY = 240 - (int)(cover * 260.0f);

    if (foamTopY < 240) {
      int rectY = max(0, foamTopY);
      gfx->fillRect(0, rectY, 240, 240 - rectY, C_ESPUMA);
      if (foamTopY > -20) {
        for (int cxF = 0; cxF <= 240; cxF += 22) {
          int wobble = (int)round(sin(p2 * 14.0f + cxF * 0.1f) * 4.0f);
          gfx->fillCircle(cxF, foamTopY + wobble, 16, C_ESPUMA);
          gfx->drawCircle(cxF, foamTopY + wobble, 16, 0x8C55);
        }
        gfx->fillRect(0, max(0, foamTopY + 8), 240, 240 - max(0, foamTopY + 8), C_ESPUMA);
      }
    }

    for (int i = 0; i < 28; i++) {
      int r = brTab[i];
      int cxB = bxTab[i] + (int)round(sin(p2 * 12.0f + i) * 6.0f);
      int cyB = byTab[i] - (int)(p2 * 26.0f) + (int)(cos(p2 * 9.0f + i) * 4.0f);
      if (cyB + r < foamTopY) continue;
      uint16_t corFill = (i % 3 == 0) ? C_ESPUMA : ((i % 3 == 1) ? C_CEU_PASTEL_3 : C_AGUA_RASA);
      uint16_t corOut = (i % 2 == 0) ? 0x8C55 : 0x345B;
      gfx->fillCircle(cxB, cyB, r, corFill);
      gfx->drawCircle(cxB, cyB, r, corOut);
      int sp = max(2, r / 2);
      gfx->drawPixel(cxB - sp, cyB - sp, C_ESPUMA);
      gfx->drawPixel(cxB - sp + 1, cyB - sp, C_BRANCO);
    }

    int sx = 120 + (int)round(sin(p2 * 3.14159f * 4.5f) * 72.0f);
    int sy = 48 + (int)round((0.5f - 0.5f * cos(p2 * 3.14159f * 2.0f)) * 140.0f);
    desenharEsponjaGigante(sx, sy);
  } else {
    // Fase 3 (75%..100%): Cortina de água turquesa com borda de espuma + dithering descendo de y=0 a y=240
    float p3 = (prog - 0.75f) / 0.25f;
    int curtainY = (int)(p3 * 275.0f);

    if (curtainY < 240) {
      int rectY = max(0, curtainY);
      gfx->fillRect(0, rectY, 240, 240 - rectY, C_ESPUMA);
      for (int i = 0; i < 28; i++) {
        int r = brTab[i];
        int cxB = bxTab[i];
        int cyB = byTab[i] - 24;
        if (cyB - r < curtainY) continue;
        uint16_t corFill = (i % 3 == 0) ? C_ESPUMA : C_CEU_PASTEL_3;
        gfx->fillCircle(cxB, cyB, r, corFill);
        gfx->drawCircle(cxB, cyB, r, 0x8C55);
        gfx->drawPixel(cxB - r / 2, cyB - r / 2, C_ESPUMA);
      }
    }

    // Dithering no rastro superior da onda de água turquesa
    for (int dy = -34; dy < -18; dy++) {
      int wy = curtainY + dy;
      if (wy < 0 || wy >= 240) continue;
      for (int x = (wy & 1); x < 240; x += 2) {
        if (dy > -26 || ((x + wy) % 4 == 0)) {
          gfx->drawPixel(x, wy, (dy > -26) ? C_AGUA_RASA : C_CEU_PASTEL_3);
        }
      }
    }

    // Cortina/onda turquesa brilhante + borda de espuma branca
    int waveTop = max(0, curtainY - 18);
    int waveBot = min(240, curtainY + 6);
    if (waveBot > waveTop) {
      gfx->fillRect(0, waveTop, 240, waveBot - waveTop, C_AGUA_RASA);
    }
    for (int x = 8; x < 240; x += 24) {
      int sy = curtainY - 12;
      if (sy >= 0 && sy + 10 < 240) gfx->fillRect(x, sy, 3, 10, C_CEU_PASTEL_3);
    }
    for (int cxW = 0; cxW <= 240; cxW += 18) {
      int wy = curtainY + 4 + (int)round(sin(p3 * 16.0f + cxW * 0.15f) * 3.0f);
      gfx->fillCircle(cxW, wy, 10, C_ESPUMA);
      gfx->drawCircle(cxW, wy, 10, C_AGUA_RASA);
    }

    // Estrelinhas brilhando no pet já revelado acima da onda!
    static const int8_t stX[6] = {-28, 26, -18, 20, 0, -32};
    static const int8_t stY[6] = {-22, -20, 2, 6, -34, -8};
    for (int i = 0; i < 6; i++) {
      int sx = px + stX[i];
      int sy = petTopY + 18 + stY[i];
      if (sy >= 42 && sy < curtainY - 14) {
        desenharEstrelinhaMapa(sx, sy);
      }
    }
  }
}

void desenharBalaoCoracaoPulsante(int px, int petTopY) {
  float pulse = 0.5f + 0.5f * sin(animBounce * 1.4f);
  int bx = constrain(px + 20, 32, 198);
  int by = constrain(petTopY - 4 - (int)round(pulse * 2.0f), 46, 130);
  int bw = (pulse > 0.55f) ? 18 : 16;
  int bh = (pulse > 0.55f) ? 16 : 14;

  gfx->fillTriangle(bx + 1, by + bh - 5, bx + 1, by + bh - 1, bx - 4, by + bh + 1, 0x8C55);
  gfx->fillRoundRect(bx, by, bw, bh, 5, 0x8C55);
  gfx->fillRoundRect(bx + 1, by + 1, bw - 2, bh - 2, 4, C_ESPUMA);
  gfx->fillTriangle(bx + 2, by + bh - 5, bx + 2, by + bh - 2, bx - 2, by + bh, C_ESPUMA);

  int hx = bx + (bw - 8) / 2;
  int hy = by + (bh - 7) / 2;
  desenharSprite8x8(icone_coracao, hx, hy, 1);
}

void desenharMaozinhaCafune(int hx, int hy) {
  gfx->fillRoundRect(hx - 6, hy - 4, 12, 9, 4, 0x92A7);
  gfx->fillCircle(hx - 4, hy + 4, 3, 0x92A7);
  gfx->fillCircle(hx, hy + 5, 3, 0x92A7);
  gfx->fillCircle(hx + 4, hy + 4, 3, 0x92A7);

  gfx->fillRoundRect(hx - 5, hy - 3, 10, 7, 3, C_CREME);
  gfx->fillCircle(hx - 4, hy + 4, 2, C_CREME);
  gfx->fillCircle(hx, hy + 5, 2, C_CREME);
  gfx->fillCircle(hx + 4, hy + 4, 2, C_CREME);

  gfx->fillEllipse(hx, hy, 3, 2, C_ROSA_CHQ);
  gfx->drawPixel(hx - 3, hy - 2, C_ESPUMA);
}

void desenharCoracoesArcoCafune(int px, int petTopY) {
  float prog = (float)(28 - animCarinho) / 28.0f;
  static const int8_t arcDir[5] = {-2, -1, 0, 1, 2};
  for (int i = 0; i < 5; i++) {
    float ti = prog * 1.30f - (float)i * 0.08f;
    if (ti <= 0.0f || ti > 1.0f) continue;
    int cxH = px + (int)round((float)arcDir[i] * ti * 18.0f);
    int cyH = petTopY - 8 - (int)round(sin(ti * 1.57f) * 32.0f) - (i % 2) * 4;
    if (cyH < 44) continue;
    int esc = (i == 2 || i == 0) ? 2 : 1;
    desenharSprite8x8(icone_coracao, cxH - 4 * esc, cyH, esc);
  }
}

void desenharComidaCortadaCutscene(int id, int x, int y, int escala, int startLin) {
  if (id < 0 || id >= TOTAL_COMIDAS) id = 0;
  if (startLin < 0) startLin = 0;
  if (startLin >= 16) return;
  for (int lin = startLin; lin < 16; lin++) {
    for (int col = 0; col < 16; col++) {
      char ch = (char)pgm_read_byte(&SPRITES_COMIDAS[id][lin][col]);
      if (ch < 'A' || ch > 'Z') continue;
      uint16_t cor = pgm_read_word(&PALETA_COMIDA_AZ[ch - 'A']);
      if (cor == 0) continue;
      if (escala <= 1) {
        gfx->drawPixel(x + col, y + lin, cor);
      } else {
        gfx->fillRect(x + col * escala, y + lin * escala, escala, escala, cor);
      }
    }
  }
}

void desenharCutsceneComida() {
  float t = tempoCutsceneComida;
  float tReacao = constrain((t - 2.15f) / 0.35f, 0.0f, 1.0f);

  // 1. Degradê pastel liso linha-a-linha com transição gradual (sem faixas duras/piscantes)
  uint16_t cBaseTop = 0xFFF5; // Creme-baunilha clarinho
  uint16_t cBaseMid = 0xFF19; // Creme-pêssego suave
  uint16_t cBaseBot = 0xFEBA; // Rosa-pêssego clarinho

  uint16_t cAlvoTop = cBaseTop, cAlvoMid = cBaseMid, cAlvoBot = cBaseBot;
  if (reacaoComidaTipo == 1) { // NORMAL: aquece para creme-dourado -> rosa-algodão clarinho
    cAlvoTop = 0xFF93;
    cAlvoMid = 0xFEFB;
    cAlvoBot = C_ROSA_DOCE;
  } else if (reacaoComidaTipo == 2) { // AMOU: rosa-chiclete pastel -> lavanda luminosa -> amarelo-manteiga
    cAlvoTop = 0xFC78;
    cAlvoMid = 0xE73F;
    cAlvoBot = 0xFF92;
  } else if (reacaoComidaTipo == 3) { // ECA: lavanda-nublado -> azul-acinzentado pastel
    cAlvoTop = 0xBDD9;
    cAlvoMid = 0xA537;
    cAlvoBot = 0x8C75;
  }

  uint16_t cTop = (tReacao > 0.0f) ? lerpColor565(cBaseTop, cAlvoTop, tReacao) : cBaseTop;
  uint16_t cMid = (tReacao > 0.0f) ? lerpColor565(cBaseMid, cAlvoMid, tReacao) : cBaseMid;
  uint16_t cBot = (tReacao > 0.0f) ? lerpColor565(cBaseBot, cAlvoBot, tReacao) : cBaseBot;

  for (int y = 0; y < 240; y++) {
    uint16_t cLin = (y < 120)
      ? lerpColor565(cTop, cMid, (float)y / 119.0f)
      : lerpColor565(cMid, cBot, (float)(y - 120) / 119.0f);
    gfx->drawFastHLine(0, y, 240, cLin);
  }

  // Bolinhas pastel sutis no fundo (sem piscar)
  uint16_t cDot = blendFast565(cTop, C_ESPUMA, (reacaoComidaTipo == 3 && tReacao > 0.5f) ? 45 : 95);
  static const uint8_t dotX[8] = {38, 86, 152, 202, 54, 188, 28, 212};
  static const uint8_t dotY[8] = {54, 88, 52, 78, 128, 124, 104, 108};
  for (int i = 0; i < 8; i++) {
    gfx->fillCircle(dotX[i], dotY[i], (i % 2 == 0) ? 4 : 3, cDot);
  }

  // Partículas / Halo mágico / Chuva de reação atrás do pet
  if (tReacao > 0.10f) {
    float tR = t - 2.15f;
    if (reacaoComidaTipo == 2) { // AMOU!!: 2 anéis de halo mágico expansivo + chuva rica de 17 partículas variadas
      for (int ring = 0; ring < 2; ring++) {
        float hPh = fmod(tR * 0.80f + ring * 0.50f, 1.0f);
        int rHalo = 36 + (int)(hPh * 56.0f);
        uint8_t aHalo = (uint8_t)((1.0f - hPh) * 185.0f);
        uint16_t cHalo = blendFast565(cMid, (ring == 0) ? C_ESPUMA : C_AMARELO_LUZ, aHalo);
        gfx->drawCircle(120, 122, rHalo, cHalo);
        gfx->drawCircle(120, 122, rHalo + 1, cHalo);
      }
      // 5 corações grandes 7x6 + 4 corações pequenos 5x4 + 4 estrelinhas '+' + 4 confetes pastel
      for (int i = 0; i < 5; i++) {
        float ph = fmod(tR * 0.54f + i * 0.20f, 1.0f);
        int hy = 168 - (int)(ph * 124.0f);
        int hx = 28 + i * 44 + (int)round(sin(t * 3.2f + i * 1.4f) * 8.0f);
        if (hy >= 46 && hy < 170) desenharSprite8x8(icone_coracao, hx - 4, hy, 1);
      }
      for (int i = 0; i < 4; i++) {
        float ph = fmod(tR * 0.68f + i * 0.25f + 0.12f, 1.0f);
        int py = 166 - (int)(ph * 116.0f);
        int px = 42 + i * 50 + (int)round(cos(t * 2.8f + i * 1.7f) * 7.0f);
        if (py >= 48 && py < 168) {
          uint16_t ch = (i % 2 == 0) ? C_ROSA_CHQ : C_ROSA_DOCE;
          gfx->drawPixel(px - 1, py, ch); gfx->drawPixel(px + 1, py, ch);
          gfx->drawFastHLine(px - 2, py + 1, 5, ch);
          gfx->drawFastHLine(px - 1, py + 2, 3, ch);
          gfx->drawPixel(px, py + 3, ch);
        }
      }
      for (int i = 0; i < 4; i++) {
        int sx = 34 + ((i * 53 + 11) % 172) + (int)round(cos(t * 2.5f + i) * 5.0f);
        int sy = 50 + ((i * 31 + (int)(tR * 28.0f)) % 110);
        gfx->drawFastHLine(sx - 3, sy, 7, C_AMARELO_LUZ);
        gfx->drawFastVLine(sx, sy - 3, 7, C_AMARELO_LUZ);
        gfx->drawPixel(sx, sy, C_ESPUMA);
      }
      static const uint16_t cConf[4] = {C_ROSA_CHQ, C_AMARELO_LUZ, C_AGUA_RASA, C_LILAS};
      for (int i = 0; i < 4; i++) {
        float ph = fmod(tR * 0.60f + i * 0.24f + 0.08f, 1.0f);
        int cyP = 50 + (int)(ph * 114.0f);
        int cxP = 26 + ((i * 57 + 23) % 188) + (int)round(sin(t * 4.0f + i) * 6.0f);
        gfx->fillRect(cxP, cyP, 3, 3, cConf[i]);
      }
    } else if (reacaoComidaTipo == 3) { // ECA!!: chuvinha vertical densa (14 risquinhos caindo)
      uint16_t corChuva = blendFast565(cMid, C_CEU_PASTEL_3, 155);
      for (int i = 0; i < 14; i++) {
        int lx = 20 + i * 15 + ((i % 2) * 4);
        int ly = 44 + (((int)(tR * 64.0f) + i * 19) % 120);
        if (ly + 11 < 172) gfx->drawFastVLine(lx, ly, 11, corChuva);
      }
    }
  }

  // 2. Pet centralizado em x=120 atrás da mesinha em ZOOM REAL (escala 1.90x)
  float sEsc = petEscalaExtra;
  int sExpr = comerExpr;
  float sYaw = petYaw;

  petEscalaExtra = 1.90f;
  float cutYaw = 0.0f;
  int cutDx = 0;
  int cutGroundY = 174;
  bool cutAndando = false;

  if (t < 0.25f) {
    comerExpr = 2; // Curioso enquanto o Iris abre
  } else if (t < 1.55f) {
    if (reacaoComidaTipo == 3) {
      // ECA: 1 mordidinha cuidadosa entre 0.35s e 0.95s e recua levemente
      if (t >= 0.35f && t <= 0.95f) {
        comerExpr = 1;
        float pEca = (t - 0.35f) / 0.60f;
        cutGroundY = 174 + (int)round(sin(pEca * 3.14159f) * 5.0f);
      } else {
        comerExpr = 2;
        if (t > 0.95f) cutGroundY = 171;
      }
    } else {
      // NORMAL / AMOU: 3 ciclos de mordida inclinando em direção ao prato grande
      comerExpr = 1;
      float ciclo = (t - 0.25f) / 0.433f;
      float frac = ciclo - floor(ciclo);
      cutGroundY = 174 + (int)round(sin(frac * 3.14159f) * 7.0f);
    }
  } else if (t < 2.15f) {
    // Fase 2: Suspense neutro
    comerExpr = 2;
  } else {
    // Fase 3: Reação (2.15s..4.20s)
    float tR = t - 2.15f;
    if (reacaoComidaTipo == 1) {
      comerExpr = 3; // NHAM! normal
      if (tR < 1.15f) {
        cutGroundY = 174 - (int)round(fabs(sin(tR * 5.463f)) * 9.0f);
      }
    } else if (reacaoComidaTipo == 2) {
      comerExpr = 5; // AMOU!! êxtase total (olhos estrela + ':D')
      cutGroundY = 174 - (int)round(14.0f + sin(t * 7.5f) * 4.0f);
      cutYaw = sin(t * 4.8f) * 0.28f;
    } else {
      comerExpr = 4; // ECA!! drama anime
      cutDx = ((((int)(t * 34.0f)) % 2) * 4) - 2;
      cutGroundY = 171;
    }
  }

  float baseEsc = (estagio == 0) ? 0.85f : 1.0f;
  desenharPet25D(120 + cutDx, cutGroundY, baseEsc, cutYaw, animBounce, cutAndando, false, false, false, cBot);

  petEscalaExtra = sEsc;
  comerExpr = sExpr;
  petYaw = sYaw;

  // 3. Cenário da Mesinha em Close-Up (parte inferior, y = 170 em diante, sem vazios nas laterais)
  gfx->fillRoundRect(-8, 170, 256, 76, 22, 0x8C55);
  gfx->fillRoundRect(-6, 172, 252, 74, 20, C_CREME);
  gfx->fillRect(0, 172, 240, 4, C_ESPUMA);

  // Saia da toalha e barra rendada fofa (y = 207..240)
  gfx->fillRect(0, 210, 240, 30, C_UI_FUNDO);
  for (int rx = 8; rx <= 232; rx += 16) {
    gfx->fillCircle(rx, 208, 9, 0x8C55);
  }
  gfx->fillRect(0, 176, 240, 31, C_CREME);
  for (int rx = 8; rx <= 232; rx += 16) {
    gfx->fillCircle(rx, 207, 7, C_ESPUMA);
  }

  // Pratinho oval maior (rx = 34, ry = 10) centralizado em x=120, y=195
  gfx->fillEllipse(120, 195, 36, 11, 0x345B);
  gfx->fillEllipse(120, 194, 34, 10, C_ESPUMA);
  gfx->fillEllipse(120, 194, 25, 6, C_CEU_PASTEL_3);

  // Comida no prato em escala 3 (48x48 pixels, pousada dentro do pratinho em x=96, y=153)
  if (reacaoComidaTipo == 3) {
    int startLin = (t < 0.65f) ? 0 : 3;
    desenharComidaCortadaCutscene(comidaCutsceneId, 96, 153, 3, startLin);
  } else if (t < 1.50f) {
    int startLin = (t < 0.68f) ? 0 : ((t < 1.10f) ? 5 : 10);
    desenharComidaCortadaCutscene(comidaCutsceneId, 96, 153, 3, startLin);
  }

  // Migalhinhas coloridas durante mordidas (NORMAL / AMOU)
  if (reacaoComidaTipo != 3 && t >= 0.25f && t < 1.50f) {
    float fm = fmod((t - 0.25f) * 3.2f, 1.0f);
    int my1 = 158 + (int)(fm * 26.0f);
    int my2 = 162 + (int)(fmod(fm + 0.45f, 1.0f) * 24.0f);
    int my3 = 160 + (int)(fmod(fm + 0.72f, 1.0f) * 22.0f);
    gfx->fillRect(108, my1, 3, 3, C_OURO);
    gfx->fillRect(130, my2, 3, 3, C_ROSA_CHQ);
    gfx->fillRect(120, my3, 2, 2, C_CREME_AMARELO);
  }

  // 4. Balões, nuvem de tempestade, raio, gota e badges de Suspense / Reação
  if (t >= 1.55f && t < 2.15f) {
    int bx = 100, by = 38, bw = 40, bh = 18;
    gfx->fillTriangle(116, by + bh - 1, 124, by + bh - 1, 120, by + bh + 5, 0x8C55);
    gfx->fillRoundRect(bx, by, bw, bh, 6, 0x8C55);
    gfx->fillRoundRect(bx + 2, by + 2, bw - 4, bh - 4, 5, C_ESPUMA);
    gfx->fillTriangle(118, by + bh - 2, 122, by + bh - 2, 120, by + bh + 3, C_ESPUMA);
    int nDots = 1 + min(2, (int)((t - 1.55f) / 0.18f));
    const char *dotsTxt = (nDots == 1) ? "." : ((nDots == 2) ? ".." : "...");
    printCentralizado(bx, bw, by + 5, 1, 0x69D5, dotsTxt);
  } else if (t >= 2.15f) {
    float tR = t - 2.15f;
    if (reacaoComidaTipo == 1) {
      // NHAM!: 4 corações rosa subindo + brilho no prato limpo + pílula em y=26
      for (int i = 0; i < 4; i++) {
        float ph = fmod(tR * 0.65f + i * 0.25f, 1.0f);
        int hx = 64 + i * 37;
        int hy = 136 - (int)(ph * 54.0f);
        if (hy >= 52) desenharSprite8x8(icone_coracao, hx - 4, hy, 1);
      }
      int spX = 98 + ((int)(tR * 4.0f) % 2) * 44;
      gfx->drawFastHLine(spX - 3, 190, 7, C_ESPUMA);
      gfx->drawFastVLine(spX, 187, 7, C_AMARELO_LUZ);
      gfx->fillRoundRect(80, 26, 80, 20, 8, 0xC9CF);
      gfx->fillRoundRect(82, 28, 76, 16, 6, C_UI_FUNDO);
      printCentralizado(80, 80, 30, 2, 0xC9CF, "NHAM!");
    } else if (reacaoComidaTipo == 2) {
      // AMOU!!: brilho no prato limpo + badge pulsante em y=26 + estrelinhas laterais piscando
      int sp1X = 96 + ((int)(tR * 5.0f) % 2) * 48;
      gfx->drawFastHLine(sp1X - 3, 190, 7, C_AMARELO_LUZ);
      gfx->drawFastVLine(sp1X, 187, 7, C_AMARELO_LUZ);
      gfx->drawPixel(sp1X, 190, C_ESPUMA);
      int bPy = 26 + (int)round(sin(t * 7.0f) * 2.0f);
      gfx->fillRoundRect(72, bPy, 96, 20, 8, 0xC9CF);
      gfx->fillRoundRect(74, bPy + 2, 92, 16, 6, C_ROSA_CHQ);
      printCentralizado(72, 96, bPy + 4, 2, C_AMARELO_LUZ, "AMOU!!");
      if (((int)(t * 8.0f)) % 2 == 0) {
        desenharEstrelinhaMapa(64, bPy + 10);
        desenharEstrelinhaMapa(176, bPy + 10);
      } else {
        desenharEstrelinhaMapa(60, bPy + 8);
        desenharEstrelinhaMapa(180, bPy + 12);
      }
    } else if (reacaoComidaTipo == 3) {
      // ECA!!: Nuvem de tempestade centralizada (x=120, y~68) entre a pílula e a cabeça do pet
      int nx = 120, ny = 68 + (int)round(sin(t * 3.0f) * 1.2f);
      gfx->fillCircle(nx - 11, ny + 2, 7, 0x69D5);
      gfx->fillCircle(nx + 11, ny + 2, 7, 0x69D5);
      gfx->fillCircle(nx - 3, ny - 2, 8, 0x69D5);
      gfx->fillCircle(nx + 4, ny - 1, 7, 0x69D5);
      gfx->fillRect(nx - 11, ny + 1, 22, 8, 0x69D5);

      gfx->fillCircle(nx - 11, ny + 2, 5, 0xA537);
      gfx->fillCircle(nx + 11, ny + 2, 5, 0xA537);
      gfx->fillCircle(nx - 3, ny - 2, 6, 0xA537);
      gfx->fillCircle(nx + 4, ny - 1, 5, 0xA537);
      gfx->fillRect(nx - 11, ny + 1, 22, 6, 0xA537);

      gfx->fillCircle(nx - 3, ny - 3, 4, 0xCE7C);
      gfx->fillCircle(nx + 4, ny - 2, 4, 0xCE7C);
      gfx->fillCircle(nx - 10, ny + 1, 3, 0xCE7C);

      if (fmod(tR, 0.55f) < 0.16f) {
        int lx = nx + 1, ly = ny + 7;
        gfx->fillTriangle(lx, ly, lx - 4, ly + 6, lx + 1, ly + 6, 0x92A7);
        gfx->fillTriangle(lx - 1, ly + 5, lx + 3, ly + 5, lx - 3, ly + 12, 0x92A7);
        gfx->fillTriangle(lx, ly + 1, lx - 2, ly + 5, lx + 1, ly + 5, C_AMARELO_LUZ);
        gfx->fillTriangle(lx, ly + 5, lx + 2, ly + 5, lx - 2, ly + 10, C_OURO);
      }

      // Gota azul grande de suor escorrendo na lateral do rosto
      int gx = 160 + cutDx, gy = 100 + (int)(fmod(tR * 18.0f, 14.0f));
      gfx->fillTriangle(gx, gy - 8, gx - 5, gy + 1, gx + 5, gy + 1, 0x345B);
      gfx->fillCircle(gx, gy + 1, 5, 0x345B);
      gfx->fillTriangle(gx, gy - 5, gx - 3, gy + 1, gx + 3, gy + 1, C_AGUA_RASA);
      gfx->fillCircle(gx, gy + 1, 3, C_AGUA_RASA);
      gfx->drawPixel(gx - 1, gy, C_ESPUMA);

      // 3 ondinhas sinuosas verde-lilás de "eca" subindo da comida 48x48
      for (int w = 0; w < 3; w++) {
        int wxBase = 104 + w * 16;
        for (int k = 0; k < 10; k++) {
          int wx = wxBase + (int)round(sin(t * 8.0f + k * 0.85f + w) * 2.0f);
          int wy = 156 - k - (int)fmod(tR * 12.0f, 6.0f);
          gfx->drawPixel(wx, wy, (k < 5) ? 0x5B4A : C_LILAS);
        }
      }

      // Badge "ECA!!" tremendo levemente no topo (y = 26)
      int shakeBx = ((((int)(t * 32.0f)) % 2) * 2) - 1;
      gfx->fillRoundRect(78 + shakeBx, 26, 84, 20, 8, 0x69D5);
      gfx->fillRoundRect(80 + shakeBx, 28, 80, 16, 6, C_LILAS);
      printCentralizado(78 + shakeBx, 84, 30, 2, 0x69D5, "ECA!!");
    }
  }

  // 5. Iris Wipe de Entrada (0.00s..0.25s) e Saida (3.95s..4.20s)
  if (t < 0.25f || t > 3.95f) {
    int rIris = (t < 0.25f) ? (int)((t / 0.25f) * 170.0f) : (int)(max(0.0f, 4.20f - t) / 0.25f * 170.0f);
    for (int y = 0; y < 240; y++) {
      int dy = y - 120;
      if (abs(dy) >= rIris) {
        gfx->drawFastHLine(0, y, 240, C_ROSA_CHQ);
      } else {
        int hw = (int)sqrt((float)(rIris * rIris - dy * dy));
        int xL = 120 - hw;
        int xR = 120 + hw;
        if (xL > 0) gfx->drawFastHLine(0, y, xL, C_ROSA_CHQ);
        if (xR < 240) gfx->drawFastHLine(xR, y, 240 - xR, C_ROSA_CHQ);
      }
    }
    if (rIris > 2) {
      gfx->drawCircle(120, 120, rIris, C_AMARELO_LUZ);
      gfx->drawCircle(120, 120, rIris + 1, 0xC9CF);
    }
  }
}

void renderizarQuadroCompleto(bool piscando, int offsetY) {
  (void)offsetY;
  if (cutsceneComidaAtiva) {
    desenharCutsceneComida();
    desenharMolduraCircular();
    return;
  }
  int camX = (int)round(cameraCasaX);

  // 1. Banheiro (x = -240..0) + Quarto (x = 0..240) com câmera deslizante
  desenharBanheiro25D(camX, dormindo);

  if (camX > -240) {
    desenharParede(movelEquipado[0], 48 - camX, 40, 144, 96, dormindo);
    uint16_t corRodLuz  = dormindo ? 0x4A6E : C_ESPUMA;
    uint16_t corRodBody = dormindo ? 0x3191 : ((movelEquipado[0] == 1) ? C_AREIA : ((movelEquipado[0] == 2) ? C_LILAS : C_UI_BORDA));
    uint16_t corBaseParede = dormindo ? 0x18C7 : ((movelEquipado[0] == 1) ? 0xD509 : ((movelEquipado[0] == 2) ? 0xBD5A : 0xC9CF));
    gfx->fillRect(48 - camX, 132, 144, 1, corRodLuz);
    gfx->fillRect(48 - camX, 133, 144, 2, corRodBody);
    gfx->fillRect(48 - camX, 135, 144, 1, corBaseParede);
    desenharParedesLaterais3D(movelEquipado[0], dormindo, camX);
    desenharChaoPerspectiva3D(movelEquipado[1], dormindo, camX);

    // 2. Janela na parede central e Tapete em perspectiva no chão
    desenharJanela(movelEquipado[3], 120 - camX, 76, dormindo, climaAtual);
    desenharTapete(movelEquipado[2], 120 - camX, 178, dormindo);

    // 3. Objetos das estações no espaço 3D do Quarto
    desenharMovelEsq(movelEquipado[5], 44 - camX, 110);
    desenharMesaComida3D(34 - camX, 150);
    desenharGuardaRoupa3D(80 - camX, 122);

    ItemCatalogo camaIt;
    if (buscarItemMoveis(CAT_SALA_CAMA, (uint8_t)movelEquipado[4], camaIt)) {
      desenharCamaParam(165 - camX, 156, camaIt, false);
    }

    desenharPortaArredondada3D(198 - camX, 108);
  }

  // Divisória / arco fofo em x = 0 entre Banheiro e Quarto
  desenharDivisoriaCasa3D(0 - camX, dormindo);

  // 4. Motor de Personagem 2.5D (caminha livremente entre Banheiro e Quarto)
  float escPet = (estagio == 0) ? 0.85f : 1.05f;
  uint16_t corSombraChao = dormindo ? 0x212B : ((movelEquipado[1] == 1 && petX >= 0.0f) ? C_MADEIRA_LINHA : 0xAD78);
  int px = (int)round(petX) - camX;
  int pyGround = 176;
  if (animBanhoTimer > 0) {
    float progB = (float)(ANIM_BANHO_DURACAO - animBanhoTimer) / (float)ANIM_BANHO_DURACAO;
    if (progB < 0.25f) {
      pyGround = 176 - (int)((progB / 0.25f) * 18.0f);
    } else if (progB < 0.75f) {
      pyGround = 158;
    } else {
      float p3 = (progB - 0.75f) / 0.25f;
      pyGround = 158 + (int)(p3 * 18.0f);
    }
  }
  desenharPet25D(px, pyGround, escPet, petYaw, animBounce, petCaminhandoCasa, piscando, dormindo, false, corSombraChao);

  // 5. Efeitos
  int petTopY = (animBanhoTimer > 0 ? pyGround : (int)round(petY)) - (estagio == 0 ? 38 : 48);
  if (sujeiraAtiva && animBanhoTimer == 0) {
    desenharSinalSujeiraPet(px, petTopY);
  }
  if (animBrilhoBanho > 0 && animBanhoTimer == 0) {
    desenharBrilhoBanho(px, pyGround);
  }
  if (animLimpaCocoTimer > 0) {
    desenharBrilhoLimpaCoco(camX);
  }
  if (animCarinho > 0) {
    desenharCoracoesArcoCafune(px, petTopY);
    float progC = (float)(28 - animCarinho);
    int hx = px + (int)round(sin(progC * 0.85f) * 8.0f);
    int hy = petTopY - 10 + (int)round(fabs(sin(progC * 0.85f)) * 5.0f);
    desenharMaozinhaCafune(hx, hy);
  }
  if (pedindoCarinho && !dormindo && animCarinho == 0 && animBanhoTimer == 0) {
    desenharBalaoCoracaoPulsante(px, petTopY);
  }
  if (dormindo) {
    gfx->setTextColor(C_UI_DESTAQUE);
    gfx->setTextSize(2);
    gfx->setCursor(px + 18, petTopY - 8);
    gfx->print("Zzz");
  }
  if (animLevelUp > 0) {
    gfx->fillRoundRect(76, 86, 88, 18, 6, C_OUTLINE_ROSA);
    gfx->fillRoundRect(78, 88, 84, 14, 5, C_AMARELO_LUZ);
    gfx->setTextColor(C_OUTLINE_ROSA);
    gfx->setTextSize(1);
    gfx->setCursor(92, 91);
    gfx->print("LEVEL UP!");
  }

  // 6. Balão animado com efeito de mola sobre o pet quando perto de uma estação
  if (!popupFichaAberto && !popupArmarioAberto && animBanhoTimer == 0 && animCarinho == 0) {
    int est = obterEstacaoProximaQuarto();
    if (est >= 0) {
      int balaoId = est;
      const char *txtBalao = "! FICHA LV";
      if (est == 0) txtBalao = "! COMER";
      else if (est == 1) txtBalao = "! ARMARIO";
      else if (est == 2) {
        txtBalao = pedindoCarinho ? "! CARINHO" : "! FICHA LV";
        balaoId = pedindoCarinho ? 6 : 2;
      }
      else if (est == 3) txtBalao = dormindo ? "! ACORDAR" : "! DORMIR";
      else if (est == 4) txtBalao = "! SAIR";
      else if (est == 5) txtBalao = "! BANHO";
      else if (est == 6) {
        txtBalao = "! LIMPAR";
        balaoId = 7;
      }
      desenharBalaoMola(px, petTopY, balaoId, txtBalao);
    } else {
      ultimoBalaoId = -1;
    }
  }

  // 7. Barra Topo limpa: Corações de Fome + Saldo de Moedas (sem menu fixo de botões)
  gfx->fillRect(0, 0, 240, 38, C_UI_FUNDO);
  gfx->fillRect(0, 0, 240, 12, C_UI_DESTAQUE);
  gfx->fillRect(0, 38, 240, 2, C_UI_BORDA);
  gfx->fillRect(0, 40, 240, 2, C_OUTLINE_ROSA);

  for (int i = 0; i < 4; i++) {
    desenharSprite8x8(icone_coracao, 54 + (i * 18), 21, 2, (i >= fome));
  }
  desenharSaldoMoedas(130, 21);
  if (animMoeda > 0) {
    char bufM[10];
    snprintf(bufM, sizeof(bufM), "+%d", ultimaMoedaGanha);
    gfx->setTextColor(C_ROSA_CHQ);
    gfx->setTextSize(1);
    gfx->setCursor(182, 46);
    gfx->print(bufM);
  }

  // 8. Animação exagerada de banho ocupando a tela toda (por cima da cena!)
  if (animBanhoTimer > 0) {
    desenharAnimacaoBanhoTelaInteira(px, petTopY);
  }

  // 9. Popups sobre a casa
  if (popupFichaAberto) {
    desenharPopupFicha();
  } else if (popupArmarioAberto) {
    desenharPopupArmario();
  }

  // 10. Moldura Circular
  desenharMolduraCircular();
}

static int8_t curvaIlhaLut[240];
static bool curvaLutPronta = false;

int curvaIlhaY(int sx) {
  if (!curvaLutPronta) {
    for (int i = 0; i < 240; i++) {
      float nx = (float)(i - 120) / 120.0f;
      curvaIlhaLut[i] = (int8_t)(nx * nx * 14.0f);
    }
    curvaLutPronta = true;
  }
  return (int)curvaIlhaLut[constrain(sx, 0, 239)];
}

void desenharArvoreIlha25D(int sx, int baseY) {
  if (sx <= -40 || sx >= 280) return;
  uint16_t cSombraG = 0x1CE8;
  uint16_t cCopaEscura = 0x1CE8;
  uint16_t cCopaMid = C_GRAMA_VIVA;
  uint16_t cCopaClara = C_GRAMA_LUZ;
  if (climaAtual == 2) {
    cCopaEscura = blendFast565(0x1CE8, C_MAR_PROFUNDO, 115);
    cCopaMid = blendFast565(C_GRAMA_VIVA, C_MAR_PROFUNDO, 89);
    cCopaClara = blendFast565(C_GRAMA_LUZ, C_AGUA_RASA, 64);
  }
  desenharSombraDither3D(sx + 2, baseY + 2, 11, 3, cSombraG);
  // Tronco curvo com contorno marrom-canela (0x92A7)
  gfx->fillRoundRect(sx - 3, baseY - 23, 7, 24, 2, 0x92A7);
  gfx->fillRect(sx - 2, baseY - 21, 5, 21, C_MADEIRA_CLARA);
  gfx->fillRect(sx - 2, baseY - 20, 2, 19, C_AREIA);
  gfx->fillRect(sx + 1, baseY - 19, 2, 18, C_MADEIRA_LINHA);
  // Copa em 3 camadas sombreadas com contorno verde-esmeralda (0x2C4A)
  gfx->fillCircle(sx - 8, baseY - 22, 8, 0x2C4A);
  gfx->fillCircle(sx + 8, baseY - 22, 8, 0x2C4A);
  gfx->fillCircle(sx, baseY - 28, 10, 0x2C4A);
  gfx->fillCircle(sx - 8, baseY - 21, 6, cCopaEscura);
  gfx->fillCircle(sx + 8, baseY - 21, 6, cCopaEscura);
  gfx->fillCircle(sx, baseY - 24, 8, cCopaEscura);
  gfx->fillCircle(sx - 7, baseY - 23, 6, cCopaMid);
  gfx->fillCircle(sx + 7, baseY - 23, 5, cCopaMid);
  gfx->fillCircle(sx, baseY - 28, 8, cCopaMid);
  gfx->fillCircle(sx - 2, baseY - 30, 5, cCopaClara);
  gfx->fillCircle(sx + 4, baseY - 26, 4, cCopaClara);
  gfx->drawPixel(sx - 3, baseY - 32, C_AMARELO_LUZ);
  gfx->drawPixel(sx - 1, baseY - 33, C_AMARELO_LUZ);
  // Florzinhas/frutinhas na copa
  gfx->fillCircle(sx - 5, baseY - 23, 2, C_ROSA_CHQ);
  gfx->fillCircle(sx + 5, baseY - 27, 2, C_AMARELO_LUZ);
  gfx->drawPixel(sx + 2, baseY - 21, C_ESPUMA);
}

void desenharPredio3DIlha(int tipo, int bx, int by) {
  if (bx <= -75 || bx >= 315) return;

  // Sombra no passeio coerente com o piso
  desenharSombraDither3D(bx + 2, by + 3, 30, 6, 0xAD78);

  if (tipo == 4) { // Tenda do Arcade/Minigame em 3D (contorno azul-oceano 0x345B)
    gfx->fillRoundRect(bx - 24, by - 36, 48, 38, 4, 0x345B);
    gfx->fillRect(bx - 22, by - 34, 9, 34, C_ROSA_CHQ);
    gfx->fillRect(bx - 13, by - 34, 9, 34, C_AGUA_RASA);
    gfx->fillRect(bx - 4, by - 34, 8, 34, C_CREME);
    gfx->fillRect(bx + 4, by - 34, 9, 34, C_AGUA_RASA);
    gfx->fillRect(bx + 13, by - 34, 9, 34, C_ROSA_CHQ);
    // Cortina de entrada escura estrelada
    gfx->fillRoundRect(bx - 9, by - 20, 18, 20, 6, 0x345B);
    gfx->fillRoundRect(bx - 7, by - 18, 14, 18, 5, C_MAR_PROFUNDO);
    gfx->drawPixel(bx - 2, by - 11, C_AMARELO_LUZ);
    gfx->drawPixel(bx + 3, by - 14, C_ESPUMA);
    // Teto cônico 3D listrado
    gfx->fillTriangle(bx - 30, by - 34, bx + 30, by - 34, bx, by - 64, 0x345B);
    gfx->fillTriangle(bx - 27, by - 35, bx + 27, by - 35, bx, by - 61, C_AGUA_RASA);
    gfx->fillTriangle(bx - 12, by - 35, bx + 12, by - 35, bx, by - 61, C_ROSA_CHQ);
    for (int sx = bx - 24; sx <= bx + 24; sx += 12) {
      gfx->fillCircle(sx, by - 34, 4, (abs(sx - bx) % 24 == 0) ? C_ESPUMA : C_AMARELO_LUZ);
    }
    desenharEstrelinhaMapa(bx, by - 67);
    return;
  }

  // Fachada frontal + lateral 3D para Casa (0), Boutique (1), Móveis (2), Restaurante (3)
  uint16_t corParede = C_CREME;
  uint16_t corParedeLat = C_UI_BORDA;
  uint16_t corOutParede = 0x8C55;
  uint16_t corTelhado = C_ROSA_CHQ;
  uint16_t corTelhadoLat = 0xC9CF;
  uint16_t corOutTelhado = 0xC9CF;
  uint16_t corOutPorta = 0x92A7;

  if (tipo == 1) { // Boutique
    corParede = C_LAVANDA_2;
    corParedeLat = C_LILAS;
    corOutParede = 0x69D5;
    corTelhado = C_ROXO_TELHA;
    corTelhadoLat = 0x69D5;
    corOutTelhado = 0x69D5;
    corOutPorta = 0xC9CF;
  } else if (tipo == 2) { // Loja de Móveis
    corParede = C_CREME_AMARELO;
    corParedeLat = C_AREIA_SOMBRA;
    corOutParede = 0x92A7;
    corTelhado = C_LARANJA_TELHA;
    corTelhadoLat = 0x92A7;
    corOutTelhado = 0x81E3;
    corOutPorta = 0x92A7;
  } else if (tipo == 3) { // Restaurante
    corParede = C_ESPUMA;
    corParedeLat = C_UI_FUNDO;
    corOutParede = 0x8C55;
    corTelhado = C_VERMELHO_TEL;
    corTelhadoLat = 0xC9CF;
    corOutTelhado = 0xC9CF;
    corOutPorta = 0xC9CF;
  }

  // Parede lateral 3D à direita (+10px de profundidade)
  gfx->fillRoundRect(bx + 14, by - 34, 14, 36, 3, corOutParede);
  gfx->fillRect(bx + 16, by - 32, 10, 32, corParedeLat);
  // Parede frontal
  gfx->fillRoundRect(bx - 24, by - 34, 42, 36, 3, corOutParede);
  gfx->fillRect(bx - 22, by - 32, 38, 32, corParede);

  // Telhado 3D com lado inclinado
  gfx->fillTriangle(bx - 28, by - 32, bx + 20, by - 32, bx - 4, by - 56, corOutTelhado);
  gfx->fillTriangle(bx - 4, by - 56, bx + 20, by - 32, bx + 31, by - 32, corOutTelhado);
  gfx->fillTriangle(bx - 4, by - 56, bx + 31, by - 32, bx + 10, by - 54, corOutTelhado);
  gfx->fillTriangle(bx - 24, by - 34, bx + 17, by - 34, bx - 4, by - 53, corTelhado);
  gfx->fillTriangle(bx - 2, by - 53, bx + 18, by - 34, bx + 28, by - 34, corTelhadoLat);
  gfx->fillTriangle(bx - 2, by - 53, bx + 28, by - 34, bx + 9, by - 52, corTelhadoLat);

  // Porta central arredondada
  gfx->fillRoundRect(bx - 10, by - 20, 14, 21, 5, corOutPorta);
  gfx->fillRoundRect(bx - 8, by - 18, 10, 18, 4, (tipo == 0) ? C_MADEIRA_CLARA : C_UI_DESTAQUE);
  gfx->drawPixel(bx, by - 9, C_AMARELO_LUZ);

  if (tipo == 0) { // Casa do Pet: chaminé + janelinha azul + floreira
    gfx->fillRoundRect(bx + 6, by - 56, 8, 12, 2, 0x8C55);
    gfx->fillRect(bx + 7, by - 54, 6, 9, C_UI_FUNDO);
    gfx->fillRoundRect(bx - 20, by - 24, 9, 10, 2, 0x345B);
    gfx->fillRect(bx - 19, by - 23, 7, 8, C_AGUA_RASA);
    gfx->fillRect(bx - 21, by - 14, 11, 4, C_GRAMA_LUZ);
    gfx->drawPixel(bx - 18, by - 14, C_ROSA_CHQ);
    gfx->drawPixel(bx - 14, by - 14, C_AMARELO_LUZ);
  } else if (tipo == 1) { // Boutique: laço gigante no teto + vitrine com manequim
    gfx->fillCircle(bx - 9, by - 57, 5, 0xC9CF);
    gfx->fillCircle(bx + 1, by - 57, 5, 0xC9CF);
    gfx->fillCircle(bx - 9, by - 57, 3, C_ROSA_CHQ);
    gfx->fillCircle(bx + 1, by - 57, 3, C_ROSA_CHQ);
    gfx->fillCircle(bx - 4, by - 57, 2, C_AMARELO_LUZ);
    // Vitrine esquerda com manequim fofo
    gfx->fillRoundRect(bx - 21, by - 27, 10, 18, 2, 0x8C55);
    gfx->fillRect(bx - 20, by - 26, 8, 16, C_ESPUMA);
    gfx->fillCircle(bx - 16, by - 22, 2, C_CREME);
    gfx->fillTriangle(bx - 19, by - 13, bx - 13, by - 13, bx - 16, by - 20, C_ROSA_CHQ);
  } else if (tipo == 2) { // Loja de Móveis: vitrine com sofázinho + placa
    gfx->fillRoundRect(bx - 21, by - 26, 10, 15, 2, 0x92A7);
    gfx->fillRect(bx - 20, by - 25, 8, 13, C_CREME);
    gfx->fillRect(bx - 19, by - 18, 6, 4, C_ROSA_CHQ);
    gfx->fillRoundRect(bx - 8, by - 46, 10, 8, 2, C_AMARELO_LUZ);
    gfx->drawPixel(bx - 3, by - 42, 0xB3C3);
  } else if (tipo == 3) { // Restaurante: toldo listrado + bolinho no teto
    for (int tx = bx - 22; tx <= bx + 10; tx += 8) {
      gfx->fillRect(tx, by - 32, 4, 6, C_VERMELHO_TEL);
      gfx->fillRect(tx + 4, by - 32, 4, 6, C_ESPUMA);
    }
    gfx->fillRoundRect(bx - 10, by - 61, 14, 9, 3, 0x8C55);
    gfx->fillRect(bx - 8, by - 59, 10, 5, C_CREME);
    gfx->fillCircle(bx - 3, by - 62, 2, C_ROSA_CHQ);
  }
}

void desenharConchaIlha(int sx, int sy) {
  if (sx < -16 || sx > 256) return;
  uint16_t cConchaOut = 0x345B;
  // Sombrinha em dithering na beira da trilha
  for (int dx = -6; dx <= 6; dx += 2) gfx->drawPixel(sx + dx, sy + 4, C_AREIA_SOMBRA);
  // Conchinha perolada com contorno azul-oceano / framboesa suave
  gfx->fillEllipse(sx, sy, 7, 5, cConchaOut);
  gfx->fillRect(sx - 3, sy + 3, 6, 3, cConchaOut);
  gfx->fillEllipse(sx, sy, 6, 4, C_ROSA_DOCE);
  gfx->fillRect(sx - 2, sy + 3, 4, 2, C_MENTA_2);
  gfx->drawFastHLine(sx - 4, sy - 2, 8, C_ESPUMA);
  gfx->drawLine(sx, sy - 4, sx, sy + 3, 0xC9CF);
  gfx->drawLine(sx - 3, sy - 3, sx - 1, sy + 3, C_MENTA_1);
  gfx->drawLine(sx + 3, sy - 3, sx + 1, sy + 3, C_MENTA_1);
  gfx->drawPixel(sx - 2, sy - 2, C_ESPUMA);
  gfx->drawPixel(sx + 2, sy - 2, C_ESPUMA);

  // 2 micro estrelinhas '+' piscando alternadamente
  bool alt = (sin(tempoAnim * 6.5f) >= 0.0f);
  if (alt) {
    int x1 = sx - 8, y1 = sy - 5;
    gfx->drawPixel(x1, y1, C_ESPUMA);
    gfx->drawPixel(x1 - 1, y1, C_AMARELO_LUZ); gfx->drawPixel(x1 + 1, y1, C_AMARELO_LUZ);
    gfx->drawPixel(x1, y1 - 1, C_AMARELO_LUZ); gfx->drawPixel(x1, y1 + 1, C_AMARELO_LUZ);
  } else {
    int x2 = sx + 8, y2 = sy - 4;
    gfx->drawPixel(x2, y2, C_AMARELO_LUZ);
    gfx->drawPixel(x2 - 1, y2, C_ESPUMA); gfx->drawPixel(x2 + 1, y2, C_ESPUMA);
    gfx->drawPixel(x2, y2 - 1, C_ESPUMA); gfx->drawPixel(x2, y2 + 1, C_ESPUMA);
  }
}

void desenharExplosaoConcha(int camPx) {
  int sx = (int)round(animConchaBurstX) - camPx;
  if (sx < -24 || sx > 264) return;
  int sy = 192 + curvaIlhaY(constrain(sx, 0, 239));
  float p = 1.0f - min(1.0f, animConchaTimer / 0.7f);
  for (int i = 0; i < 6; i++) {
    float a = i * 1.0472f + p * 1.4f;
    float r = 4.0f + p * 16.0f;
    int px = sx + (int)round(cos(a) * r);
    int py = sy - 4 + (int)round(sin(a) * r * 0.7f);
    uint16_t col = (i % 2 == 0) ? C_AMARELO_LUZ : C_ESPUMA;
    gfx->drawFastHLine(px - 1, py, 3, col);
    gfx->drawLine(px, py - 1, px, py + 1, col);
  }
  int ty = sy - 14 - (int)round(p * 18.0f);
  gfx->setTextSize(1);
  gfx->setTextColor(0xB3C3);
  gfx->setCursor(sx - 10, ty + 1);
  gfx->print("+10$");
  gfx->setTextColor(C_AMARELO_LUZ);
  gfx->setCursor(sx - 11, ty);
  gfx->print("+10$");
}

void desenharBalaoIconeNpc(int bx, int by, int iconTipo) {
  uint16_t cLavanda = 0x8C55;
  gfx->fillRoundRect(bx - 8, by - 7, 16, 13, 4, cLavanda);
  gfx->fillRoundRect(bx - 7, by - 6, 14, 11, 3, C_ESPUMA);
  gfx->drawFastHLine(bx - 2, by + 6, 4, cLavanda);
  gfx->drawFastHLine(bx - 1, by + 5, 2, C_ESPUMA);
  gfx->drawPixel(bx, by + 7, cLavanda);

  if (iconTipo == 0) {
    // Coração rosa
    gfx->drawFastHLine(bx - 3, by - 3, 2, C_ROSA_CHQ);
    gfx->drawFastHLine(bx + 1, by - 3, 2, C_ROSA_CHQ);
    gfx->drawFastHLine(bx - 4, by - 2, 8, C_ROSA_CHQ);
    gfx->drawFastHLine(bx - 3, by - 1, 6, C_ROSA_CHQ);
    gfx->drawFastHLine(bx - 2, by, 4, C_ROSA_CHQ);
    gfx->drawFastHLine(bx - 1, by + 1, 2, C_ROSA_CHQ);
    gfx->drawPixel(bx - 2, by - 2, C_ESPUMA);
  } else if (iconTipo == 1) {
    // Nota musical
    gfx->fillCircle(bx - 2, by + 1, 2, C_ROSA_CHQ);
    gfx->drawLine(bx, by + 1, bx, by - 4, 0xC9CF);
    gfx->drawLine(bx, by - 4, bx + 3, by - 3, 0xC9CF);
    gfx->drawPixel(bx + 3, by - 2, 0xC9CF);
  } else {
    // Estrelinha dourada
    gfx->drawFastHLine(bx - 3, by - 1, 7, C_OURO);
    gfx->drawLine(bx, by - 4, bx, by + 2, C_OURO);
    gfx->drawFastHLine(bx - 2, by - 2, 5, C_AMARELO_LUZ);
    gfx->drawFastHLine(bx - 2, by, 5, C_AMARELO_LUZ);
    gfx->drawPixel(bx, by - 1, C_ESPUMA);
  }
}

void desenharPresenteNpcSubindo(int px, int py) {
  gfx->fillRoundRect(px - 6, py - 5, 12, 10, 2, 0xC9CF);
  gfx->fillRect(px - 5, py - 4, 10, 8, C_ROSA_CHQ);
  gfx->drawFastHLine(px - 5, py - 1, 10, C_AMARELO_LUZ);
  gfx->drawLine(px, py - 4, px, py + 3, C_AMARELO_LUZ);
  gfx->drawPixel(px - 2, py - 6, C_OURO);
  gfx->drawPixel(px + 2, py - 6, C_OURO);
  gfx->drawFastHLine(px - 1, py - 5, 3, C_AMARELO_LUZ);
  gfx->drawPixel(px - 8, py - 3, C_ESPUMA);
  gfx->drawPixel(px + 8, py - 4, C_AMARELO_LUZ);
}

static uint16_t cacheCeuMarIlha[150];
static int cacheClimaIlha = -1;
static uint16_t cacheMarBotIlha = 0;

static const int8_t sinLut32[32] = {
  0, 25, 49, 71, 90, 106, 118, 125,
  127, 125, 118, 106, 90, 71, 49, 25,
  0, -25, -49, -71, -90, -106, -118, -125,
  -127, -125, -118, -106, -90, -71, -49, -25
};

void renderizarMapa(bool piscando) {
  // 1. Cache em RAM para Céu (0..104) e Mar (105..149) sem recomputar lerpColor565 por frame
  if (cacheClimaIlha != climaAtual) {
    for (int y = 0; y < 105; y++) {
      cacheCeuMarIlha[y] = obterCorCeuClima(climaAtual, (float)y / 104.0f);
    }
    uint16_t cMTop, cMBot;
    if (climaAtual == 0) {
      cMTop = 0x1B9B; cMBot = 0x2E7C;
    } else if (climaAtual == 1) {
      cMTop = 0x7251; cMBot = 0xECAE;
    } else if (climaAtual == 2) {
      cMTop = 0x10AA; cMBot = 0x1332;
    } else {
      cMTop = 0x4B53; cMBot = 0x6C77;
    }
    cacheMarBotIlha = cMBot;
    for (int y = 105; y < 150; y++) {
      cacheCeuMarIlha[y] = lerpColor565(cMTop, cMBot, (float)(y - 105) / 54.0f);
    }
    cacheClimaIlha = climaAtual;
  }

  for (int y = 0; y < 150; y++) {
    gfx->drawFastHLine(0, y, 240, cacheCeuMarIlha[y]);
  }
  for (int y = 150; y < 159; y++) {
    gfx->drawFastHLine(0, y, 240, cacheMarBotIlha);
  }

  if (climaAtual == 0) {
    // Sol vibrante com halo translúcido em camadas via drawFastHLine + blendFast565
    uint16_t skySol = cacheCeuMarIlha[54];
    desenharDiscoFastH(186, 54, 21, blendFast565(skySol, C_AMARELO_LUZ, 41));
    desenharDiscoFastH(186, 54, 16, blendFast565(skySol, C_AMARELO_LUZ, 87));
    desenharDiscoFastH(186, 54, 12, C_OURO);
    desenharDiscoFastH(186, 54, 9, C_AMARELO_LUZ);
    desenharDiscoFastH(186, 54, 4, C_ESPUMA);
  } else if (climaAtual == 1) {
    // Sol alaranjado próximo ao horizonte com halo dourado translúcido
    uint16_t skySol = cacheCeuMarIlha[92];
    desenharDiscoFastH(178, 92, 23, blendFast565(skySol, C_AMARELO_LUZ, 46));
    desenharDiscoFastH(178, 92, 18, blendFast565(skySol, C_AMARELO_LUZ, 92));
    desenharDiscoFastH(178, 92, 13, C_LARANJA_TELHA);
    desenharDiscoFastH(178, 92, 9, C_AMARELO_LUZ);
  } else if (climaAtual == 2) {
    // Lua crescente amarela com halo noturno suave
    uint16_t skyLua = cacheCeuMarIlha[52];
    desenharDiscoFastH(66, 54, 18, blendFast565(skyLua, C_AMARELO_LUZ, 36));
    desenharDiscoFastH(66, 54, 14, blendFast565(skyLua, C_AMARELO_LUZ, 76));
    desenharDiscoFastH(66, 54, 10, C_AMARELO_LUZ);
    desenharDiscoFastH(71, 51, 9, cacheCeuMarIlha[50]);
    // Estrelinhas cintilantes variadas (contínuo via LUT)
    static const uint8_t stX[12] = {34, 92, 118, 142, 168, 196, 214, 48, 106, 154, 184, 206};
    static const uint8_t stY[12] = {66, 46, 74, 44, 62, 48, 70, 86, 88, 78, 90, 56};
    int phStBase = (int)(tempoAnim * 17.8f);
    for (int i = 0; i < 12; i++) {
      int tw = (int)sinLut32[(phStBase + i * 10) & 31];
      if (tw > -57) {
        uint16_t cSt = (i % 2 == 0) ? C_ESPUMA : C_AMARELO_LUZ;
        uint16_t cStFade = blendFast565(cacheCeuMarIlha[stY[i]], cSt, 128);
        gfx->drawPixel(stX[i], stY[i], cSt);
        if (i % 3 == 0) {
          gfx->drawPixel(stX[i] - 1, stY[i], cStFade);
          gfx->drawPixel(stX[i] + 1, stY[i], cStFade);
          gfx->drawPixel(stX[i], stY[i] - 1, cStFade);
          gfx->drawPixel(stX[i], stY[i] + 1, cStFade);
          if (tw > 44) {
            gfx->drawPixel(stX[i] - 2, stY[i], cStFade);
            gfx->drawPixel(stX[i] + 2, stY[i], cStFade);
          }
        } else if (i % 3 == 1) {
          gfx->drawPixel(stX[i] + 1, stY[i], cStFade);
          gfx->drawPixel(stX[i], stY[i] + 1, cStFade);
        }
      }
    }
    // Estrela cadente contínua
    if (estrelaCadT < 0.85f) {
      int pCad256 = (int)(estrelaCadT * 301.0f);
      int scx = 212 - ((pCad256 * 145) >> 8);
      int scy = 38 + ((pCad256 * 52) >> 8);
      if (scx > 16 && scx < 236 && scy < 98) {
        uint16_t skySc = cacheCeuMarIlha[scy];
        gfx->drawPixel(scx, scy, C_ESPUMA);
        gfx->drawPixel(scx + 1, scy, C_AMARELO_LUZ);
        for (int t = 1; t <= 7; t++) {
          uint16_t cCauda = blendFast565(skySc, C_ESPUMA, (uint8_t)(217 - t * 28));
          gfx->drawPixel(scx + t * 2, scy - (t * 3) / 4, cCauda);
        }
      }
    }
  }

  // 2. Nuvens translúcidas com frustum culling + passarinhos contínuos
  static const int nuvensY[5] = {54, 46, 62, 50, 68};
  int totalNuvens = (climaAtual == 3) ? 5 : ((climaAtual == 2) ? 2 : 4);
  for (int i = 0; i < totalNuvens; i++) {
    int nx = (int)round(nuvemMapaX[i]);
    if (nx > -40 && nx < 280) {
      int escN = (climaAtual == 2) ? 1 : ((i % 2 == 0) ? 2 : 1);
      desenharNuvemClima(nx, nuvensY[i], escN, climaAtual);
    }
  }

  if (climaAtual == 0 || climaAtual == 1) {
    uint16_t corPassaro = (climaAtual == 0) ? C_MAR_PROFUNDO : 0x69D5;
    static const uint8_t birdY[3] = {47, 61, 75};
    int phBird = (int)(tempoAnim * 18.3f);
    int phWing = (int)(tempoAnim * 81.5f);
    for (int b = 0; b < 3; b++) {
      int bx = (int)round(passaroX[b]);
      int by = birdY[b] + (((int)sinLut32[(phBird + b * 11) & 31] * 2) >> 7);
      if (bx >= 2 && bx < 238 && by >= 39 && by < 100) {
        bool asaUp = (sinLut32[(phWing + b * 11) & 31] >= 0);
        gfx->drawPixel(bx, by, corPassaro);
        if (asaUp) {
          gfx->drawPixel(bx - 1, by - 1, corPassaro);
          gfx->drawPixel(bx - 2, by - 2, corPassaro);
          gfx->drawPixel(bx + 1, by - 1, corPassaro);
          gfx->drawPixel(bx + 2, by - 2, corPassaro);
        } else {
          gfx->drawPixel(bx - 1, by, corPassaro);
          gfx->drawPixel(bx - 2, by + 1, corPassaro);
          gfx->drawPixel(bx + 1, by, corPassaro);
          gfx->drawPixel(bx + 2, by + 1, corPassaro);
        }
      }
    }
  }

  // 3. Brilho cintilante contínuo na água refletindo sol/lua (usando cache + LUT)
  int camPx = (int)round(cameraX);
  if (climaAtual != 3) {
    int refX = (climaAtual == 2) ? 66 : ((climaAtual == 1) ? 178 : 186);
    uint16_t cBrilhoAgua = (climaAtual == 1) ? C_AMARELO_LUZ : C_ESPUMA;
    int phSw = (int)(tempoAnim * 6.5f);
    int phPulse = (int)(tempoAnim * 22.9f);
    for (int s = 0; s < 10; s++) {
      int sy = 109 + (s * 3);
      int spread = 14 + s * 4;
      int sx = refX + (((int)sinLut32[(phSw * (1 + (s % 3)) + s * 9) & 31] * spread) >> 7);
      int pulse256 = 128 + (int)sinLut32[(phPulse + s * 7) & 31];
      int len = 2 + (pulse256 > 166 ? 2 : (pulse256 > 90 ? 1 : 0));
      if (sx >= 4 && sx + len < 236 && sy < 142) {
        uint8_t aBrilho = (uint8_t)(89 + (pulse256 >> 1));
        gfx->drawFastHLine(sx, sy, len, blendFast565(cacheCeuMarIlha[sy], cBrilhoAgua, aBrilho));
      }
    }
  }

  uint16_t cMarBot = cacheMarBotIlha;
  uint16_t cGramaSombra = 0x1CE8;
  uint16_t cGramaMid = C_GRAMA_VIVA;
  uint16_t cGramaTopo = C_GRAMA_LUZ;
  if (climaAtual == 2) {
    cGramaSombra = blendFast565(0x1CE8, C_MAR_PROFUNDO, 107);
    cGramaMid = blendFast565(C_GRAMA_VIVA, C_MAR_PROFUNDO, 87);
    cGramaTopo = blendFast565(C_GRAMA_LUZ, C_AGUA_RASA, 64);
  } else if (climaAtual == 3) {
    cGramaMid = blendFast565(C_GRAMA_VIVA, C_CHUVA_CEU1, 46);
  }
  uint16_t cAreiaMel = blendFast565(C_AREIA, C_AREIA_SOMBRA, 107);
  uint16_t cOndaRasa = blendFast565(cMarBot, C_AGUA_RASA, 166);
  uint16_t cOndaClara = blendFast565(cMarBot, C_ESPUMA, (climaAtual == 2) ? 115 : 184);
  uint16_t cEspuma = (climaAtual == 2) ? blendFast565(C_ESPUMA, C_AGUA_RASA, 97) : C_ESPUMA;

  // Passe 1: faixas principais da praia, grama e avenida com drawFastVLine (1 chamada por camada, zero trig)
  for (int sx = 0; sx < 240; sx++) {
    int cDrop = curvaIlhaY(sx);
    int yPraia = 144 + cDrop;
    int yGrama = 160 + cDrop;
    int yRuaTop = 175 + cDrop;
    int yRuaBot = 205 + cDrop;

    gfx->drawFastVLine(sx, yPraia, 16, C_AREIA);
    gfx->drawFastVLine(sx, yGrama, 3, cGramaTopo);
    gfx->drawFastVLine(sx, yGrama + 3, 12, cGramaMid);
    gfx->drawFastVLine(sx, yRuaTop, 2, C_MADEIRA_LINHA);
    gfx->drawFastVLine(sx, yRuaTop + 2, 26, C_CAMINHO);
    gfx->drawFastVLine(sx, yRuaBot - 2, 2, C_MADEIRA_LINHA);
    if (yRuaBot < 240) {
      int hTopo = min(2, 240 - yRuaBot);
      gfx->drawFastVLine(sx, yRuaBot, hTopo, cGramaTopo);
      int yBotMid = yRuaBot + 2;
      if (yBotMid < 240) {
        gfx->drawFastVLine(sx, yBotMid, 240 - yBotMid, cGramaMid);
      }
    }
  }

  // Passe 2 (passo de 4px = 60 iterações, zero sin/cos): ondas, espuma, manchas e micro-florzinhas
  int phOnda1 = (int)(tempoAnim * 19.3f);
  int phOnda2 = (int)(tempoAnim * 24.4f);
  int phEspuma = (int)(tempoAnim * 26.5f);
  int phBrilhoOnda = (int)(tempoAnim * 22.9f);
  int phFlor1 = (int)(tempoAnim * 18.3f);
  int phFlor2 = (int)(tempoAnim * 20.4f);
  int camParallax1 = (camPx * 35) / 100;
  int camParallax2 = (camPx * 70) / 100;

  for (int sx = 0; sx < 240; sx += 4) {
    int cDrop = curvaIlhaY(sx);
    int yPraia = 144 + cDrop;
    int yGrama = 160 + cDrop;
    int yRuaTop = 175 + cDrop;
    int yRuaBot = 205 + cDrop;
    int wx = sx + camPx;

    int sOnda1 = (int)sinLut32[((sx + camParallax1) / 3 + phOnda1) & 31];
    if (sOnda1 > 32) {
      gfx->drawFastHLine(sx, 118 + ((sOnda1 * 3) >> 7), 3, cOndaClara);
    }

    int sOnda2 = (int)sinLut32[((sx + camParallax2) / 2 + phOnda2) & 31];
    int yOnda2 = yPraia - 6 + ((sOnda2 * 2) >> 7);
    int hOnda = max(2, yPraia - yOnda2);
    for (int dx = 0; dx < 4; dx++) {
      gfx->drawFastVLine(sx + dx, yOnda2, hOnda, cOndaRasa);
    }

    int sEsp = (int)sinLut32[(wx / 2 + phEspuma) & 31];
    int yEspuma = yPraia - 2 + ((sEsp * 2) >> 7);
    gfx->drawFastHLine(sx, yEspuma, 4, cEspuma);
    gfx->drawFastHLine(sx, yEspuma + 1, 4, cEspuma);
    if (sinLut32[(wx + phBrilhoOnda) & 31] > 90) {
      gfx->drawPixel(sx + 1, yEspuma + 2, cOndaClara);
    }

    int patchSum = (int)sinLut32[(wx / 2) & 31] + (int)sinLut32[(wx + 8) & 31];
    if (patchSum > 80) {
      int pyA = yPraia + 5 + (abs(wx) & 3);
      gfx->drawFastHLine(sx, pyA, 3, cAreiaMel);
      gfx->drawFastHLine(sx, pyA + 1, 3, cAreiaMel);
    } else if ((wx & 8) == 0) {
      gfx->drawPixel(sx + 1, yPraia + 6 + ((sx >> 2) % 6), C_AREIA_SOMBRA);
    }

    int block3 = (wx / 6) % 3;
    if (block3 == 0) {
      int ty = yGrama + 6 + (abs(wx) % 5);
      gfx->drawFastHLine(sx, ty, 3, cGramaSombra);
      gfx->drawFastHLine(sx, ty + 1, 3, cGramaSombra);
    } else if (((wx / 6) % 5) == 2) {
      int ty = yGrama + 4 + (abs(wx) & 3);
      gfx->drawFastHLine(sx, ty, 3, cGramaTopo);
    }
    if ((abs(wx) % 24) == 4) {
      gfx->drawPixel(sx, yGrama + 7, cGramaTopo);
      gfx->drawPixel(sx + 1, yGrama + 6, cGramaTopo);
      gfx->drawPixel(sx + 1, yGrama + 8, cGramaSombra);
    }
    if ((abs(wx) % 36) == 12) {
      int bal = (sinLut32[(wx / 2 + phFlor1) & 31] > 26) ? 1 : 0;
      uint16_t cFlor = ((abs(wx) / 36) % 3 == 0) ? C_ESPUMA : (((abs(wx) / 36) % 3 == 1) ? C_ROSA_CHQ : C_AMARELO_LUZ);
      gfx->drawPixel(sx, yGrama + 10, cGramaSombra);
      gfx->drawPixel(sx + bal, yGrama + 9, cFlor);
    }

    if ((abs(wx) % 20) == 8) {
      gfx->drawFastHLine(sx, yRuaTop + 3, 2, C_AREIA_SOMBRA);
      gfx->drawPixel(sx, yRuaBot - 4, C_CREME);
    }
    if ((abs(wx) % 28) == 16) {
      gfx->drawPixel(sx, yRuaTop + 12, C_AREIA_SOMBRA);
      gfx->drawPixel(sx + 1, yRuaTop + 12, C_UI_DESTAQUE);
    }

    if (yRuaBot + 16 < 238) {
      if (((wx / 8) % 3) == 1) {
        int ty = yRuaBot + 6 + (abs(wx) & 7);
        gfx->drawFastHLine(sx, ty, 2, cGramaSombra);
        gfx->drawFastHLine(sx, ty + 1, 2, cGramaSombra);
      }
      if ((abs(wx) % 24) == 8) {
        gfx->drawPixel(sx, yRuaBot + 12, cGramaTopo);
        gfx->drawPixel(sx + 1, yRuaBot + 13, cGramaSombra);
      }
      if ((abs(wx) % 32) == 20) {
        int bal = (sinLut32[(wx / 2 + phFlor2) & 31] > 14) ? 1 : 0;
        uint16_t cFlor = ((abs(wx) / 32) % 2 == 0) ? C_ROSA_CHQ : C_AMARELO_LUZ;
        gfx->drawPixel(sx, yRuaBot + 15, cGramaSombra);
        gfx->drawPixel(sx + bal, yRuaBot + 14, cFlor);
        gfx->drawPixel(sx + bal + 1, yRuaBot + 14, C_ESPUMA);
      }
    }
  }

  // Conchinhas azul/brancas e estrelinhas-do-mar fixas na areia da praia
  static const int16_t conchaWX[5] = {88, 212, 348, 495, 642};
  for (int i = 0; i < 5; i++) {
    int sx = (int)conchaWX[i] - camPx;
    if (sx >= 2 && sx < 236) {
      int sy = 150 + curvaIlhaY(sx) + (i % 2) * 3;
      if (i == 1 || i == 3) {
        uint16_t cEst = (i == 1) ? C_ROSA_CHQ : C_LARANJA_TELHA;
        gfx->drawPixel(sx, sy, C_AMARELO_LUZ);
        gfx->drawPixel(sx - 1, sy, cEst); gfx->drawPixel(sx + 1, sy, cEst);
        gfx->drawPixel(sx, sy - 1, cEst); gfx->drawPixel(sx - 1, sy + 1, cEst);
        gfx->drawPixel(sx + 1, sy + 1, cEst);
      } else {
        gfx->drawPixel(sx, sy, C_ESPUMA);
        gfx->drawPixel(sx - 1, sy + 1, C_AGUA_RASA);
        gfx->drawPixel(sx, sy + 1, C_ESPUMA);
        gfx->drawPixel(sx + 1, sy + 1, C_AGUA_RASA);
      }
    }
  }

  // 4. Árvores decorativas entre as construções (Frustum Culling rigoroso)
  const int arvX[6] = {50, 180, 320, 460, 600, 730};
  for (int i = 0; i < 6; i++) {
    int sx = arvX[i] - camPx;
    if (sx > -40 && sx < 280) {
      desenharArvoreIlha25D(sx, 174 + curvaIlhaY(constrain(sx, 0, 239)));
    }
  }

  // 5. As 5 construções em 3D lado a lado ao longo da avenida (Frustum Culling rigoroso)
  for (int i = 0; i < 5; i++) {
    int sx = locaisIlhaX[i] - camPx;
    if (sx > -75 && sx < 315) {
      int sy = 176 + curvaIlhaY(constrain(sx, 0, 239));
      desenharPredio3DIlha(i, sx, sy);
    }
  }

  // 6. Conchinha perolada + Visitante NPC (com Frustum Culling) + Pet do Jogador
  if (conchaAtiva) {
    int csx = (int)round(conchaX - cameraX);
    if (csx > -20 && csx < 260) {
      desenharConchaIlha(csx, 192 + curvaIlhaY(constrain(csx, 0, 239)));
    }
  }
  if (animConchaTimer > 0.0f) {
    desenharExplosaoConcha(camPx);
  }

  int npcSX = (int)round(npcX - cameraX);
  int npcGroundY = 190 + curvaIlhaY(constrain(npcSX, 0, 239));
  if (npcAtivo && npcSX > -45 && npcSX < 285) {
    bool npcAndandoAgora = (animNpcTimer <= 0.0f && fabs(petIlhaX - npcX) > 42.0f);
    int sEsp = especiePet, sEst = estagio, sRota = rotaAdulto;
    int sChap = lookEquipado[0], sRoupa = lookEquipado[1], sPose = dancaPose;
    float sPoseT = dancaPoseTimer, sEsc = petEscalaExtra, sParado = tempoParadoPet;
    bool sSuj = sujeiraAtiva, sCar = pedindoCarinho;

    especiePet = npcEspecie;
    estagio = 2;
    rotaAdulto = 0;
    lookEquipado[0] = npcChapeu;
    lookEquipado[1] = npcRoupa;
    dancaPose = (animNpcTimer > 0.0f) ? 3 : 0;
    dancaPoseTimer = (animNpcTimer > 0.0f) ? fabs(sin(tempoAnim * 7.5f + 0.8f)) * 0.42f : 0.0f;
    petEscalaExtra = 1.0f;
    sujeiraAtiva = false;
    pedindoCarinho = false;
    tempoParadoPet = 0.0f;

    desenharPet25D(npcSX, npcGroundY, 0.88f, npcYaw, tempoAnim * (npcAndandoAgora ? 10.0f : 3.8f), npcAndandoAgora, piscando, false, false, C_AREIA_SOMBRA);

    especiePet = sEsp; estagio = sEst; rotaAdulto = sRota;
    lookEquipado[0] = sChap; lookEquipado[1] = sRoupa;
    dancaPose = sPose; dancaPoseTimer = sPoseT; petEscalaExtra = sEsc; tempoParadoPet = sParado;
    sujeiraAtiva = sSuj; pedindoCarinho = sCar;
  }

  int petSX = (int)round(petIlhaX - cameraX);
  int petGroundY = 190 + curvaIlhaY(constrain(petSX, 0, 239));
  float escIlha = (estagio == 0) ? 0.72f : 0.88f;
  if (animNpcTimer > 0.0f) {
    int sPose = dancaPose; float sPoseT = dancaPoseTimer;
    dancaPose = 3;
    dancaPoseTimer = fabs(sin(tempoAnim * 7.5f)) * 0.42f;
    desenharPet25D(petSX, petGroundY, escIlha, petYaw, animBounce, false, piscando, false, false, C_AREIA_SOMBRA);
    dancaPose = sPose; dancaPoseTimer = sPoseT;
  } else {
    desenharPet25D(petSX, petGroundY, escIlha, petYaw, animBounce, petCaminhandoIlha, piscando, false, false, C_AREIA_SOMBRA);
  }

  // Balões de ícones durante conversa com NPC + caixinha de presente
  if (animNpcTimer > 0.0f) {
    int faseIcon = ((int)((1.8f - animNpcTimer) * 3.0f)) % 3;
    int petTopY = petGroundY - (estagio == 0 ? 34 : 42);
    int npcTopY = npcGroundY - 42;
    desenharBalaoIconeNpc(petSX, petTopY - 12, faseIcon);
    if (npcSX > -30 && npcSX < 270) {
      desenharBalaoIconeNpc(npcSX, npcTopY - 12, (faseIcon + 2) % 3);
    }
    if (animNpcTimer <= 0.9f && npcPresenteEntregueAnim) {
      float gp = (0.9f - animNpcTimer) / 0.9f;
      desenharPresenteNpcSubindo(petSX, petTopY - 16 - (int)round(gp * 18.0f));
    }
    ultimoBalaoId = -1;
  } else {
    // 7. Balão curto "! ENTRAR", "! OI" ou "! PEGAR"
    int alvoIlha = obterAlvoInteracaoIlha();
    int petTopY = petGroundY - (estagio == 0 ? 34 : 42);
    if (alvoIlha == 11) {
      desenharBalaoMola(petSX, petTopY, 21, "! PEGAR");
    } else if (alvoIlha == 10) {
      desenharBalaoMola(petSX, petTopY, 20, "! OI");
    } else if (alvoIlha >= 0) {
      localMapa = alvoIlha;
      const char *baloesIlha[5] = {
        "! ENTRAR CASA",
        "! ENTRAR BOUTIQUE",
        "! ENTRAR MOVEIS",
        "! ENTRAR RESTAURANTE",
        "! ENTRAR ARCADE"
      };
      desenharBalaoMola(petSX, petTopY, 10 + alvoIlha, baloesIlha[alvoIlha]);
    } else {
      ultimoBalaoId = -1;
    }
  }

  // 7b. Vaga-lumes amarelos contínuos à noite
  if (climaAtual == 2) {
    int phFgX = (int)(tempoAnim * 10.2f);
    int phFgY = (int)(tempoAnim * 13.2f);
    int phFgP = (int)(tempoAnim * 26.5f);
    uint16_t cAuraOn = blendFast565(cGramaMid, C_AMARELO_LUZ, 140);
    uint16_t cAuraOff = blendFast565(cGramaMid, C_AMARELO_LUZ, 64);
    for (int f = 0; f < 3; f++) {
      int fx = 42 + f * 76 + (((int)sinLut32[(phFgX + f * 12) & 31] * 18) >> 7);
      int fy = 186 + (f % 2) * 26 + (((int)sinLut32[(phFgY + f * 9 + 8) & 31] * 10) >> 7);
      if (fx >= 6 && fx < 234 && fy >= 158 && fy < 232) {
        bool pulso = (sinLut32[(phFgP + f * 8) & 31] > -26);
        uint16_t cAura = pulso ? cAuraOn : cAuraOff;
        gfx->drawPixel(fx - 1, fy, cAura);
        gfx->drawPixel(fx + 1, fy, cAura);
        gfx->drawPixel(fx, fy - 1, cAura);
        gfx->drawPixel(fx, fy + 1, cAura);
        gfx->drawPixel(fx, fy, pulso ? C_ESPUMA : C_AMARELO_LUZ);
      }
    }
  }

  // 7c. Chuva contínua com cache de cor + blendFast565 (sem float!)
  if (climaAtual == 3) {
    uint16_t cSplash = blendFast565(cGramaMid, C_ESPUMA, 140);
    for (int i = 0; i < 16; i++) {
      int gx = (int)round(gotaX[i]);
      int gy = (int)round(gotaY[i]);
      if (gy < 36) continue;
      uint16_t corRef = (gy < 150) ? cacheCeuMarIlha[gy] : cGramaMid;
      uint16_t corG = blendFast565(corRef, C_ESPUMA, (i % 2 == 0) ? 166 : 115);
      for (int s = 0; s < 5; s++) {
        int pxG = gx - (s / 2);
        int pyG = gy + s;
        if (pxG >= 0 && pxG < 240 && pyG >= 38 && pyG < 236) {
          gfx->drawPixel(pxG, pyG, corG);
        }
      }
      if (gy > 218 && gx >= 4 && gx < 236) {
        gfx->drawPixel(gx - 2, gy + 4, cSplash);
        gfx->drawPixel(gx + 1, gy + 4, cSplash);
      }
    }
  }

  // 8. Cabeçalho compacto seguro para tela redonda
  gfx->fillRect(0, 0, 240, 34, C_UI_FUNDO);
  gfx->fillRect(0, 0, 240, 10, C_UI_DESTAQUE);
  gfx->fillRect(0, 34, 240, 2, C_UI_BORDA);
  gfx->fillRect(0, 36, 240, 2, C_OUTLINE_ROSA);
  gfx->fillRoundRect(66, 16, 62, 15, 5, C_OUTLINE_ROSA);
  gfx->fillRoundRect(67, 17, 60, 13, 4, C_CREME);
  gfx->setTextColor(C_OUTLINE_ROSA);
  gfx->setTextSize(1);
  gfx->setCursor(70, 20);
  gfx->print("MINI ILHA");
  desenharSaldoMoedas(132, 16);

  desenharMolduraCircular();
}


void iniciarTransicao(TipoTransicao tipo, Cena cenaAlvo, int lojaAlvo) {
  if (transicaoAtiva) return;
  transicaoAtiva = true;
  transicaoFrame = 0;
  transicaoTipo = tipo;
  transicaoCenaAlvo = cenaAlvo;
  transicaoLojaAlvo = lojaAlvo;
}


void desenharTransicao(int frame) {
  float t = (frame <= 6) ? ((6.0f - frame) / 6.0f) : ((frame - 6.0f) / 6.0f);
  if (t < 0.0f) t = 0.0f;
  if (t > 1.0f) t = 1.0f;
  int r = (int)(130.0f * t);

  // Cortina rosa choque fechando/abrindo em círculo + anel amarelo brilhante
  for (int y = 0; y < 240; y++) {
    int dy = y - 120;
    if (abs(dy) >= r) {
      gfx->fillRect(0, y, 240, 1, C_ROSA_CHQ);
    } else {
      int hw = (int)sqrt((float)(r * r - dy * dy));
      int xL = 120 - hw;
      int xR = 120 + hw;
      if (xL > 0) gfx->fillRect(0, y, xL, 1, C_ROSA_CHQ);
      if (xR < 240) gfx->fillRect(xR, y, 240 - xR, 1, C_ROSA_CHQ);
    }
  }

  // Borda estrelada em amarelo brilhante e pontas giratórias
  if (r > 0) {
    for (int k = 0; k <= 5; k++) {
      gfx->drawCircle(120, 120, r + k, C_AMARELO_LUZ);
    }
    gfx->drawCircle(120, 120, r, C_OUTLINE_ROSA);
    gfx->drawCircle(120, 120, r + 6, C_OUTLINE_ROSA);
  }

  float rot = frame * 0.35f;
  int pontas = 8;
  for (int i = 0; i < pontas; i++) {
    float ang = rot + (i * 6.28318f / pontas);
    int rBase = r + 6;
    int rTip = max(0, r - 16);
    float angL = ang - 0.24f;
    float angR = ang + 0.24f;
    int x1 = 120 + (int)(cos(angL) * rBase);
    int y1 = 120 + (int)(sin(angL) * rBase);
    int x2 = 120 + (int)(cos(angR) * rBase);
    int y2 = 120 + (int)(sin(angR) * rBase);
    int xt = 120 + (int)(cos(ang) * rTip);
    int yt = 120 + (int)(sin(ang) * rTip);
    gfx->fillTriangle(x1, y1, x2, y2, xt, yt, C_ROSA_CHQ);
    gfx->drawLine(x1, y1, xt, yt, C_AMARELO_LUZ);
    gfx->drawLine(x2, y2, xt, yt, C_AMARELO_LUZ);
  }

  // Brilhos pixelados com drawPixel na cortina
  for (int i = 0; i < 16; i++) {
    float ang = i * 0.3927f + frame * 0.22f;
    int dist = max(r + 18, 28 + (i % 3) * 28);
    if (dist < 114) {
      int sx = 120 + (int)(cos(ang) * dist);
      int sy = 120 + (int)(sin(ang) * dist);
      uint16_t corSp = (i % 2 == 0) ? C_AMARELO_LUZ : C_ESPUMA;
      gfx->drawPixel(sx, sy, corSp);
      gfx->drawPixel(sx + 1, sy, corSp);
      gfx->drawPixel(sx, sy + 1, corSp);
    }
  }

  if (frame == 6) {
    desenharSprite8x8(icone_estrela, 108, 108, 3);
  }

  desenharMolduraCircular();
}


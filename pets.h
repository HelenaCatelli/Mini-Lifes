#pragma once

// Micro emblema temático compartilhado (0=nenhum, 1=laço, 2=estrela, 3=coração, 4=flor, 5=orelha, 6=morango)
void desenharDetalheEmblema(int cx, int cy, uint8_t detalhe, uint16_t corBase, uint16_t corSec, uint16_t corOut) {
  (void)corBase;
  if (detalhe == DET_NENHUM || detalhe == DET_CORACAO) return;
  if (detalhe == DET_LACO) {
    gfx->fillCircle(cx - 2, cy, 2, corOut);
    gfx->fillCircle(cx + 2, cy, 2, corOut);
    gfx->fillCircle(cx - 2, cy, 1, corSec);
    gfx->fillCircle(cx + 2, cy, 1, corSec);
    gfx->drawPixel(cx, cy, C_ESPUMA);
  } else if (detalhe == DET_ESTRELA) {
    gfx->drawFastHLine(cx - 3, cy, 7, corOut);
    gfx->drawFastVLine(cx, cy - 3, 7, corOut);
    gfx->fillRect(cx - 1, cy - 1, 3, 3, corSec);
    gfx->drawFastHLine(cx - 2, cy, 5, corSec);
    gfx->drawFastVLine(cx, cy - 2, 5, corSec);
    gfx->drawPixel(cx, cy, C_ESPUMA);
  } else if (detalhe == DET_CORACAO) {
    gfx->drawPixel(cx - 1, cy - 2, corOut);
    gfx->drawPixel(cx + 1, cy - 2, corOut);
    gfx->drawFastHLine(cx - 2, cy - 1, 5, corOut);
    gfx->drawFastHLine(cx - 2, cy, 5, corSec);
    gfx->drawPixel(cx - 1, cy - 1, corSec);
    gfx->drawPixel(cx + 1, cy - 1, corSec);
    gfx->drawFastHLine(cx - 1, cy + 1, 3, corSec);
    gfx->drawPixel(cx, cy + 2, corOut);
    gfx->drawPixel(cx - 1, cy - 1, C_ESPUMA);
  } else if (detalhe == DET_FLOR) {
    gfx->fillCircle(cx - 2, cy, 1, corOut);
    gfx->fillCircle(cx + 2, cy, 1, corOut);
    gfx->fillCircle(cx, cy - 2, 1, corOut);
    gfx->fillCircle(cx, cy + 2, 1, corOut);
    gfx->drawPixel(cx - 2, cy, C_ESPUMA);
    gfx->drawPixel(cx + 2, cy, C_ESPUMA);
    gfx->drawPixel(cx, cy - 2, C_ESPUMA);
    gfx->drawPixel(cx, cy + 2, C_ESPUMA);
    gfx->fillRect(cx - 1, cy - 1, 3, 3, corSec);
    gfx->drawPixel(cx, cy, C_AMARELO_LUZ);
  } else if (detalhe == DET_ORELHA) {
    gfx->fillTriangle(cx - 4, cy + 1, cx - 2, cy - 3, cx - 1, cy + 1, corOut);
    gfx->fillTriangle(cx + 4, cy + 1, cx + 2, cy - 3, cx + 1, cy + 1, corOut);
    gfx->drawPixel(cx - 2, cy - 1, corSec);
    gfx->drawPixel(cx + 2, cy - 1, corSec);
    gfx->drawPixel(cx, cy + 1, C_ROSA_CHQ);
  } else if (detalhe == DET_MORANGO) {
    gfx->fillCircle(cx, cy, 3, 0x81E3);
    gfx->fillCircle(cx, cy, 2, C_VERMELHO_TEL);
    gfx->drawFastHLine(cx - 1, cy - 3, 3, 0x2C4A);
    gfx->drawPixel(cx, cy - 2, C_GRAMA_LUZ);
    gfx->drawPixel(cx - 1, cy, C_AMARELO_LUZ);
    gfx->drawPixel(cx + 1, cy + 1, C_AMARELO_LUZ);
  }
}

void desenharChapeuParam(int cx, int cy, float s, const ItemCatalogo &it) {
  if (it.itemId == 0) return;
  uint16_t cBase = it.corBase;
  uint16_t cSec  = it.corSec;
  uint16_t cOut  = it.corContorno;
  uint16_t cLuz  = blendFast565(cBase, C_ESPUMA, 110);
  uint16_t cSomb = blendFast565(cBase, cOut, 95);

  if (it.silhueta == SIL_0) {
    // 0: Laço Grande (duas alças cheinhas + pontinhas + nó central + brilho)
    int tx1 = max(1, (int)round(1.0f * s));
    int tx2 = max(4, (int)round(5.2f * s));
    int tx3 = max(2, (int)round(1.8f * s));
    int ty1 = max(1, (int)round(1.0f * s));
    int ty2 = max(4, (int)round(5.6f * s));
    gfx->fillTriangle(cx - tx1, cy + ty1, cx - tx2, cy + ty2, cx - tx3, cy + ty2, cOut);
    gfx->fillTriangle(cx + tx1, cy + ty1, cx + tx2, cy + ty2, cx + tx3, cy + ty2, cOut);
    gfx->fillTriangle(cx - tx1, cy + ty1 + 1, cx - tx2 + 1, cy + ty2 - 1, cx - tx3, cy + ty2 - 1, cSomb);
    gfx->fillTriangle(cx + tx1, cy + ty1 + 1, cx + tx2 - 1, cy + ty2 - 1, cx + tx3, cy + ty2 - 1, cSomb);

    int lobX = max(4, (int)round(4.6f * s));
    int lobR = max(3, (int)round(3.8f * s));
    gfx->fillCircle(cx - lobX, cy, lobR + 1, cOut);
    gfx->fillCircle(cx + lobX, cy, lobR + 1, cOut);
    gfx->fillCircle(cx - lobX, cy, max(2, lobR - 1), cBase);
    gfx->fillCircle(cx + lobX, cy, max(2, lobR - 1), cBase);
    int hiR = max(1, lobR / 2);
    gfx->fillCircle(cx - lobX + max(1, (int)round(0.8f * s)), cy - max(1, (int)round(0.7f * s)), hiR, cLuz);
    gfx->fillCircle(cx + lobX - max(1, (int)round(0.8f * s)), cy - max(1, (int)round(0.7f * s)), hiR, cLuz);
    gfx->drawFastHLine(cx - lobX + 1, cy + 1, max(2, lobR / 2), cOut);
    gfx->drawFastHLine(cx + lobX - max(2, lobR / 2), cy + 1, max(2, lobR / 2), cOut);
    gfx->drawPixel(cx - lobX - max(1, lobR / 3), cy - max(1, lobR / 2), C_ESPUMA);
    gfx->drawPixel(cx + lobX - max(1, lobR / 3), cy - max(1, lobR / 2), C_ESPUMA);

    int knotR = max(2, (int)round(2.4f * s));
    gfx->fillCircle(cx, cy, knotR + 1, cOut);
    gfx->fillCircle(cx, cy, knotR, cSec);
    gfx->drawPixel(cx - 1, cy - 1, C_ESPUMA);
  } else if (it.silhueta == SIL_1) {
    // 1: Coroa Princesa c/ Gema e 3 pontas bem marcadas
    int hw = max(6, (int)round(7.6f * s));
    int bh = max(4, (int)round(4.8f * s));
    int pSideY = max(7, (int)round(9.4f * s));
    int pMidY = max(9, (int)round(11.4f * s));
    int pSideX = max(4, (int)round(5.4f * s));

    gfx->fillRoundRect(cx - hw - 1, cy - (int)round(1.5f * s), (hw + 1) * 2, bh + 2, max(2, (int)round(1.6f * s)), cOut);
    gfx->fillTriangle(cx - hw, cy, cx - pSideX, cy - pSideY, cx - max(1, (int)round(1.8f * s)), cy, cOut);
    gfx->fillTriangle(cx - max(3, (int)round(3.2f * s)), cy, cx, cy - pMidY, cx + max(3, (int)round(3.2f * s)), cy, cOut);
    gfx->fillTriangle(cx + max(1, (int)round(1.8f * s)), cy, cx + pSideX, cy - pSideY, cx + hw, cy, cOut);

    gfx->fillRoundRect(cx - hw + 1, cy - (int)round(0.8f * s), (hw - 1) * 2, bh, max(1, (int)s), cBase);
    gfx->drawFastHLine(cx - hw + 2, cy - (int)round(0.8f * s) + 1, (hw - 2) * 2, cLuz);
    gfx->fillTriangle(cx - hw + 2, cy, cx - pSideX, cy - pSideY + 2, cx - max(2, (int)round(2.4f * s)), cy, cLuz);
    gfx->fillTriangle(cx - max(2, (int)round(2.4f * s)), cy, cx, cy - pMidY + 2, cx + max(2, (int)round(2.4f * s)), cy, cLuz);
    gfx->fillTriangle(cx + max(2, (int)round(2.4f * s)), cy, cx + pSideX, cy - pSideY + 2, cx + hw - 2, cy, cLuz);

    int pearlR = max(1, (int)round(1.4f * s));
    gfx->fillCircle(cx - pSideX, cy - pSideY, pearlR + 1, cOut);
    gfx->fillCircle(cx, cy - pMidY, pearlR + 1, cOut);
    gfx->fillCircle(cx + pSideX, cy - pSideY, pearlR + 1, cOut);
    gfx->fillCircle(cx - pSideX, cy - pSideY, pearlR, C_CREME);
    gfx->fillCircle(cx, cy - pMidY, pearlR, C_CREME);
    gfx->fillCircle(cx + pSideX, cy - pSideY, pearlR, C_CREME);
    gfx->drawPixel(cx, cy - pMidY - 1, C_ESPUMA);

    int gemR = max(1, (int)round(1.7f * s));
    int gemY = cy + max(1, (int)round(1.2f * s));
    gfx->fillCircle(cx, gemY, gemR + 1, cOut);
    gfx->fillCircle(cx, gemY, gemR, cSec);
    gfx->drawPixel(cx - 1, gemY - 1, C_ESPUMA);
    if (s >= 1.4f) {
      gfx->fillCircle(cx - hw / 2, gemY, max(1, gemR - 1), cSomb);
      gfx->drawPixel(cx - hw / 2, gemY, C_ESPUMA);
      gfx->fillCircle(cx + hw / 2, gemY, max(1, gemR - 1), cSomb);
      gfx->drawPixel(cx + hw / 2, gemY, C_ESPUMA);
    }
  } else if (it.silhueta == SIL_2) {
    // 2: Boina Francesa c/ Pompom no topo e caimento lateral charmoso
    int rxB = max(6, (int)round(8.8f * s));
    int ryB = max(4, (int)round(4.8f * s));
    int bx = cx - max(1, (int)round(1.5f * s));
    int by = cy - max(2, (int)round(2.6f * s));

    // Pompom / cabinho no topo
    int pomR = max(2, (int)round(2.0f * s));
    gfx->fillRect(bx, by - ryB - pomR, max(2, (int)round(1.5f * s)), pomR + 1, cOut);
    gfx->fillCircle(bx, by - ryB - pomR, pomR + 1, cOut);
    gfx->fillCircle(bx, by - ryB - pomR, pomR, cSec);
    gfx->drawPixel(bx - 1, by - ryB - pomR - 1, C_ESPUMA);

    // Copa caída
    gfx->fillEllipse(bx, by, rxB + 1, ryB + 1, cOut);
    gfx->fillEllipse(bx, by, rxB, ryB, cSomb);
    gfx->fillEllipse(bx - 1, by - 1, max(4, rxB - 1), max(2, ryB - 1), cBase);
    gfx->fillEllipse(bx - 2, by - 2, max(2, rxB / 2), max(1, ryB / 2), cLuz);
    // Faixinha ajustada na cabeça
    int bandW = max(9, (int)round(11.5f * s));
    int bandH = max(3, (int)round(2.6f * s));
    gfx->fillRoundRect(cx - bandW / 2, cy + 1, bandW, bandH + 1, 2, cOut);
    gfx->fillRect(cx - bandW / 2 + 1, cy + 2, bandW - 2, bandH - 1, cSomb);
    if (it.detalhe != DET_NENHUM) {
      desenharDetalheEmblema(cx + max(2, (int)round(3.0f * s)), by + 1, it.detalhe, cBase, cSec, cOut);
    }
  } else if (it.silhueta == SIL_3) {
    // 3: Gorro c/ Orelhinhas abraçando o topo da cabeça
    int rw = max(7, (int)round(8.2f * s));
    int rh = max(5, (int)round(6.2f * s));
    int earR = max(2, (int)round(2.8f * s));
    int earDx = max(4, (int)round(5.4f * s));
    int earY = cy - rh + max(1, (int)round(1.0f * s));

    // Duas orelhinhas no topo
    gfx->fillCircle(cx - earDx, earY, earR + 1, cOut);
    gfx->fillCircle(cx + earDx, earY, earR + 1, cOut);
    gfx->fillCircle(cx - earDx, earY, earR, cBase);
    gfx->fillCircle(cx + earDx, earY, earR, cBase);
    gfx->fillCircle(cx - earDx, earY, max(1, earR - 1), cSec);
    gfx->fillCircle(cx + earDx, earY, max(1, earR - 1), cSec);

    // Corpo arredondado do gorro + dobra canelada
    gfx->fillRoundRect(cx - rw - 1, cy - rh, (rw + 1) * 2, rh + 4, max(4, (int)round(4.0f * s)), cOut);
    gfx->fillRoundRect(cx - rw + 1, cy - rh + 2, (rw - 1) * 2, rh + 1, max(3, (int)round(3.0f * s)), cBase);
    gfx->drawFastHLine(cx - rw + 3, cy - rh + 3, max(4, (rw - 3) * 2), cLuz);
    int cuffH = max(3, (int)round(2.8f * s));
    gfx->fillRoundRect(cx - rw - 1, cy, (rw + 1) * 2, cuffH + 1, 2, cOut);
    gfx->fillRect(cx - rw + 1, cy + 1, (rw - 1) * 2, cuffH - 1, cSec);
    gfx->drawFastHLine(cx - rw + 2, cy + 1, (rw - 2) * 2, C_ESPUMA);
  } else if (it.silhueta == SIL_4) {
    // 4: Fone de Ouvido Kawaii (usado na prévia Boutique/Armário; no pet usa arco 3D)
    int rx = max(6, (int)round(7.5f * s));
    for (int a = 180; a <= 360; a += 6) {
      float rad = a * 3.14159f / 180.0f;
      int px = cx + (int)round(cos(rad) * (rx + 2 * s));
      int py = cy + (int)round(sin(rad) * (9 * s));
      gfx->fillCircle(px, py, max(2, (int)round(2.0f * s)), cOut);
    }
    for (int a = 185; a <= 355; a += 6) {
      float rad = a * 3.14159f / 180.0f;
      int px = cx + (int)round(cos(rad) * (rx + 2 * s));
      int py = cy + (int)round(sin(rad) * (9 * s));
      gfx->fillCircle(px, py, max(1, (int)round(s)), cBase);
      if (a >= 210 && a <= 265) gfx->drawPixel(px, py - max(1, (int)(s / 2)), C_ESPUMA);
    }
    int fy = cy + (int)round(3.0f * s);
    int cw = max(5, (int)round(6.0f * s));
    int ch = max(8, (int)round(10.0f * s));
    for (int side = -1; side <= 1; side += 2) {
      int ex = (side < 0) ? (cx - rx - (int)round(4 * s)) : (cx + rx - (int)round(2 * s));
      gfx->fillRoundRect(ex, fy - ch / 2, cw, ch, max(2, (int)round(2 * s)), cOut);
      gfx->fillRoundRect(ex + 1, fy - ch / 2 + 1, cw - 2, ch - 2, max(1, (int)round(s)), cSec);
      gfx->drawFastVLine(ex + 2, fy - ch / 2 + 2, max(2, ch / 3), C_ESPUMA);
      int ax = cx + side * (rx + (int)round(1 * s));
      gfx->fillCircle(ax, fy, max(1, (int)round(2 * s)), cOut);
      gfx->fillCircle(ax, fy, max(1, (int)round(s + 1)), cBase);
      gfx->drawPixel(ax - 1, fy - 1, C_ESPUMA);
    }
  } else {
    // 5: Chapéu de Morango / Flor
    int rw = max(7, (int)round(8.2f * s));
    int rh = max(5, (int)round(6.6f * s));
    if (it.detalhe == DET_MORANGO) {
      // Cúpula morango fofa + sépala verde + pontinhos
      gfx->fillEllipse(cx, cy - rh / 2 + 1, rw, rh, cOut);
      gfx->fillEllipse(cx, cy - rh / 2 + 1, rw - 2, rh - 2, cBase);
      gfx->fillEllipse(cx - 2, cy - rh / 2 - 1, max(2, rw / 2), max(1, rh / 3), cLuz);
      gfx->drawPixel(cx - 3, cy - 3, C_AMARELO_LUZ);
      gfx->drawPixel(cx + 3, cy - 2, C_AMARELO_LUZ);
      gfx->drawPixel(cx, cy - 5, C_AMARELO_LUZ);
      // Folhinhas verdes na base/topo
      gfx->fillRoundRect(cx - rw - 1, cy - 1, (rw + 1) * 2, max(3, (int)round(2.8f * s)), 2, 0x2C4A);
      gfx->fillRect(cx - rw + 1, cy, (rw - 1) * 2, max(1, (int)round(1.6f * s)), cSec);
      gfx->fillRect(cx - 1, cy - rh - 1, 3, max(2, (int)round(2.4f * s)), 0x2C4A);
    } else {
      // Chapéu Flor com aba ondulada em pétalas
      int petR = max(2, (int)round(2.6f * s));
      for (int k = -2; k <= 2; k++) {
        int px = cx + k * max(3, (int)round(3.4f * s));
        gfx->fillCircle(px, cy + 1, petR + 1, cOut);
        gfx->fillCircle(px, cy + 1, petR, cBase);
      }
      gfx->fillEllipse(cx, cy - rh / 2 + 2, rw - 1, rh - 1, cOut);
      gfx->fillEllipse(cx, cy - rh / 2 + 2, rw - 3, rh - 3, cLuz);
      gfx->fillCircle(cx, cy - 1, max(2, (int)round(2.4f * s)), cOut);
      gfx->fillCircle(cx, cy - 1, max(1, (int)round(1.8f * s)), cSec);
      gfx->drawPixel(cx, cy - 2, C_ESPUMA);
    }
  }
}

void desenharRoupaCorpoParam(int cx, int bodyCy, int rx, int ry, float effScale, float yaw, int especiePet, const ItemCatalogo &it, bool camadaTraseira) {
  if (it.itemId == 0) return;
  uint16_t cBase = it.corBase;
  uint16_t cSec  = it.corSec;
  uint16_t cOut  = it.corContorno;
  uint16_t cLuz  = blendFast565(cBase, C_ESPUMA, 100);
  uint16_t cSomb = blendFast565(cBase, cOut, 95);

  if (camadaTraseira) {
    if (it.silhueta == SIL_4) {
      int capeShift = (int)round(-yaw * 10.0f * effScale);
      int capeTopY = bodyCy + (int)(0.10f * ry);
      int capeBotY = bodyCy + ry - 2;
      int capeW = (int)(rx * 1.12f);
      gfx->fillTriangle(cx - capeW / 2, capeTopY, cx + capeW / 2, capeTopY, cx + capeShift - capeW, capeBotY, cOut);
      gfx->fillTriangle(cx + capeW / 2, capeTopY, cx + capeShift - capeW, capeBotY, cx + capeShift + capeW, capeBotY, cOut);
      gfx->fillTriangle(cx - capeW / 2 + 2, capeTopY + 1, cx + capeW / 2 - 2, capeTopY + 1, cx + capeShift - capeW + 3, capeBotY - 2, cBase);
      gfx->fillTriangle(cx + capeW / 2 - 2, capeTopY + 1, cx + capeShift - capeW + 3, capeBotY - 2, cx + capeShift + capeW - 3, capeBotY - 2, cBase);
      gfx->drawPixel(cx + capeShift - capeW + 6, capeBotY - 4, cSec);
      gfx->drawPixel(cx + capeShift + capeW - 6, capeBotY - 4, C_ESPUMA);
    }
    return;
  }

  int frontShift = (int)round(yaw * (rx * 0.35f));
  float faceScaleX = max(0.35f, (float)cos(yaw * 1.10f));
  float torsoWMod = (especiePet == 0) ? 0.94f : ((especiePet == 3) ? 0.93f : 0.96f);
  float neckWMod  = (especiePet == 0) ? 0.84f : ((especiePet == 4) ? 0.96f : 0.92f);

  if (it.silhueta == SIL_0) {
    // 0: Cachecol Fofo enroladinho com listras, nó e ponta franjada
    int scY = bodyCy + (int)round(0.18f * ry);
    int scW = max(15, (int)round(rx * 1.54f * neckWMod));
    int scH = max(6, (int)round(6.6f * effScale));
    int stripeW = max(2, (int)round(2.0f * effScale));
    int tailW = max(5, (int)round(5.6f * effScale));
    gfx->fillRoundRect(cx - scW / 2, scY, scW, scH, 3, cOut);
    gfx->fillRoundRect(cx - scW / 2 + 1, scY + 1, scW - 2, scH - 2, 2, cBase);
    gfx->drawFastHLine(cx - scW / 2 + 2, scY + 1, scW - 4, cLuz);
    gfx->fillRect(cx + frontShift - max(3, (int)round(4.5f * effScale)), scY + 1, stripeW, scH - 2, cSec);
    gfx->fillRect(cx + frontShift + max(2, (int)round(3.5f * effScale)), scY + 1, stripeW, scH - 2, cSec);

    int tailX = constrain(cx + frontShift + (int)round(4.2f * effScale * faceScaleX) - (int)round(yaw * 2.5f), cx - scW / 2 + 2, cx + scW / 2 - tailW - 1);
    int tailH = max(7, (int)round(8.8f * effScale));
    gfx->fillRoundRect(tailX, scY + scH - 2, tailW, tailH, 2, cOut);
    gfx->fillRect(tailX + 1, scY + scH - 1, tailW - 2, tailH - 2, cBase);
    gfx->fillRect(tailX + 1, scY + scH + tailH / 3, tailW - 2, 2, cSec);
    gfx->drawFastHLine(tailX + 1, scY + scH + tailH / 3, tailW - 2, cOut);
    gfx->fillCircle(tailX + tailW / 2, scY + scH / 2 + 1, max(2, (int)round(2.2f * effScale)), cOut);
    gfx->fillCircle(tailX + tailW / 2, scY + scH / 2 + 1, max(1, (int)round(1.5f * effScale)), cLuz);
    if (it.detalhe != DET_NENHUM) {
      desenharDetalheEmblema(cx + frontShift, scY + scH / 2, it.detalhe, cBase, cSec, cOut);
    }
  } else if (it.silhueta == SIL_1) {
    // 1: Jardineira c/ Alças, rendinha, 2 botões e emblema central
    int syTop = bodyCy + (int)round(0.24f * ry);
    int syBot = bodyCy + (int)round(((especiePet == 4) ? 0.72f : 0.76f) * ry);
    int strapSep = max(3, (int)round(((especiePet == 0) ? 5.8f : 6.8f) * effScale * faceScaleX));
    int beltW = max(14, (int)round(rx * 1.62f * torsoWMod));
    int strapW = max(3, (int)round(2.8f * effScale));
    int strapH = max(6, (int)round(6.5f * effScale));
    gfx->fillRoundRect(cx + frontShift - strapSep - 1, syTop, strapW, strapH, 1, cOut);
    gfx->fillRoundRect(cx + frontShift + strapSep - 1, syTop, strapW, strapH, 1, cOut);
    gfx->fillRect(cx + frontShift - strapSep, syTop + 1, max(1, strapW - 2), strapH - 1, cBase);
    gfx->fillRect(cx + frontShift + strapSep, syTop + 1, max(1, strapW - 2), strapH - 1, cBase);
    gfx->drawPixel(cx + frontShift - strapSep, syTop + 1, cLuz);
    gfx->drawPixel(cx + frontShift + strapSep, syTop + 1, cLuz);

    int bibY = syTop + max(4, (int)round(4.5f * effScale));
    int bibH = max(7, syBot - bibY);
    gfx->fillRoundRect(cx - beltW / 2, bibY, beltW, bibH, 5, cOut);
    gfx->fillRoundRect(cx - beltW / 2 + 2, bibY + 2, beltW - 4, max(4, bibH - 4), 4, cBase);
    gfx->fillRoundRect(cx - beltW / 2 + 2, bibY + bibH - 4, beltW - 4, 2, 1, cSomb);
    for (int lx = cx - beltW / 2 + 3; lx <= cx + beltW / 2 - 4; lx += 3) {
      gfx->drawPixel(lx, bibY + 1, cOut);
      gfx->drawPixel(lx + 1, bibY + 1, C_ESPUMA);
    }
    int b1x = constrain(cx + frontShift - strapSep + strapW / 2 - 1, cx - beltW / 2 + 3, cx + beltW / 2 - 4);
    int b2x = constrain(cx + frontShift + strapSep + strapW / 2 - 1, cx - beltW / 2 + 3, cx + beltW / 2 - 4);
    gfx->fillCircle(b1x, bibY + 3, max(1, (int)round(1.3f * effScale)), cSec);
    gfx->drawPixel(b1x, bibY + 2, C_ESPUMA);
    gfx->fillCircle(b2x, bibY + 3, max(1, (int)round(1.3f * effScale)), cSec);
    gfx->drawPixel(b2x, bibY + 2, C_ESPUMA);

    desenharDetalheEmblema(cx + frontShift, bibY + bibH / 2 + 1, it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_2) {
    // 2: Vestidinho c/ Babado Rendado ondulado na barra e faixinha
    int dTop = bodyCy + (int)round(0.24f * ry);
    int dBot = bodyCy + (int)round(((especiePet == 4) ? 0.75f : 0.80f) * ry);
    int dTopW = max(12, (int)round(rx * 1.44f * neckWMod));
    int dBotW = max(16, (int)round(rx * 1.76f * torsoWMod));
    int dH = max(8, dBot - dTop);
    int midY = dTop + max(3, dH / 3);

    // Babado rendado inferior
    int scR = max(2, (int)round(2.4f * effScale));
    for (int lx = cx - dBotW / 2 + scR; lx <= cx + dBotW / 2 - scR; lx += scR * 2) {
      gfx->fillCircle(lx, dBot - 1, scR + 1, cOut);
      gfx->fillCircle(lx, dBot - 1, scR, C_ESPUMA);
    }
    // Corpo do vestido ajustado à curva da barriga
    gfx->fillTriangle(cx - dTopW / 2, dTop, cx + dTopW / 2, dTop, cx + dBotW / 2, dBot - 2, cOut);
    gfx->fillTriangle(cx - dTopW / 2, dTop, cx + dBotW / 2, dBot - 2, cx - dBotW / 2, dBot - 2, cOut);
    gfx->fillTriangle(cx - dTopW / 2 + 2, dTop + 1, cx + dTopW / 2 - 2, dTop + 1, cx + dBotW / 2 - 2, dBot - 3, cBase);
    gfx->fillTriangle(cx - dTopW / 2 + 2, dTop + 1, cx + dBotW / 2 - 2, dBot - 3, cx - dBotW / 2 + 2, dBot - 3, cBase);
    // Faixinha de cintura + detalhe no peito
    int waistW = (dTopW + dBotW) / 2 - 2;
    gfx->fillRect(cx - waistW / 2, midY, waistW, max(2, (int)round(2.2f * effScale)), cSec);
    gfx->drawFastHLine(cx - dTopW / 2 + 2, dTop + 1, dTopW - 4, cLuz);
    desenharDetalheEmblema(cx + frontShift, dTop + max(3, (int)round(3.0f * effScale)), it.detalhe, cBase, cSec, cOut);
  } else if (it.silhueta == SIL_3) {
    // 3: Suéter c/ Gola arredondada branca e Emblema central
    int swTop = bodyCy + (int)round(0.22f * ry);
    int swBot = bodyCy + (int)round(((especiePet == 4) ? 0.70f : 0.74f) * ry);
    int swW = max(14, (int)round(rx * 1.62f * torsoWMod));
    int swH = max(8, swBot - swTop);
    gfx->fillRoundRect(cx - swW / 2, swTop, swW, swH, 5, cOut);
    gfx->fillRoundRect(cx - swW / 2 + 2, swTop + 2, swW - 4, max(4, swH - 4), 4, cBase);
    // Barra canelada inferior
    gfx->fillRoundRect(cx - swW / 2 + 2, swBot - 4, swW - 4, 3, 1, cSec);
    // Golinha Peter Pan branca
    int colR = max(3, (int)round(3.0f * effScale));
    gfx->fillCircle(cx + frontShift - colR, swTop + 2, colR, cOut);
    gfx->fillCircle(cx + frontShift + colR, swTop + 2, colR, cOut);
    gfx->fillCircle(cx + frontShift - colR, swTop + 2, max(1, colR - 1), C_ESPUMA);
    gfx->fillCircle(cx + frontShift + colR, swTop + 2, max(1, colR - 1), C_ESPUMA);
    desenharDetalheEmblema(cx + frontShift, swTop + swH / 2 + 2, it.detalhe, cBase, cSec, cOut);
  } else {
    // 4: Gola rendada + Broche frontal da Capinha Mágica
    int collarY = bodyCy + (int)round(0.20f * ry);
    int collarW = max(14, (int)round(rx * 1.46f * neckWMod));
    int colH = max(5, (int)round(5.0f * effScale));
    gfx->fillRoundRect(cx - collarW / 2, collarY, collarW, colH, 3, cOut);
    gfx->fillRoundRect(cx - collarW / 2 + 1, collarY + 1, collarW - 2, colH - 2, 2, cLuz);
    for (int lx = cx - collarW / 2 + 3; lx <= cx + collarW / 2 - 4; lx += 4) {
      gfx->drawPixel(lx, collarY + colH - 2, C_ESPUMA);
    }
    desenharDetalheEmblema(cx + frontShift, collarY + colH / 2 + 1, (it.detalhe == DET_NENHUM) ? DET_ESTRELA : it.detalhe, cBase, cSec, cOut);
  }
}

void desenharChapeu(int id, int cx, int cy, int esc) {
  ItemCatalogo it;
  if (buscarItemBoutique(CAT_BOUTIQUE_CHAPEU, (uint8_t)id, it)) {
    desenharChapeuParam(cx, cy, (float)esc, it);
  }
}

void desenharRoupaParam(int cx, int cy, float s, const ItemCatalogo &it) {
  if (it.itemId == 0) return;
  int rx = max(12, (int)round(11.0f * s));
  int ry = max(12, (int)round(12.0f * s));
  desenharRoupaCorpoParam(cx, cy - (int)round(4.0f * s), rx, ry, s * 0.68f, 0.0f, 1, it, true);
  desenharRoupaCorpoParam(cx, cy - (int)round(4.0f * s), rx, ry, s * 0.68f, 0.0f, 1, it, false);
}

void desenharRoupa(int id, int x, int y, int esc) {
  ItemCatalogo it;
  if (buscarItemBoutique(CAT_BOUTIQUE_ROUPA, (uint8_t)id, it)) {
    desenharRoupaParam(x + 8 * esc, y + 10 * esc, (float)esc * 0.65f, it);
  }
}


void desenharSombraDither3D(int cx, int groundY, int rx, int ry, uint16_t corSombra) {
  if (rx < 2) rx = 2;
  if (ry < 2) ry = 2;
  if (cx + rx < 0 || cx - rx >= 240) return;
  for (int dy = -ry; dy <= ry; dy++) {
    for (int dx = -rx; dx <= rx; dx++) {
      float d = (float)(dx * dx) / (float)(rx * rx) + (float)(dy * dy) / (float)(ry * ry);
      if (d <= 1.0f) {
        int px = cx + dx;
        int py = groundY + dy;
        if (px >= 0 && px < 240 && py >= 0 && py < 240 && (d < 0.48f || (((px + py) & 1) == 0))) {
          gfx->drawPixel(px, py, corSombra);
        }
      }
    }
  }
}

void desenharOrelha25D(int ox, int oy, int rxO, int ryO, uint16_t corBase, uint16_t corSombra, uint16_t corInt, bool pontaRosa, bool ehFrente, uint16_t corContorno = C_OUTLINE_ROSA) {
  uint16_t cCorpo = ehFrente ? corBase : corSombra;
  gfx->fillEllipse(ox, oy, rxO + 1, ryO + 1, corContorno);
  gfx->fillEllipse(ox, oy, max(1, rxO - 1), max(1, ryO - 1), pontaRosa ? C_ROSA_CHQ : cCorpo);
  if (!pontaRosa && ryO >= 4) {
    gfx->fillEllipse(ox, oy + 1, max(1, rxO / 2), max(1, ryO / 2), corInt);
  }
  if (pontaRosa && ryO >= 4) {
    gfx->fillEllipse(ox, oy + 2, max(1, rxO - 1), max(1, ryO / 2), cCorpo);
  }
}

void desenharOrelhaNeko25D(int ox, int oy, int tiltDir, float scMult, uint16_t corBase, uint16_t corSombra, bool ehFrente, bool cobrirBase, uint16_t corContorno = 0xA2C9) {
  uint16_t cCorpo = ehFrente ? corBase : lerpColor565(corBase, corSombra, 0.45f);
  int w = max(5, (int)round(6.2f * scMult));
  int h = max(9, (int)round(13.2f * scMult));
  int tipX = ox + tiltDir * max(2, (int)(w / 2.6f));
  int tipY = oy - h;
  if (!cobrirBase) {
    gfx->fillTriangle(ox - w, oy + 2, ox + w, oy + 2, tipX, tipY, corContorno);
    gfx->fillTriangle(ox - w + 2, oy + 2, ox + w - 2, oy + 2, tipX, tipY + 2, cCorpo);
    if (h >= 7) {
      gfx->fillTriangle(ox - max(2, w - 3), oy + 1, ox + max(2, w - 3), oy + 1, tipX, tipY + 5, C_ROSA_DOCE);
    }
  } else {
    // Apaga o contorno inferior da orelha na junção com a cabeça para o pelo subir contínuo
    gfx->fillTriangle(ox - w + 2, oy + 4, ox + w - 2, oy + 4, tipX, tipY + 3, corBase);
    if (h >= 7) {
      gfx->fillTriangle(ox - max(2, w - 3), oy + 1, ox + max(2, w - 3), oy + 1, tipX, tipY + 5, C_ROSA_DOCE);
    }
  }
}

void desenharOrelhaLop25D(int ox, int oy, int sideDir, float scMult, int flopDx, uint16_t corBase, uint16_t corSombra, uint16_t corPonta, bool ehFrente, uint16_t corContorno = 0x92A7) {
  uint16_t cCorpo = ehFrente ? corBase : corSombra;
  int earW = max(3, (int)round(4.0f * scMult));
  int earH = max(8, (int)round(13.5f * scMult));
  int midX = ox + sideDir * max(1, (int)round(2.5f * scMult)) + flopDx / 2;
  int midY = oy + earH / 2;
  int botX = ox + sideDir * max(2, (int)round(4.0f * scMult)) + flopDx;
  int botY = oy + earH;

  // Orelha comprida caída (contorno + base creme-avelã + pontinha caramelo/pêssego suave)
  gfx->fillEllipse(midX, midY, earW + 1, earH / 2 + 2, corContorno);
  gfx->fillCircle(botX, botY, earW, corContorno);
  gfx->fillEllipse(midX, midY, max(1, earW - 1), max(3, earH / 2), cCorpo);
  gfx->fillCircle(botX, botY, max(1, earW - 2), corPonta);
  if (earH >= 9) {
    gfx->fillEllipse(midX, midY + 1, max(1, earW / 2), max(2, earH / 4), C_ROSA_DOCE);
  }
}

void desenharGuelrasAxolote25D(int ax, int ay, int sideDir, float scMult, float zVal, float swayAnim, uint16_t corContorno = 0xC9CF) {
  uint16_t cBorda = corContorno;
  uint16_t cFill = (zVal >= 0.0f) ? C_ROSA_CHQ : lerpColor565(C_ROSA_CHQ, corContorno, 0.15f);
  int reach = max(5, (int)round(7.5f * scMult));
  for (int i = 0; i < 3; i++) {
    int dyOff = (i - 1) * max(3, (int)round(4.2f * scMult));
    int swayY = (int)round(sin(swayAnim + i * 1.1f) * 1.4f * scMult);
    int tx = ax + sideDir * (reach + ((i == 1) ? 1 : 0));
    int ty = ay + dyOff - (1 - i) * max(1, (int)round(1.5f * scMult)) + swayY;
    gfx->drawLine(ax, ay + dyOff, tx, ty, cBorda);
    gfx->drawLine(ax, ay + dyOff - 1, tx, ty - 1, cBorda);
    gfx->drawLine(ax, ay + dyOff + 1, tx, ty + 1, cBorda);
    gfx->fillCircle(tx, ty, max(1, (int)round(1.8f * scMult)), cBorda);
    gfx->drawLine(ax, ay + dyOff, tx, ty, cFill);
    gfx->drawPixel(tx, ty, C_UI_DESTAQUE);
  }
}

void desenharCaudaPet25D(int cx, int bodyCy, int rx, int ry, float scaleMult, float sinY, float cosY, float bouncePhase, bool andando, uint16_t corBase, uint16_t corSombra, uint16_t corContorno) {
  if (especiePet == 4) return; // Sapinho sem cauda
  float tailZ = -0.95f * cosY;
  if (tailZ > 0.28f) return;

  int baseTx = cx + (int)round(-0.90f * sinY * rx);
  int dirBack = (sinY >= 0.05f) ? -1 : 1;

  if (especiePet == 0) {
    // Cauda de Foca bipartida (formato de barbatana/leque) aparecendo conforme petYaw
    if (fabsf(sinY) < 0.14f) return;
    int ty = bodyCy + (int)round(0.42f * ry);
    float wag = sin(tempoAnim * 3.2f) * (2.2f * scaleMult);
    int tx = baseTx + dirBack * max(4, (int)round(6.0f * scaleMult));
    int rFan = max(2, (int)round(3.2f * scaleMult));
    gfx->fillTriangle(baseTx, ty, tx + dirBack * 4, ty - 4 + (int)wag, tx + dirBack * 2, ty + 4 + (int)wag, corContorno);
    gfx->fillCircle(tx + dirBack * 3, ty - 3 + (int)wag, rFan, corContorno);
    gfx->fillCircle(tx + dirBack * 3, ty + 3 + (int)wag, rFan, corContorno);
    gfx->fillCircle(tx + dirBack * 3, ty - 3 + (int)wag, max(1, rFan - 2), corSombra);
    gfx->fillCircle(tx + dirBack * 3, ty + 3 + (int)wag, max(1, rFan - 2), corBase);
  } else if (especiePet == 1) {
    // Cauda longa em 'S' do Gato balançando fluida e continuamente mesmo parado de frente
    int baseTy = bodyCy + (int)round(0.46f * ry);
    float wag = sin(tempoAnim * 3.0f) * (4.2f * scaleMult);
    int segX[4], segY[4];
    segX[0] = baseTx;
    segY[0] = baseTy;
    segX[1] = baseTx + dirBack * (int)round(7.0f * scaleMult) + (int)round(wag * 0.25f);
    segY[1] = baseTy - (int)round(2.0f * scaleMult);
    segX[2] = baseTx + dirBack * (int)round(12.0f * scaleMult) + (int)round(wag * 0.65f);
    segY[2] = baseTy - (int)round(9.0f * scaleMult);
    segX[3] = baseTx + dirBack * (int)round(9.0f * scaleMult) + (int)round(wag);
    segY[3] = baseTy - (int)round(16.0f * scaleMult) + (int)round(fabsf(wag) * 0.25f);

    int rSeg = max(2, (int)round(2.3f * scaleMult));
    for (int s = 0; s < 3; s++) {
      int xA = segX[s], yA = segY[s], xB = segX[s + 1], yB = segY[s + 1];
      for (int k = 0; k <= 5; k++) {
        float t = k / 5.0f;
        int px = (int)round(xA + (xB - xA) * t);
        int py = (int)round(yA + (yB - yA) * t);
        gfx->fillCircle(px, py, rSeg + 1, corContorno);
      }
    }
    for (int s = 0; s < 3; s++) {
      int xA = segX[s], yA = segY[s], xB = segX[s + 1], yB = segY[s + 1];
      for (int k = 0; k <= 5; k++) {
        float t = k / 5.0f;
        int px = (int)round(xA + (xB - xA) * t);
        int py = (int)round(yA + (yB - yA) * t);
        gfx->fillCircle(px, py, max(1, rSeg - 1), (s == 2) ? corBase : corSombra);
      }
    }
  } else if (especiePet == 2) {
    // Cauda larga com barbatana rosada do Axolote ondulando atrás
    if (fabsf(sinY) < 0.10f) return;
    int ty = bodyCy + (int)round(0.36f * ry);
    float wave = sin(tempoAnim * 3.4f) * (2.6f * scaleMult);
    int tx1 = baseTx + dirBack * (int)round(7.0f * scaleMult);
    int tx2 = baseTx + dirBack * (int)round(13.0f * scaleMult);
    int rBase = max(2, (int)round(3.5f * scaleMult));
    gfx->fillEllipse(tx1, ty + (int)(wave * 0.5f), rBase + 3, rBase + 1, corContorno);
    gfx->fillEllipse(tx2, ty + (int)wave, rBase + 2, rBase, corContorno);
    gfx->fillEllipse(tx1, ty + (int)(wave * 0.5f), rBase + 1, max(1, rBase - 1), C_UI_DESTAQUE);
    gfx->fillEllipse(tx2, ty + (int)wave, rBase, max(1, rBase - 2), C_ROSA_CHQ);
    gfx->drawLine(baseTx, ty, tx2, ty + (int)wave, corBase);
  } else if (especiePet == 3) {
    // Rabinho pompom grande e redondinho do Coelho Lop
    if (fabsf(sinY) < 0.14f) return;
    int ty = bodyCy + (int)round(0.36f * ry);
    int tx = baseTx + dirBack * max(2, (int)round(4.0f * scaleMult));
    int rPom = max(4, (int)round(5.4f * scaleMult));
    gfx->fillCircle(tx, ty, rPom + 1, corContorno);
    gfx->fillCircle(tx, ty, max(2, rPom - 1), C_ESPUMA);
    gfx->fillCircle(tx + dirBack, ty + 1, max(1, rPom / 2), C_CREME);
  }
}

void desenharNotinhaMusical(int x, int y, uint16_t cor) {
  gfx->fillCircle(x, y + 4, 2, cor);
  gfx->drawLine(x + 2, y + 4, x + 2, y - 2, cor);
  gfx->drawLine(x + 2, y - 2, x + 5, y - 1, cor);
  gfx->drawPixel(x + 5, y, cor);
}

void desenharBrilhoEstrela4P(int x, int y, int r, uint16_t cor) {
  gfx->drawFastHLine(x - r, y, r * 2 + 1, cor);
  gfx->drawLine(x, y - r, x, y + r, cor);
  gfx->drawPixel(x, y, C_ESPUMA);
}

void desenharVeiaIrritacao(int x, int y, uint16_t cor) {
  // Símbolo '#' em ângulo kawaii de irritação
  gfx->drawLine(x - 3, y - 1, x - 1, y - 1, cor);
  gfx->drawLine(x - 1, y - 1, x - 1, y - 3, cor);
  gfx->drawLine(x + 1, y - 3, x + 1, y - 1, cor);
  gfx->drawLine(x + 1, y - 1, x + 3, y - 1, cor);
  gfx->drawLine(x - 3, y + 1, x - 1, y + 1, cor);
  gfx->drawLine(x - 1, y + 1, x - 1, y + 3, cor);
  gfx->drawLine(x + 1, y + 3, x + 1, y + 1, cor);
  gfx->drawLine(x + 1, y + 1, x + 3, y + 1, cor);
}

void desenharMiniBorboleta(int x, int y, float flap, uint16_t corAsa1, uint16_t corAsa2) {
  int w = (sin(flap) > 0.0f) ? 3 : 2;
  gfx->fillCircle(x - w, y - 1, 2, corAsa1);
  gfx->fillCircle(x + w, y - 1, 2, corAsa1);
  gfx->drawPixel(x - w + 1, y + 1, corAsa2);
  gfx->drawPixel(x + w - 1, y + 1, corAsa2);
  gfx->drawLine(x, y - 2, x, y + 2, 0x69D5);
}

void desenharSinalSonoPet(int px, int petTopY) {
  float p = sin(tempoAnim * 4.5f);
  if (p < -0.25f) return;
  int mx = px + 18;
  int my = petTopY - 8 + (int)round(sin(tempoAnim * 2.5f) * 2.0f);
  // Lua crescente em pixel art sem fundo quadrado sólido
  gfx->drawLine(mx + 1, my - 3, mx - 2, my - 1, 0xB3C3);
  gfx->drawLine(mx - 2, my - 1, mx - 2, my + 2, 0xB3C3);
  gfx->drawLine(mx - 2, my + 2, mx + 1, my + 4, 0xB3C3);
  gfx->fillCircle(mx - 1, my, 2, C_AMARELO_LUZ);
  gfx->drawPixel(mx + 1, my - 2, C_AMARELO_LUZ);
  gfx->drawPixel(mx + 1, my + 2, C_AMARELO_LUZ);
  gfx->setTextSize(1);
  gfx->setTextColor(0x69D5);
  gfx->setCursor(mx + 5, my - 4);
  gfx->print("zZ");
}

void desenharPet25D(int cx, int groundY, float scaleMult, float yaw, float bouncePhase, bool andando, bool piscando, bool ehDormindo, bool choque, uint16_t corSombraChao) {
  float effScale = scaleMult * petEscalaExtra;
  bool emQuartoLivre = (cenaAtual == CENA_QUARTO && !popupFichaAberto && !popupArmarioAberto);
  bool emBanho = (animBanhoTimer > 0 && emQuartoLivre);
  bool emCafune = (animCarinho > 0 && emQuartoLivre);
  bool emCenaViva = (!popupFichaAberto && !popupArmarioAberto && (cenaAtual == CENA_QUARTO || cenaAtual == CENA_MAPA));
  int pers = obterPersonalidadeAtiva();
  bool dancandoIdol = (pers == 1 && comerExpr == 0 && !andando && !ehDormindo && tempoParadoPet >= 1.5f && emCenaViva && !emBanho && !emCafune && !choque);

  float s = sin(bouncePhase);
  float hop = andando ? fabs(s) : 0.0f;
  float happyHop = (animLevelUp > 0) ? fabs(sin(bouncePhase * 1.4f)) * 5.0f : 0.0f;
  float danceHop = dancandoIdol ? fabs(sin(bouncePhase * 1.15f)) * 4.5f : 0.0f;
  float sapoMult = (especiePet == 4) ? 1.50f : 1.0f;
  float walkAmp = (pers == 1) ? 10.5f : ((pers == 2) ? 7.5f : ((pers == 3) ? 3.8f : 9.0f));
  float jump = (andando ? (hop * walkAmp * sapoMult) : 0.0f) + happyHop + danceHop;
  float baseSqX = (pers == 3) ? 1.06f : ((pers == 1 || pers == 2) ? 1.18f : 1.15f);
  float dSqX = (pers == 3) ? 0.10f : ((pers == 1) ? 0.26f : 0.22f);
  float baseSqY = (pers == 3) ? 0.94f : ((pers == 1 || pers == 2) ? 0.84f : 0.85f);
  float dSqY = (pers == 3) ? 0.12f : ((pers == 1) ? 0.32f : 0.28f);
  float scaleX = andando ? ((especiePet == 4 ? 1.24f : baseSqX) - (especiePet == 4 ? 0.28f : dSqX) * hop)
                         : (dancandoIdol ? (1.0f + 0.12f * sin(bouncePhase * 1.15f)) : (1.0f + 0.09f * s));
  float scaleY = andando ? ((especiePet == 4 ? 0.78f : baseSqY) + (especiePet == 4 ? 0.36f : dSqY) * hop)
                         : (dancandoIdol ? (1.0f - 0.12f * sin(bouncePhase * 1.15f)) : (1.0f - 0.09f * s));

  if (emBanho) {
    float prog = (float)(ANIM_BANHO_DURACAO - animBanhoTimer) / (float)ANIM_BANHO_DURACAO;
    if (prog < 0.25f) {
      float p1 = prog / 0.25f;
      float arc = sin(p1 * 3.14159f);
      jump = arc * 28.0f;
      scaleX = 1.28f - 0.42f * arc;
      scaleY = 0.74f + 0.46f * arc;
    } else if (prog < 0.75f) {
      float bHop = fabs(sin(prog * 28.0f));
      jump = bHop * 10.0f;
      scaleX = 1.20f - 0.28f * bHop;
      scaleY = 0.82f + 0.34f * bHop;
    } else {
      float p3 = (prog - 0.75f) / 0.25f;
      float bHop = fabs(sin(p3 * 9.42f));
      jump = bHop * 8.0f;
      scaleX = 1.14f - 0.20f * bHop;
      scaleY = 0.86f + 0.24f * bHop;
    }
  } else if (emCafune) {
    float cHop = fabs(sin(bouncePhase * 1.6f));
    jump = cHop * 8.0f;
    scaleX = 1.22f - 0.30f * cHop;
    scaleY = 0.78f + 0.34f * cHop;
  }

  if (ehDormindo) {
    jump = 0.0f;
    scaleX = 1.05f + 0.03f * s;
    scaleY = 0.90f - 0.03f * s;
  }

  if (dancaPose >= 1 && dancaPose <= 4) {
    float pD = min(1.0f, dancaPoseTimer * 2.2f);
    float arcD = sin(pD * 3.14159f);
    if (dancaPose == 3) {
      jump = arcD * 18.0f;
      scaleX = 1.18f - 0.30f * arcD;
      scaleY = 0.84f + 0.32f * arcD;
    } else if (dancaPose == 1 || dancaPose == 2) {
      jump = arcD * 9.0f;
      scaleX = 1.12f - 0.18f * arcD;
      scaleY = 0.88f + 0.20f * arcD;
    } else {
      jump = arcD * 6.0f;
      scaleX = 1.08f - 0.12f * arcD;
      scaleY = 0.92f + 0.14f * arcD;
    }
  } else if (dancaPose == 5) {
    jump = 0.0f;
    scaleX = 1.10f;
    scaleY = 0.88f;
  }

  if (comerExpr == 1) {
    float mSq = fabs(sin(tempoCutsceneComida * 9.0f));
    scaleX = 1.0f + 0.14f * mSq;
    scaleY = 1.0f - 0.13f * mSq;
  } else if (comerExpr == 2) {
    scaleX = 1.0f + 0.03f * s;
    scaleY = 1.0f - 0.03f * s;
  } else if (comerExpr == 3) {
    scaleX = 1.0f + 0.06f * s;
    scaleY = 1.0f - 0.06f * s;
  } else if (comerExpr == 5) {
    float eW = sin(tempoCutsceneComida * 10.0f);
    scaleX = 1.0f - 0.12f * eW;
    scaleY = 1.0f + 0.14f * eW;
  } else if (comerExpr == 4) {
    scaleX = 1.12f;
    scaleY = 0.85f;
  }

  int baseY = groundY - (int)round(jump);

  // 1. Sombra elíptica 3D com dithering no chão (encolhe ao pular)
  float shadowShrink = 1.0f - min(0.55f, jump / 16.0f);
  int sRx = max(6, (int)(20.0f * effScale * scaleX * shadowShrink));
  int sRy = max(2, (int)(5.0f * effScale * shadowShrink));
  desenharSombraDither3D(cx, groundY, sRx, sRy, corSombraChao);

  // 2. Paleta natural exclusiva de cada espécie (sem troca de cor por rota)
  uint16_t corBase, corSombraLat, corBochecha, corOrelhaInt, corPes, corPontaLop;
  uint16_t corContorno = 0x43B5;
  uint16_t corRosto = 0x2A6E;
  if (especiePet == 0) {
    // 0: FOCA - Branco-gelo perolado + sombra azul-lavanda claro + contorno azul-oceano médio
    corBase = blendColor565(C_ESPUMA, C_CEU_PASTEL_3, 0.30f);
    corSombraLat = blendColor565(C_LILAS, C_CEU_PASTEL_3, 0.52f);
    corBochecha = C_ROSA_DOCE;
    corOrelhaInt = C_ROSA_DOCE;
    corPes = corSombraLat;
    corPontaLop = corSombraLat;
    corContorno = 0x43B5;
    corRosto = 0x2A6E;
  } else if (especiePet == 1) {
    // 1: GATO - Creme-baunilha / pêssego clarinho + sombra pêssego suave + contorno caramelo-terracota
    corBase = blendColor565(C_CREME, C_PESSEGO, 0.16f);
    corSombraLat = C_PESSEGO;
    corBochecha = C_ROSA_CHQ;
    corOrelhaInt = C_ROSA_DOCE;
    corPes = corSombraLat;
    corPontaLop = corSombraLat;
    corContorno = 0xA2C9;
    corRosto = 0x69A4;
  } else if (especiePet == 2) {
    // 2: AXOLOTE - Rosa bebê algodão-doce + sombra lilás-rosado + contorno rosa-framboesa
    corBase = C_ROSA_DOCE;
    corSombraLat = blendColor565(C_LILAS, C_UI_FUNDO, 0.50f);
    corBochecha = C_ROSA_CHQ;
    corOrelhaInt = C_ROSA_CHQ;
    corPes = corSombraLat;
    corPontaLop = C_ROSA_CHQ;
    corContorno = 0xC9CF;
    corRosto = 0x812A;
  } else if (especiePet == 3) {
    // 3: COELHO LOP - Creme-avelã clarinho + pontas pêssego/caramelo + contorno avelã-canela
    corBase = blendColor565(C_CREME, C_AREIA, 0.24f);
    corSombraLat = blendColor565(C_PESSEGO, C_AREIA_SOMBRA, 0.32f);
    corBochecha = C_ROSA_CHQ;
    corOrelhaInt = C_ROSA_DOCE;
    corPontaLop = blendColor565(C_PESSEGO, C_AREIA_SOMBRA, 0.48f);
    corPes = corPontaLop;
    corContorno = 0x92A7;
    corRosto = 0x5983;
  } else {
    // 4: SAPO - Verde-menta pastel luminoso + sombra verde-água suave + contorno verde-esmeralda
    corBase = blendColor565(C_MENTA_1, C_MENTA_2, 0.42f);
    corSombraLat = C_MENTA_1;
    corBochecha = C_ROSA_CHQ;
    corOrelhaInt = C_CREME_AMARELO;
    corPes = corSombraLat;
    corPontaLop = corSombraLat;
    corContorno = 0x2C4A;
    corRosto = 0x1A66;
  }

  // Porte distinto nos 3 estágios (Bebê < Criança < Adulto) + proporção anatômica da espécie
  float stageRx = (estagio == 0) ? 16.0f : ((estagio == 1) ? 18.0f : 20.0f);
  float stageRy = (estagio == 0) ? 15.0f : ((estagio == 1) ? 19.0f : 22.0f);
  if (especiePet == 0) { stageRx *= 1.04f; stageRy *= 0.98f; }
  else if (especiePet == 1) { stageRx *= 0.91f; stageRy *= 1.02f; }
  else if (especiePet == 2) { stageRx *= 1.05f; stageRy *= 0.96f; }
  else if (especiePet == 4) { stageRx *= 1.06f; stageRy *= 0.90f; }

  int rx = max(10, (int)round(stageRx * effScale * scaleX));
  int ry = max(10, (int)round(stageRy * effScale * scaleY));
  int bodyCy = baseY - ry - max(2, (int)(3.0f * effScale));

  float yawRad = yaw * 1.15f;
  float sinY = sin(yawRad);
  float cosY = cos(yawRad);
  float spread = sqrt(max(0.35f, 1.0f - 0.60f * yaw * yaw));
  float faceCenterX = cx + yaw * (rx * 0.35f);
  float stride = andando ? sin(bouncePhase) * 0.25f : 0.0f;

  // Coordenadas 3D para orelhas / guelras / calombos oculares por espécie
  float featLx = -0.50f, featLy = -0.82f, featLz = 0.04f;
  if (especiePet == 2) { featLx = -0.86f; featLy = -0.22f; featLz = 0.06f; }
  else if (especiePet == 3) { featLx = -0.64f; featLy = -0.68f; featLz = 0.05f; }
  else if (especiePet == 4) { featLx = -0.44f; featLy = -0.96f; featLz = 0.14f; }

  int elX = cx + (int)round((featLx * cosY + featLz * sinY) * rx);
  int elY = bodyCy + (int)round(featLy * ry);
  float elZ = -featLx * sinY + featLz * cosY;

  int erX = cx + (int)round((-featLx * cosY + featLz * sinY) * rx);
  int erY = bodyCy + (int)round(featLy * ry);
  float erZ = featLx * sinY + featLz * cosY;

  if (especiePet == 1) {
    // Gato: orelhas acompanham a curva superior da cabeça e têm a base encaixada dentro dela
    elX = (int)round(cx + (yaw * 0.26f - 0.34f * spread) * rx);
    erX = (int)round(cx + (yaw * 0.26f + 0.34f * spread) * rx);
    float dxNormL = constrain((float)(elX - cx) / max(1, rx), -0.85f, 0.85f);
    float dxNormR = constrain((float)(erX - cx) / max(1, rx), -0.85f, 0.85f);
    int earSink = (int)round(5.0f * effScale);
    elY = bodyCy - (int)round(sqrt(max(0.25f, 1.0f - dxNormL * dxNormL)) * ry) + earSink;
    erY = bodyCy - (int)round(sqrt(max(0.25f, 1.0f - dxNormR * dxNormR)) * ry) + earSink;
  }

  int lopFlopDx = (int)round(-yaw * 4.5f * effScale - (andando ? fabs(s) * 4.0f * effScale : 0.0f));
  int armR = max(3, (int)(3.8f * effScale));
  int alX = cx + (int)round((-0.88f * cosY + (0.12f - stride) * sinY) * rx);
  int alY = bodyCy + (int)round(((especiePet == 0) ? 0.38f : 0.28f) * ry);
  float alZ = 0.88f * sinY + (0.12f - stride) * cosY;

  int arX = cx + (int)round((0.88f * cosY + (0.12f + stride) * sinY) * rx);
  int arY = bodyCy + (int)round(((especiePet == 0) ? 0.38f : 0.28f) * ry);
  float arZ = -0.88f * sinY + (0.12f + stride) * cosY;

  bool bracoEsqAlto = false;
  bool bracoDirAlto = false;
  if (comerExpr > 0) {
    // Rotina única dos braços originais na cutscene (NUNCA duplica nem desenha braço atrás)
    alZ = 0.70f;
    arZ = 0.70f;
    if (comerExpr == 1) {
      // Mastigando: levemente inclinados para frente em direção ao prato
      alX = cx - (int)round(0.76f * cosY * rx);
      alY = bodyCy + (int)round(0.24f * ry);
      arX = cx + (int)round(0.76f * cosY * rx);
      arY = bodyCy + (int)round(0.24f * ry);
    } else if (comerExpr == 3) {
      // NHAM!: erguidos gentilmente para cima
      alX = cx - (int)round(0.94f * rx);
      alY = bodyCy - (int)round(0.24f * ry);
      arX = cx + (int)round(0.94f * rx);
      arY = bodyCy - (int)round(0.24f * ry);
    } else if (comerExpr == 5) {
      // AMOU!!: os dois braços originais bem erguidos no alto
      alX = cx - (int)round(0.92f * cosY * rx);
      alY = bodyCy - (int)round(0.56f * ry);
      arX = cx + (int)round(0.92f * cosY * rx);
      arY = bodyCy - (int)round(0.56f * ry);
    } else if (comerExpr == 4) {
      // ECA!!: recolhidos para dentro na frente do peito
      alX = cx - (int)round(0.52f * rx);
      alY = bodyCy + (int)round(0.42f * ry);
      arX = cx + (int)round(0.52f * rx);
      arY = bodyCy + (int)round(0.42f * ry);
    }
  } else if (dancaPose == 1) {
    alX = cx - (int)round(0.95f * rx);
    alY = bodyCy - (int)round(0.84f * ry);
    alZ = 0.70f;
    bracoEsqAlto = true;
    arX = cx + (int)round(0.84f * rx);
    arY = bodyCy + (int)round(0.54f * ry);
    arZ = 0.35f;
  } else if (dancaPose == 2) {
    arX = cx + (int)round(0.95f * rx);
    arY = bodyCy - (int)round(0.84f * ry);
    arZ = 0.70f;
    bracoDirAlto = true;
    alX = cx - (int)round(0.84f * rx);
    alY = bodyCy + (int)round(0.54f * ry);
    alZ = 0.35f;
  } else if (dancaPose == 3) {
    alX = cx - (int)round(1.02f * rx);
    alY = bodyCy - (int)round(0.94f * ry);
    alZ = 0.70f;
    arX = cx + (int)round(1.02f * rx);
    arY = bodyCy - (int)round(0.94f * ry);
    arZ = 0.70f;
    bracoEsqAlto = true;
    bracoDirAlto = true;
  } else if (dancaPose == 4) {
    alX = cx - (int)round(1.16f * rx);
    alY = bodyCy - (int)round(0.06f * ry);
    alZ = 0.65f;
    arX = cx + (int)round(1.16f * rx);
    arY = bodyCy - (int)round(0.06f * ry);
    arZ = 0.65f;
    bracoEsqAlto = true;
    bracoDirAlto = true;
  } else if (dancaPose == 5) {
    alX = cx - (int)round(0.58f * rx);
    alY = bodyCy + (int)round(0.54f * ry);
    alZ = 0.70f;
    arX = cx + (int)round(0.58f * rx);
    arY = bodyCy + (int)round(0.54f * ry);
    arZ = 0.70f;
  }

  // Headphone posição 3D encaixada na silhueta de cada espécie
  float cupRatio = (especiePet == 0) ? 0.78f : ((especiePet == 2) ? 0.96f : ((especiePet == 4) ? 0.96f : 0.91f));
  float cupYFrac = (especiePet == 4) ? 0.02f : -0.18f;
  int cupL_X = cx + (int)round((-cupRatio * cosY + 0.06f * sinY) * rx);
  int cupL_Y = bodyCy + (int)round(cupYFrac * ry);
  float cupL_Z = cupRatio * sinY + 0.06f * cosY;
  int cupR_X = cx + (int)round((cupRatio * cosY + 0.06f * sinY) * rx);
  int cupR_Y = bodyCy + (int)round(cupYFrac * ry);
  float cupR_Z = -cupRatio * sinY + 0.06f * cosY;

  ItemCatalogo hatItem;
  memset(&hatItem, 0, sizeof(hatItem));
  bool temHat = false; // Chapéus desativados temporariamente para apresentação
  ItemCatalogo clothItem;
  bool temCloth = (lookEquipado[1] > 0) && buscarItemBoutique(CAT_BOUTIQUE_ROUPA, (uint8_t)lookEquipado[1], clothItem) && itemAtivoApresentacao(clothItem);

  // --- CAMADA TRASEIRA (atrás do corpo) ---
  if (temCloth) {
    desenharRoupaCorpoParam(cx, bodyCy, rx, ry, effScale, yaw, especiePet, clothItem, true);
  }

  desenharCaudaPet25D(cx, bodyCy, rx, ry, effScale, sinY, cosY, bouncePhase, andando, corBase, corSombraLat, corContorno);

  if (especiePet == 1) {
    desenharOrelhaNeko25D(elX, elY, -1, effScale, corBase, corSombraLat, (elZ >= 0.0f), false, corContorno);
    desenharOrelhaNeko25D(erX, erY, +1, effScale, corBase, corSombraLat, (erZ >= 0.0f), false, corContorno);
  } else {
    if (elZ < 0.0f) {
      if (especiePet == 2) desenharGuelrasAxolote25D(elX, elY, -1, effScale, elZ, tempoAnim * 3.4f, corContorno);
      else if (especiePet == 3) desenharOrelhaLop25D(elX, elY, -1, effScale, lopFlopDx, corBase, corSombraLat, corPontaLop, false, corContorno);
    }
    if (erZ < 0.0f) {
      if (especiePet == 2) desenharGuelrasAxolote25D(erX, erY, +1, effScale, erZ, tempoAnim * 3.4f + 0.7f, corContorno);
      else if (especiePet == 3) desenharOrelhaLop25D(erX, erY, +1, effScale, lopFlopDx, corBase, corSombraLat, corPontaLop, false, corContorno);
    }
  }
  if (alZ < -0.05f) {
    if (especiePet == 0) {
      gfx->fillEllipse(alX - 2, alY + 2, armR + 2, max(2, armR - 1), corContorno);
      gfx->fillEllipse(alX - 2, alY + 2, armR, max(1, armR - 2), corSombraLat);
    } else {
      gfx->fillCircle(alX, alY, armR + 1, corContorno);
      gfx->fillCircle(alX, alY, max(1, armR - 1), corSombraLat);
    }
  }
  if (arZ < -0.05f) {
    if (especiePet == 0) {
      gfx->fillEllipse(arX + 2, arY + 2, armR + 2, max(2, armR - 1), corContorno);
      gfx->fillEllipse(arX + 2, arY + 2, armR, max(1, armR - 2), corSombraLat);
    } else {
      gfx->fillCircle(arX, arY, armR + 1, corContorno);
      gfx->fillCircle(arX, arY, max(1, armR - 1), corSombraLat);
    }
  }
  if (temHat && hatItem.silhueta == SIL_4) {
    int cupR = max(3, (int)(4.5f * effScale));
    if (cupL_Z < -0.05f) {
      gfx->fillRoundRect(cupL_X - cupR, cupL_Y - cupR - 1, cupR * 2, cupR * 2 + 2, 2, hatItem.corContorno);
      gfx->fillRoundRect(cupL_X - cupR + 1, cupL_Y - cupR, cupR * 2 - 2, cupR * 2, 2, hatItem.corSec);
    }
    if (cupR_Z < -0.05f) {
      gfx->fillRoundRect(cupR_X - cupR, cupR_Y - cupR - 1, cupR * 2, cupR * 2 + 2, 2, hatItem.corContorno);
      gfx->fillRoundRect(cupR_X - cupR + 1, cupR_Y - cupR, cupR * 2 - 2, cupR * 2, 2, hatItem.corSec);
    }
  }

  // --- PÉS COM CICLO DE CAMINHADA (e batidinha de pé Rebelde + poeirinha ao correr) ---
  int footRx = max(3, (int)(5.0f * effScale));
  int footRy = max(2, (int)(3.2f * effScale));
  int flX = cx + (int)round((-0.42f * cosY + (0.20f + stride) * sinY) * rx);
  int frX = cx + (int)round((0.42f * cosY + (0.20f - stride) * sinY) * rx);
  bool tapRebelde = (pers == 2 && !andando && !ehDormindo && emCenaViva && (((int)(tempoAnim * 8.0f)) % 4 == 1));
  int flY = baseY - footRy + (andando && stride > 0 ? -2 : 0);
  int frY = baseY - footRy + (andando && stride < 0 ? -2 : (tapRebelde ? -2 : 0));

  if (pers == 2 && andando && !ehDormindo && emCenaViva) {
    int dirTrail = (yaw >= 0.0f) ? -1 : 1;
    for (int p = 0; p < 3; p++) {
      float ph = fmod(tempoAnim * 5.2f + p * 0.34f, 1.0f);
      int pxDust = cx + dirTrail * (int)(12.0f + ph * 14.0f);
      int pyDust = groundY - 2 - (int)(ph * 6.0f);
      int rDust = max(1, (int)round((1.0f - ph) * 3.0f));
      gfx->fillCircle(pxDust, pyDust, rDust, (p % 2 == 0) ? C_ESPUMA : C_UI_BORDA);
    }
  }

  gfx->fillEllipse(flX, flY, footRx + 1, footRy + 1, corContorno);
  gfx->fillEllipse(flX, flY, footRx - 1, footRy - 1, corPes);
  gfx->fillEllipse(frX, frY, footRx + 1, footRy + 1, corContorno);
  gfx->fillEllipse(frX, frY, footRx - 1, footRy - 1, (especiePet == 3) ? corPes : corBase);

  // --- CORPO VOLUMÉTRICO 3D POR ESPÉCIE (BLOCOS PIXEL ART 2x2) ---
  int leanDx = (pers == 2 && andando && !ehDormindo) ? ((yaw >= 0.0f) ? 3 : -3) : 0;
  float lxLight = -0.45f - yaw * 0.35f;
  float lyLight = -0.65f;
  float lzLight = 0.60f;
  for (int dy = -ry; dy <= ry; dy += 2) {
    float ny = (float)dy / (float)ry;
    int rowLean = (int)round((0.5f - ny * 0.5f) * (float)leanDx);
    float widthMod;
    if (especiePet == 0) {
      widthMod = 0.80f + 0.30f * ny; // Foca: pera gordinha na parte inferior
    } else if (especiePet == 2) {
      widthMod = 1.04f - 0.12f * ny; // Axolote: cabeça mais larga/ovalada
    } else if (especiePet == 4) {
      widthMod = 0.94f + 0.10f * (1.0f - ny * ny); // Sapinho: compacto arredondado
    } else {
      widthMod = (estagio == 0) ? 0.98f : (0.90f + 0.14f * ny);
    }
    float effRx = (float)rx * widthMod;
    for (int dx = -rx - 4; dx <= rx + 4; dx += 2) {
      float nx = (float)dx / effRx;
      float r2 = nx * nx + ny * ny;
      if (r2 <= 1.0f) {
        uint16_t col = corBase;
        if (r2 > 0.78f) {
          col = corContorno;
        } else {
          float nz = sqrt(max(0.0f, 1.0f - r2));
          float shade = nx * lxLight + ny * lyLight + nz * lzLight;
          if (shade > 0.67f && ny < -0.05f) {
            col = C_ESPUMA;
          } else if (shade < 0.14f) {
            col = corSombraLat;
          } else if (shade < 0.25f && ((((dx >> 1) + (dy >> 1)) & 1) != 0)) {
            col = corSombraLat;
          } else {
            col = corBase;
          }
        }
        desenharBlocoPx(cx + rowLean + dx, bodyCy + dy, 2, col);
      }
    }
  }

  // Detalhes de tronco específicos: barriguinha branca da Foca / creme-amarelo do Sapo
  int frontShift = (int)round(yaw * (rx * 0.35f));
  float faceScaleX = spread;
  if (especiePet == 0) {
    gfx->fillEllipse(cx + frontShift, bodyCy + (int)(0.40f * ry), max(4, (int)(rx * 0.56f * faceScaleX)), max(4, (int)(ry * 0.36f)), C_ESPUMA);
  } else if (especiePet == 4) {
    int belRx = max(5, (int)(rx * 0.58f * faceScaleX));
    int belRy = max(4, (int)(ry * 0.35f));
    int belY = bodyCy + (int)(0.42f * ry);
    uint16_t corDivBarriga = blendColor565(C_CREME_AMARELO, corContorno, 0.32f);
    gfx->fillEllipse(cx + frontShift, belY, belRx + 1, belRy + 1, corDivBarriga);
    gfx->fillEllipse(cx + frontShift, belY, belRx, belRy, C_CREME_AMARELO);
  }

  // --- CAMADA FRONTAL (orelhas/guelras/calombos, roupa, rosto, chapéu) ---
  if (especiePet == 1) {
    // Pass 2: preenche a base da orelha com o pelo da cabeça para apagar a emenda inferior
    desenharOrelhaNeko25D(elX, elY, -1, effScale, corBase, corSombraLat, (elZ >= 0.0f), true, corContorno);
    desenharOrelhaNeko25D(erX, erY, +1, effScale, corBase, corSombraLat, (erZ >= 0.0f), true, corContorno);
  } else {
    if (elZ >= 0.0f) {
      if (especiePet == 2) desenharGuelrasAxolote25D(elX, elY, -1, effScale, elZ, tempoAnim * 3.4f, corContorno);
      else if (especiePet == 3) desenharOrelhaLop25D(elX, elY, -1, effScale, lopFlopDx, corBase, corSombraLat, corPontaLop, true, corContorno);
    }
    if (erZ >= 0.0f) {
      if (especiePet == 2) desenharGuelrasAxolote25D(erX, erY, +1, effScale, erZ, tempoAnim * 3.4f + 0.7f, corContorno);
      else if (especiePet == 3) desenharOrelhaLop25D(erX, erY, +1, effScale, lopFlopDx, corBase, corSombraLat, corPontaLop, true, corContorno);
    }
  }

  // Sapinho: dois calombos oculares redondos bem visíveis no topo da cabeça
  int bumpR = max(4, (int)round(5.4f * effScale));
  if (especiePet == 4) {
    gfx->fillCircle(elX, elY + 1, bumpR + 1, corContorno);
    gfx->fillCircle(erX, erY + 1, bumpR + 1, corContorno);
    gfx->fillCircle(elX, elY + 1, max(2, bumpR - 1), corBase);
    gfx->fillCircle(erX, erY + 1, max(2, bumpR - 1), corBase);
  }

  // Braços / nadadeiras na frente (com ponte de braço apenas fora da cutscene de comida)
  if (alZ >= -0.05f) {
    if (bracoEsqAlto && comerExpr == 0) {
      int ombLX = cx - (int)round(0.76f * rx);
      int ombLY = bodyCy + (int)round(0.10f * ry);
      int midLX = (ombLX + alX) / 2;
      int midLY = (ombLY + alY) / 2;
      gfx->fillCircle(midLX, midLY, max(2, armR), corContorno);
      gfx->fillCircle(midLX, midLY, max(1, armR - 2), corBase);
    }
    if (especiePet == 0) {
      if (bracoEsqAlto || comerExpr == 3 || comerExpr == 5) {
        gfx->fillEllipse(alX, alY, armR + 2, max(2, armR - 1), corContorno);
        gfx->fillEllipse(alX, alY, armR, max(1, armR - 2), corBase);
      } else {
        gfx->fillEllipse(alX - 2, alY + 2, armR + 2, max(2, armR - 1), corContorno);
        gfx->fillEllipse(alX - 2, alY + 2, armR, max(1, armR - 2), corBase);
      }
    } else {
      gfx->fillCircle(alX, alY, armR + 1, corContorno);
      gfx->fillCircle(alX, alY, max(1, armR - 1), corBase);
    }
  }
  if (arZ >= -0.05f) {
    if (bracoDirAlto && comerExpr == 0) {
      int ombRX = cx + (int)round(0.76f * rx);
      int ombRY = bodyCy + (int)round(0.10f * ry);
      int midRX = (ombRX + arX) / 2;
      int midRY = (ombRY + arY) / 2;
      gfx->fillCircle(midRX, midRY, max(2, armR), corContorno);
      gfx->fillCircle(midRX, midRY, max(1, armR - 2), corBase);
    }
    if (especiePet == 0) {
      if (bracoDirAlto || comerExpr == 3 || comerExpr == 5) {
        gfx->fillEllipse(arX, arY, armR + 2, max(2, armR - 1), corContorno);
        gfx->fillEllipse(arX, arY, armR, max(1, armR - 2), corBase);
      } else {
        gfx->fillEllipse(arX + 2, arY + 2, armR + 2, max(2, armR - 1), corContorno);
        gfx->fillEllipse(arX + 2, arY + 2, armR, max(1, armR - 2), corBase);
      }
    } else {
      gfx->fillCircle(arX, arY, armR + 1, corContorno);
      gfx->fillCircle(arX, arY, max(1, armR - 1), corBase);
    }
  }

  // Roupas rotacionando em 3D com petYaw e recorte anatômico por espécie
  if (temCloth) {
    desenharRoupaCorpoParam(cx, bodyCy, rx, ry, effScale, yaw, especiePet, clothItem, false);
  }

  // --- ROSTO PROJETADO EM 2.5D COM TRAVA DE SILHUETA ---
  int padSil = max(3, (int)round(3.0f * petEscalaExtra));
  int minFaceX = cx - rx + padSil;
  int maxFaceX = cx + rx - padSil;

  int eyeW = max(2, (int)((especiePet == 1 ? 4.4f : (especiePet == 4 ? 4.5f : 3.0f)) * effScale * spread));
  int eyeH = max(3, (int)((especiePet == 1 ? 7.4f : (especiePet == 4 ? 4.8f : (especiePet == 2 ? 4.0f : 5.2f))) * effScale));

  float eyeSpread = (especiePet == 2) ? 0.44f : ((especiePet == 4) ? 0.42f : 0.34f);
  int olhoLX = (especiePet == 4) ? elX : (int)round(faceCenterX - eyeSpread * spread * rx);
  int olhoRX = (especiePet == 4) ? erX : (int)round(faceCenterX + eyeSpread * spread * rx);
  olhoLX = constrain(olhoLX, minFaceX + eyeW / 2, maxFaceX - eyeW / 2);
  olhoRX = constrain(olhoRX, minFaceX + eyeW / 2, maxFaceX - eyeW / 2);
  int olhoY = (especiePet == 4) ? (elY + 1) : (bodyCy + (int)round((especiePet == 2 ? -0.10f : -0.14f) * ry));

  int bochechaLX = constrain((int)round(faceCenterX - 0.52f * spread * rx), minFaceX + 2, maxFaceX - 2);
  int bochechaRX = constrain((int)round(faceCenterX + 0.52f * spread * rx), minFaceX + 2, maxFaceX - 2);
  int bochechaY = bodyCy + (int)round(((especiePet == 4) ? -0.18f : 0.10f) * ry);

  int bocaX = constrain((int)round(faceCenterX), minFaceX + 3, maxFaceX - 3);
  int bocaY = bodyCy + (int)round(((especiePet == 4) ? -0.16f : 0.14f) * ry);

  // Bochechas fofas com foreshortening (suaves/pálidas no desgosto ECA; delicadas no AMOU)
  int chR = max(2, (int)(((especiePet == 0 || especiePet == 4) ? 3.5f : 3.0f) * effScale));
  uint16_t corBochechaFinal = corBochecha;
  if (comerExpr == 1) {
    chR += max(1, (int)round(1.0f * effScale));
  } else if (dancaPose == 4) {
    chR += max(2, (int)round(1.8f * effScale));
    corBochechaFinal = C_ROSA_CHQ;
  } else if (comerExpr == 5) {
    chR = max(2, (int)round(2.7f * effScale));
    corBochechaFinal = blendColor565(C_ROSA_DOCE, C_ROSA_CHQ, 0.35f);
  } else if (comerExpr == 4) {
    corBochechaFinal = blendColor565(corBase, C_LILAS, 0.45f);
  }
  bool mostrarBlushL = (yaw >= -0.72f);
  bool mostrarBlushR = (yaw <= 0.72f);
  if (mostrarBlushL) {
    gfx->fillEllipse(bochechaLX, bochechaY, max(1, (int)(chR * (yaw < 0 ? 1.0f : spread))), max(1, chR - 1), corBochechaFinal);
  }
  if (mostrarBlushR) {
    gfx->fillEllipse(bochechaRX, bochechaY, max(1, (int)(chR * (yaw > 0 ? 1.0f : spread))), max(1, chR - 1), corBochechaFinal);
  }

  if (especiePet == 0) {
    // Foca: bochechinhas salientes brancas ao lado do focinho + narizinho
    int focSep = max(2, (int)round(3.0f * effScale * spread));
    int focL = constrain(bocaX - focSep, minFaceX + 2, maxFaceX - 2);
    int focR = constrain(bocaX + focSep, minFaceX + 2, maxFaceX - 2);
    gfx->fillCircle(focL, bocaY, max(2, (int)(2.6f * effScale)), C_ESPUMA);
    gfx->fillCircle(focR, bocaY, max(2, (int)(2.6f * effScale)), C_ESPUMA);
  } else if (especiePet == 1) {
    // Gato: 2 bigodinhos nítidos presos na bochecha e travados dentro da silhueta
    int wL = max(2, (int)round(4.5f * effScale * (yaw < 0 ? 1.0f : spread)));
    int wR = max(2, (int)round(4.5f * effScale * (yaw > 0 ? 1.0f : spread)));
    if (mostrarBlushL) {
      int endL = max(minFaceX, bochechaLX - 1 - wL);
      gfx->drawLine(bochechaLX - 1, bochechaY - 1, endL, bochechaY - 2, corRosto);
      gfx->drawLine(bochechaLX - 1, bochechaY + 1, endL, bochechaY + 2, corRosto);
    }
    if (mostrarBlushR) {
      int endR = min(maxFaceX, bochechaRX + 1 + wR);
      gfx->drawLine(bochechaRX + 1, bochechaY - 1, endR, bochechaY - 2, corRosto);
      gfx->drawLine(bochechaRX + 1, bochechaY + 1, endR, bochechaY + 2, corRosto);
    }
  }

  // Olhos por espécie, expressões de refeição e poses de dança
  bool mastigaAberto = (comerExpr == 1) && (sin(tempoCutsceneComida * 18.0f) > 0.0f);
  bool olhoSorridenteIdol = (comerExpr == 0 && pers == 1 && !ehDormindo && !choque && dancaPose == 0 && !emBanho && !emCafune && emCenaViva && (andando || dancandoIdol) && (((int)(tempoAnim * 1.6f)) % 5 == 0));
  bool olhoSonolentoMimado = (comerExpr == 0 && pers == 3 && !andando && !ehDormindo && !choque && dancaPose == 0 && !emBanho && !emCafune && (((int)(tempoAnim * 0.9f)) % 4 == 1));
  bool bocejoMimado = (comerExpr == 0 && pers == 3 && !andando && !ehDormindo && dancaPose == 0 && emCenaViva && (((int)(tempoAnim * 0.7f)) % 6 == 3));

  if (comerExpr == 1) {
    // Mastigando: olhinhos fofos fechadinhos ('> <' suave)
    int ew = max(2, (int)round(2.4f * faceScaleX * effScale));
    int eo = max(1, (int)round(1.3f * effScale));
    gfx->drawLine(olhoLX - ew, olhoY - eo, olhoLX + ew, olhoY, corRosto);
    gfx->drawLine(olhoLX - ew, olhoY + eo, olhoLX + ew, olhoY, corRosto);
    gfx->drawLine(olhoRX + ew, olhoY - eo, olhoRX - ew, olhoY, corRosto);
    gfx->drawLine(olhoRX + ew, olhoY + eo, olhoRX - ew, olhoY, corRosto);
  } else if (comerExpr == 3) {
    // NHAM! (Normal): arcos gentis '^ ^' sem pontinhos extras
    int ew = max(2, (int)round(2.5f * faceScaleX * effScale));
    int eh = max(2, (int)round(1.8f * effScale));
    gfx->drawLine(olhoLX - ew, olhoY + 1, olhoLX, olhoY - eh, corRosto);
    gfx->drawLine(olhoLX, olhoY - eh, olhoLX + ew, olhoY + 1, corRosto);
    gfx->drawLine(olhoLX - ew, olhoY + 2, olhoLX, olhoY - eh + 1, corRosto);
    gfx->drawLine(olhoLX, olhoY - eh + 1, olhoLX + ew, olhoY + 2, corRosto);

    gfx->drawLine(olhoRX - ew, olhoY + 1, olhoRX, olhoY - eh, corRosto);
    gfx->drawLine(olhoRX, olhoY - eh, olhoRX + ew, olhoY + 1, corRosto);
    gfx->drawLine(olhoRX - ew, olhoY + 2, olhoRX, olhoY - eh + 1, corRosto);
    gfx->drawLine(olhoRX, olhoY - eh + 1, olhoRX + ew, olhoY + 2, corRosto);
  } else if (comerExpr == 5) {
    // AMOU!!: olhos brilhantes estilo Sanrio/Kirby (sem cruz e sem lágrimas) + estrelinhas externas
    int kRx = max(4, (int)round(3.3f * effScale * spread));
    int kRy = max(4, (int)round(3.6f * effScale));
    gfx->fillEllipse(olhoLX, olhoY, kRx, kRy, corRosto);
    gfx->fillEllipse(olhoRX, olhoY, kRx, kRy, corRosto);

    int hiSz = (effScale >= 1.5f) ? 3 : 2;
    int secSz = (effScale >= 1.7f) ? 2 : 1;
    int bRimW = min(3, max(2, kRx / 2));
    int exArr[2] = {olhoLX, olhoRX};
    for (int i = 0; i < 2; i++) {
      int ex = exArr[i];
      gfx->fillRect(ex - max(1, kRx / 2), olhoY - max(2, kRy / 2), hiSz, hiSz, 0xFFFF);
      gfx->fillRect(ex + max(1, kRx / 3 - 1), olhoY + max(1, kRy / 4), secSz, secSz, 0xFFFF);
      gfx->drawFastHLine(ex - bRimW / 2, olhoY + kRy - 1, bRimW, C_ROSA_DOCE);
    }

    // 2 estrelinhas douradas/brancas '+' piscando suavemente ao lado externo das bochechas/cabeça
    int stL_X = cx - rx - max(6, (int)round(4.0f * effScale));
    int stR_X = cx + rx + max(6, (int)round(4.0f * effScale));
    int stL_Y = olhoY - 2 + (int)round(sin(tempoCutsceneComida * 5.0f) * 2.0f);
    int stR_Y = bochechaY - 3 - (int)round(sin(tempoCutsceneComida * 5.0f) * 2.0f);
    bool blinkAlt = (((int)(tempoCutsceneComida * 6.0f)) % 2) == 0;
    int armL = blinkAlt ? 3 : 2;
    int armR = blinkAlt ? 2 : 3;
    gfx->drawFastHLine(stL_X - armL, stL_Y, armL * 2 + 1, C_AMARELO_LUZ);
    gfx->drawFastVLine(stL_X, stL_Y - armL, armL * 2 + 1, C_AMARELO_LUZ);
    gfx->drawPixel(stL_X, stL_Y, 0xFFFF);
    gfx->drawFastHLine(stR_X - armR, stR_Y, armR * 2 + 1, C_AMARELO_LUZ);
    gfx->drawFastVLine(stR_X, stR_Y - armR, armR * 2 + 1, C_AMARELO_LUZ);
    gfx->drawPixel(stR_X, stR_Y, 0xFFFF);
  } else if (comerExpr == 4) {
    // ECA!!: olhinhos bem espremidos '> <' com 2px de espessura inclinados para o centro
    int ew = max(3, (int)round(2.9f * faceScaleX * effScale));
    int eo = max(2, (int)round(1.9f * effScale));
    gfx->drawLine(olhoLX - ew, olhoY - eo, olhoLX + ew - 1, olhoY + 1, corRosto);
    gfx->drawLine(olhoLX - ew, olhoY - eo + 1, olhoLX + ew - 1, olhoY + 2, corRosto);
    gfx->drawLine(olhoLX - ew, olhoY + eo + 1, olhoLX + ew - 1, olhoY + 1, corRosto);
    gfx->drawLine(olhoLX - ew, olhoY + eo, olhoLX + ew - 1, olhoY, corRosto);

    gfx->drawLine(olhoRX + ew, olhoY - eo, olhoRX - ew + 1, olhoY + 1, corRosto);
    gfx->drawLine(olhoRX + ew, olhoY - eo + 1, olhoRX - ew + 1, olhoY + 2, corRosto);
    gfx->drawLine(olhoRX + ew, olhoY + eo + 1, olhoRX - ew + 1, olhoY + 1, corRosto);
    gfx->drawLine(olhoRX + ew, olhoY + eo, olhoRX - ew + 1, olhoY, corRosto);
  } else if (choque || dancaPose == 5) {
    gfx->drawLine(olhoLX - 2, olhoY - 2, olhoLX + 2, olhoY, corRosto);
    gfx->drawLine(olhoLX - 2, olhoY + 2, olhoLX + 2, olhoY, corRosto);
    gfx->drawLine(olhoRX + 2, olhoY - 2, olhoRX - 2, olhoY, corRosto);
    gfx->drawLine(olhoRX + 2, olhoY + 2, olhoRX - 2, olhoY, corRosto);
    if (animDanoMini % 2 == 0) {
      gfx->drawPixel(cx - rx - 2, bodyCy - 4, C_ROSA_CHQ);
      gfx->drawPixel(cx - rx - 3, bodyCy, C_AMARELO_LUZ);
      gfx->drawPixel(cx + rx + 2, bodyCy - 4, C_ROSA_CHQ);
      gfx->drawPixel(cx + rx + 3, bodyCy, C_AMARELO_LUZ);
    }
  } else if (dancaPose == 1 || dancaPose == 2) {
    int ew = max(2, (int)round(2.6f * faceScaleX * petEscalaExtra));
    bool piscaEsq = (dancaPose == 2);
    if (piscaEsq) {
      gfx->drawLine(olhoLX - ew, olhoY - 2, olhoLX + ew, olhoY, corRosto);
      gfx->drawLine(olhoLX - ew, olhoY + 2, olhoLX + ew, olhoY, corRosto);
    } else {
      gfx->fillRoundRect(olhoLX - eyeW / 2, olhoY - eyeH / 2, eyeW, eyeH, 2, corRosto);
      gfx->drawPixel(olhoLX, olhoY - 2, C_ESPUMA);
      gfx->drawPixel(olhoLX - 1, olhoY - 1, C_AMARELO_LUZ);
    }
    if (!piscaEsq) {
      gfx->drawLine(olhoRX + ew, olhoY - 2, olhoRX - ew, olhoY, corRosto);
      gfx->drawLine(olhoRX + ew, olhoY + 2, olhoRX - ew, olhoY, corRosto);
    } else {
      gfx->fillRoundRect(olhoRX - eyeW / 2, olhoY - eyeH / 2, eyeW, eyeH, 2, corRosto);
      gfx->drawPixel(olhoRX, olhoY - 2, C_ESPUMA);
      gfx->drawPixel(olhoRX - 1, olhoY - 1, C_AMARELO_LUZ);
    }
  } else if (dancaPose == 3 || dancaPose == 4) {
    int ew = max(2, (int)round(2.6f * faceScaleX * petEscalaExtra));
    // Olhos radiantes '^ ^'
    gfx->drawLine(olhoLX - ew, olhoY + 1, olhoLX, olhoY - 2, corRosto);
    gfx->drawLine(olhoLX, olhoY - 2, olhoLX + ew, olhoY + 1, corRosto);
    gfx->drawLine(olhoLX - ew, olhoY + 2, olhoLX, olhoY - 1, corRosto);
    gfx->drawLine(olhoLX, olhoY - 1, olhoLX + ew, olhoY + 2, corRosto);

    gfx->drawLine(olhoRX - ew, olhoY + 1, olhoRX, olhoY - 2, corRosto);
    gfx->drawLine(olhoRX, olhoY - 2, olhoRX + ew, olhoY + 1, corRosto);
    gfx->drawLine(olhoRX - ew, olhoY + 2, olhoRX, olhoY - 1, corRosto);
    gfx->drawLine(olhoRX, olhoY - 1, olhoRX + ew, olhoY + 2, corRosto);
    if (dancaPose == 3) {
      gfx->drawPixel(olhoLX, olhoY - 4, C_AMARELO_LUZ);
      gfx->drawPixel(olhoLX, olhoY - 3, C_ESPUMA);
      gfx->drawPixel(olhoRX, olhoY - 4, C_AMARELO_LUZ);
      gfx->drawPixel(olhoRX, olhoY - 3, C_ESPUMA);
    }
  } else if (emBanho || emCafune || olhoSorridenteIdol) {
    int ew = max(1, (int)round(2.0f * faceScaleX));
    gfx->drawLine(olhoLX - ew, olhoY - 2, olhoLX + ew, olhoY, corRosto);
    gfx->drawLine(olhoLX - ew, olhoY + 2, olhoLX + ew, olhoY, corRosto);
    gfx->drawLine(olhoRX + ew, olhoY - 2, olhoRX - ew, olhoY, corRosto);
    gfx->drawLine(olhoRX + ew, olhoY + 2, olhoRX - ew, olhoY, corRosto);
  } else if (piscando || ehDormindo) {
    gfx->fillRect(olhoLX - eyeW / 2, olhoY, max(3, eyeW + 1), 2, corRosto);
    gfx->fillRect(olhoRX - eyeW / 2, olhoY, max(3, eyeW + 1), 2, corRosto);
  } else if (especiePet == 1) {
    // Olhos amendoados grandes e felinos com 2 brilhos internos + cílio lateral
    gfx->fillEllipse(olhoLX, olhoY, max(2, eyeW / 2), max(3, eyeH / 2), corRosto);
    gfx->fillEllipse(olhoRX, olhoY, max(2, eyeW / 2), max(3, eyeH / 2), corRosto);
    gfx->drawLine(olhoLX - eyeW / 2, olhoY - eyeH / 3, olhoLX - eyeW / 2 - 2, olhoY - eyeH / 3 - 1, corRosto);
    gfx->drawLine(olhoRX + eyeW / 2, olhoY - eyeH / 3, olhoRX + eyeW / 2 + 2, olhoY - eyeH / 3 - 1, corRosto);
    gfx->drawPixel(olhoLX - 1, olhoY - 2, C_ESPUMA); gfx->drawPixel(olhoLX, olhoY - 2, C_ESPUMA);
    gfx->drawPixel(olhoLX + 1, olhoY + 1, C_ESPUMA);
    gfx->drawPixel(olhoRX - 1, olhoY - 2, C_ESPUMA); gfx->drawPixel(olhoRX, olhoY - 2, C_ESPUMA);
    gfx->drawPixel(olhoRX + 1, olhoY + 1, C_ESPUMA);
  } else if (especiePet == 4) {
    // Sapinho: olhões brilhantes redondos dentro dos calombos superiores
    int rEye = max(2, (int)round(3.6f * effScale));
    gfx->fillCircle(olhoLX, olhoY, rEye, C_ESPUMA);
    gfx->fillCircle(olhoRX, olhoY, rEye, C_ESPUMA);
    gfx->fillCircle(olhoLX, olhoY, max(1, rEye - 1), corRosto);
    gfx->fillCircle(olhoRX, olhoY, max(1, rEye - 1), corRosto);
    gfx->drawPixel(olhoLX - 1, olhoY - 1, C_ESPUMA);
    gfx->drawPixel(olhoRX - 1, olhoY - 1, C_ESPUMA);
  } else {
    gfx->fillRoundRect(olhoLX - eyeW / 2, olhoY - eyeH / 2, eyeW, eyeH, (especiePet == 2) ? 2 : 1, corRosto);
    gfx->fillRoundRect(olhoRX - eyeW / 2, olhoY - eyeH / 2, eyeW, eyeH, (especiePet == 2) ? 2 : 1, corRosto);
    gfx->drawPixel(olhoLX, olhoY - 1, C_ESPUMA);
    gfx->drawPixel(olhoRX, olhoY - 1, C_ESPUMA);
  }

  // Sobreposições faciais das personalidades (sem mudar a geometria/cor do corpo)
  if (comerExpr == 0 && !choque && dancaPose == 0 && !emBanho && !emCafune && !ehDormindo && !piscando) {
    if (olhoSonolentoMimado && !olhoSorridenteIdol) {
      int lidW = max(4, eyeW + 2);
      int lidH = max(2, eyeH / 2);
      gfx->fillRect(olhoLX - lidW / 2, olhoY - eyeH / 2 - 1, lidW, lidH, corBase);
      gfx->fillRect(olhoRX - lidW / 2, olhoY - eyeH / 2 - 1, lidW, lidH, corBase);
      gfx->drawFastHLine(olhoLX - lidW / 2, olhoY - eyeH / 2 + lidH - 1, lidW, corRosto);
      gfx->drawFastHLine(olhoRX - lidW / 2, olhoY - eyeH / 2 + lidH - 1, lidW, corRosto);
    }
    if (pers == 2) {
      // Rebelde: sobrancelhas inclinadas enfurecidas '\ /' acima dos olhos (travadas na silhueta)
      int bw = max(3, (int)round(4.0f * effScale * spread));
      int bOffY = (especiePet == 4) ? (max(3, eyeH / 2) + 1) : (eyeH / 2 + 2);
      int bLX0 = constrain(olhoLX - bw, minFaceX, maxFaceX);
      int bLX1 = constrain(olhoLX + 1, minFaceX, maxFaceX);
      int bRX0 = constrain(olhoRX - 1, minFaceX, maxFaceX);
      int bRX1 = constrain(olhoRX + bw, minFaceX, maxFaceX);
      gfx->drawLine(bLX0, olhoY - bOffY - 2, bLX1, olhoY - bOffY + 1, corRosto);
      gfx->drawLine(bRX0, olhoY - bOffY + 1, bRX1, olhoY - bOffY - 2, corRosto);
    }
  }

  // Boquinha e nariz por espécie (ou refeição / pose de dança / emburrada Rebelde / bocejo Mimado)
  if (comerExpr == 1) {
    if (especiePet == 0) gfx->fillRect(bocaX - 1, bocaY - 2, 3, 2, corRosto);
    else if (especiePet == 1 || especiePet == 3) gfx->drawPixel(bocaX, bocaY - 2, C_ROSA_CHQ);
    int mr = max(2, (int)round(2.4f * effScale));
    if (mastigaAberto) {
      gfx->fillCircle(bocaX, bocaY + 2, mr + 1, corRosto);
      gfx->fillCircle(bocaX, bocaY + 2, mr - 1, C_ROSA_CHQ);
    } else {
      gfx->drawPixel(bocaX - mr - 1, bocaY + 1, corRosto);
      gfx->drawFastHLine(bocaX - mr, bocaY + 2, mr * 2 + 1, corRosto);
      gfx->drawPixel(bocaX + mr + 1, bocaY + 1, corRosto);
    }
  } else if (comerExpr == 2) {
    if (especiePet == 0) gfx->fillRect(bocaX - 1, bocaY - 2, 3, 2, corRosto);
    else if (especiePet == 1 || especiePet == 3) gfx->drawPixel(bocaX, bocaY - 2, C_ROSA_CHQ);
    int mr = max(2, (int)round(1.9f * effScale));
    gfx->fillCircle(bocaX, bocaY + 1, mr, corRosto);
    gfx->fillCircle(bocaX, bocaY + 1, max(1, mr - 1), C_ROSA_DOCE);
  } else if (comerExpr == 3) {
    // NHAM! (Normal): sorrisinho calmo e fofo
    if (especiePet == 0) gfx->fillRect(bocaX - 1, bocaY - 2, 3, 2, corRosto);
    else if (especiePet == 1 || especiePet == 3) gfx->drawPixel(bocaX, bocaY - 2, C_ROSA_CHQ);
    int sw = max(3, (int)round(3.4f * effScale));
    gfx->drawLine(bocaX - sw, bocaY, bocaX - sw / 2, bocaY + 2, corRosto);
    gfx->drawFastHLine(bocaX - sw / 2, bocaY + 2, sw + 1, corRosto);
    gfx->drawLine(bocaX + sw / 2, bocaY + 2, bocaX + sw, bocaY, corRosto);
  } else if (comerExpr == 5) {
    // AMOU!!: boquinha ':D' compacta e delicada com linguinha rosa
    if (especiePet == 0) gfx->fillRect(bocaX - 1, bocaY - 2, 3, 2, corRosto);
    else if (especiePet == 1 || especiePet == 3) gfx->drawPixel(bocaX, bocaY - 2, C_ROSA_CHQ);
    int mw = max(3, (int)round(3.1f * effScale));
    int mh = max(3, (int)round(2.8f * effScale));
    gfx->fillEllipse(bocaX, bocaY + mh / 2, mw, max(2, mh / 2 + 1), corRosto);
    gfx->fillEllipse(bocaX, bocaY + mh / 2, max(2, mw - 1), max(1, mh / 2), C_ROSA_CHQ);
    gfx->fillEllipse(bocaX, bocaY + mh - 1, max(1, mw / 2), max(1, mh / 3), C_ROSA_DOCE);
    gfx->drawFastHLine(bocaX - mw, bocaY, mw * 2 + 1, corRosto);
  } else if (comerExpr == 4) {
    // ECA!!: careta fofa com boquinha pequena ondulada e linguinha rosa de lado
    if (especiePet == 0) gfx->fillRect(bocaX - 1, bocaY - 2, 3, 2, corRosto);
    else if (especiePet == 1 || especiePet == 3) gfx->drawPixel(bocaX, bocaY - 2, C_ROSA_CHQ);
    int wHalf = max(4, (int)round(3.5f * effScale));
    for (int dx = -wHalf; dx <= wHalf; dx++) {
      int wy = bocaY + 1 + (int)round(sin((float)dx * 1.15f) * max(1.0f, 1.3f * effScale));
      gfx->drawPixel(bocaX + dx, wy, corRosto);
      gfx->drawPixel(bocaX + dx, wy + 1, corRosto);
    }
    int tngX = bocaX + max(2, wHalf - 2);
    int tngY = bocaY + max(3, (int)round(2.2f * effScale));
    gfx->fillCircle(tngX, tngY, max(2, (int)round(1.9f * effScale)), corRosto);
    gfx->fillCircle(tngX, tngY, max(1, (int)round(1.3f * effScale)), C_ROSA_CHQ);
    gfx->drawPixel(tngX, tngY, C_ROSA_DOCE);
  } else if (dancaPose >= 1 && dancaPose <= 4) {
    int mR = (dancaPose == 3 || dancaPose == 4) ? 3 : 2;
    gfx->fillCircle(bocaX, bocaY + 1, mR + 1, corRosto);
    gfx->fillCircle(bocaX, bocaY + 1, mR, C_ROSA_CHQ);
    gfx->drawFastHLine(bocaX - mR, bocaY - 1, mR * 2 + 1, corRosto);
    gfx->drawFastHLine(bocaX - mR + 1, bocaY, mR * 2 - 1, C_ESPUMA);
  } else if (dancaPose == 5) {
    gfx->drawPixel(bocaX - 3, bocaY + 2, corRosto);
    gfx->drawFastHLine(bocaX - 2, bocaY + 1, 5, corRosto);
    gfx->drawPixel(bocaX + 3, bocaY + 2, corRosto);
  } else if (emBanho || emCafune) {
    gfx->fillCircle(bocaX, bocaY + 1, 2, C_ROSA_CHQ);
    gfx->drawCircle(bocaX, bocaY + 1, 2, corRosto);
  } else if (!ehDormindo) {
    if (bocejoMimado) {
      gfx->fillCircle(bocaX, bocaY + 1, 2, C_ROSA_DOCE);
      gfx->drawCircle(bocaX, bocaY + 1, 2, corRosto);
    } else if (pers == 2) {
      if (especiePet == 0) gfx->fillRect(bocaX - 1, bocaY - 2, 3, 2, corRosto);
      else if (especiePet == 1 || especiePet == 3) gfx->drawPixel(bocaX, bocaY - 1, C_ROSA_CHQ);
      gfx->drawPixel(bocaX - 3, bocaY + 2, corRosto);
      gfx->drawFastHLine(bocaX - 2, bocaY + 1, 5, corRosto);
      gfx->drawPixel(bocaX + 3, bocaY + 2, corRosto);
    } else if (especiePet == 0) {
      // Focinho ':3' em 'w' e narizinho pequeno da foca
      gfx->fillRect(bocaX - 1, bocaY - 2, 3, 2, corRosto);
      gfx->drawPixel(bocaX, bocaY, corRosto);
      gfx->drawPixel(bocaX - 2, bocaY + 1, corRosto);
      gfx->drawPixel(bocaX - 1, bocaY + 1, corRosto);
      gfx->drawPixel(bocaX + 1, bocaY + 1, corRosto);
      gfx->drawPixel(bocaX + 2, bocaY + 1, corRosto);
    } else if (especiePet == 2) {
      // Sorriso largo fofo do axolote
      gfx->drawLine(bocaX - 3, bocaY, bocaX - 1, bocaY + 2, corRosto);
      gfx->drawLine(bocaX - 1, bocaY + 2, bocaX + 1, bocaY + 2, corRosto);
      gfx->drawLine(bocaX + 1, bocaY + 2, bocaX + 3, bocaY, corRosto);
    } else if (especiePet == 3) {
      // Narizinho em Y do coelho lop
      gfx->drawPixel(bocaX, bocaY - 1, C_ROSA_CHQ);
      gfx->drawPixel(bocaX, bocaY, corRosto);
      gfx->drawPixel(bocaX - 1, bocaY + 1, corRosto);
      gfx->drawPixel(bocaX + 1, bocaY + 1, corRosto);
    } else if (especiePet == 4) {
      // Boquinha larga simpática do sapo
      gfx->drawLine(bocaX - 4, bocaY, bocaX - 2, bocaY + 2, corRosto);
      gfx->drawFastHLine(bocaX - 2, bocaY + 2, 5, corRosto);
      gfx->drawLine(bocaX + 2, bocaY + 2, bocaX + 4, bocaY, corRosto);
    } else {
      // Boquinha felina delicada do gato
      gfx->drawPixel(bocaX, bocaY - 1, C_ROSA_CHQ);
      gfx->drawPixel(bocaX - 1, bocaY + 1, corRosto);
      gfx->drawPixel(bocaX, bocaY, corRosto);
      gfx->drawPixel(bocaX + 1, bocaY + 1, corRosto);
    }
  }

  // --- CHAPÉUS PROJETADOS EM 3D COM ENCAIXE ANATÔMICO POR ESPÉCIE ---
  float hatScale = ((especiePet == 0) ? 1.08f : ((especiePet == 4) ? 1.20f : 1.24f)) * effScale;
  if (temHat) {
    if (hatItem.silhueta == SIL_0) { // Laço na testa/lateral (sem tapar olhos)
      float bowXRatio = (especiePet == 0) ? -0.28f : ((especiePet == 1) ? -0.22f : ((especiePet == 4) ? -0.16f : -0.26f));
      float bowYRatio = (especiePet == 4) ? 0.94f : ((especiePet == 1) ? 0.88f : 0.85f);
      int bowExtraY = (especiePet == 4) ? -max(5, (int)round(5.0f * effScale)) : 0;
      int bowX = cx + (int)round((bowXRatio * cosY + 0.30f * sinY) * rx);
      int bowY = bodyCy - (int)round(bowYRatio * ry) + bowExtraY;
      desenharChapeuParam(bowX, bowY, hatScale, hatItem);
    } else if (hatItem.silhueta == SIL_4) { // Headphone 3D encaixado na largura craniana
      int archRx = max(10, (int)round(rx * cupRatio + ((especiePet == 4) ? 3.5f : 2.0f) * effScale));
      int frogArchH = (elY - max(4, (int)round(5.4f * effScale)) - max(5, (int)round(5.0f * effScale)));
      int archSpanFrog = max(10, cupL_Y - frogArchH);
      for (int a = 185; a <= 355; a += 7) {
        float rad = a * 3.14159f / 180.0f;
        int ax = cx + (int)round(cos(rad) * archRx);
        int ay;
        if (especiePet == 4) {
          float sinS = max(0.0f, (float)(-sin(rad)));
          float dome = 0.45f * sinS + 0.55f * sqrt(sinS);
          ay = cupL_Y - (int)round(dome * archSpanFrog);
        } else {
          ay = cupL_Y + (int)round(sin(rad) * (0.86f * ry));
        }
        gfx->fillCircle(ax, ay, max(2, (int)round(1.8f * effScale)), hatItem.corContorno);
        gfx->drawPixel(ax, ay, hatItem.corBase);
        if (a >= 210 && a <= 265) gfx->drawPixel(ax, ay - 1, C_ESPUMA);
      }
      int cupR = max(3, (int)round(4.4f * effScale));
      if (cupL_Z >= -0.05f) {
        gfx->fillRoundRect(cupL_X - cupR, cupL_Y - cupR - 1, cupR * 2, cupR * 2 + 2, 2, hatItem.corContorno);
        gfx->fillRoundRect(cupL_X - cupR + 1, cupL_Y - cupR, cupR * 2 - 2, cupR * 2, 2, hatItem.corSec);
        gfx->drawFastVLine(cupL_X - cupR + 2, cupL_Y - cupR + 1, max(2, cupR), C_ESPUMA);
        gfx->fillCircle(cupL_X, cupL_Y, max(1, cupR / 2), hatItem.corBase);
      }
      if (cupR_Z >= -0.05f) {
        gfx->fillRoundRect(cupR_X - cupR, cupR_Y - cupR - 1, cupR * 2, cupR * 2 + 2, 2, hatItem.corContorno);
        gfx->fillRoundRect(cupR_X - cupR + 1, cupR_Y - cupR, cupR * 2 - 2, cupR * 2, 2, hatItem.corSec);
        gfx->drawFastVLine(cupR_X - cupR + 2, cupR_Y - cupR + 1, max(2, cupR), C_ESPUMA);
        gfx->fillCircle(cupR_X, cupR_Y, max(1, cupR / 2), hatItem.corBase);
      }
    } else { // Coroa, Boina, Gorro c/ Orelhinhas e Chapéu Morango/Flor no topo da cabeça
      int topExtraY = (especiePet == 4) ? -max(6, (int)round(6.0f * effScale)) : ((especiePet == 1) ? 1 : -1);
      if (hatItem.silhueta == SIL_2) {
        topExtraY -= max(1, (int)round(1.0f * effScale));
      }
      int hx = cx + (int)round(0.20f * sinY * rx);
      int hy = bodyCy - ry + topExtraY;
      desenharChapeuParam(hx, hy, hatScale, hatItem);
    }
  }

  // --- EFEITOS AMBIENTAIS DAS 4 PERSONALIDADES ---
  if (emCenaViva && comerExpr == 0 && !ehDormindo && !emBanho && !emCafune && !choque && pers >= 0) {
    int topHeadY = bodyCy - ry - 6;
    if (pers == 1 && dancandoIdol) {
      // IDOL: notinhas musicais e estrelinhas subindo ao redor durante a dança
      for (int i = 0; i < 2; i++) {
        float ph = fmod(tempoAnim * 0.85f + i * 0.5f, 1.0f);
        int nx = cx + ((i == 0) ? -rx - 9 : rx + 5) + (int)round(sin(tempoAnim * 4.0f + i * 2.1f) * 3.0f);
        int ny = bodyCy - (int)(ph * 28.0f);
        desenharNotinhaMusical(nx, ny, (i == 0) ? C_ROSA_CHQ : C_AMARELO_LUZ);
      }
      if (((int)(tempoAnim * 5.0f)) % 2 == 0) {
        desenharBrilhoEstrela4P(cx - rx - 5, topHeadY + 4, 3, C_AMARELO_LUZ);
        desenharBrilhoEstrela4P(cx + rx + 6, topHeadY - 2, 2, C_ROSA_DOCE);
      } else {
        desenharBrilhoEstrela4P(cx - rx - 3, topHeadY - 3, 2, C_ESPUMA);
        desenharBrilhoEstrela4P(cx + rx + 8, topHeadY + 5, 3, C_AMARELO_LUZ);
      }
    } else if (pers == 2 && !andando) {
      // REBELDE: símbolo '#' vermelho de irritação ocasional no canto da cabeça
      if (((int)(tempoAnim * 0.9f)) % 4 == 0) {
        desenharVeiaIrritacao(cx + rx + 4, topHeadY + 3, C_VERMELHO_TEL);
      }
    } else if (pers == 3 && !andando) {
      // MIMADO: mini bolhinha 'z' ou gotinha de preguiça ocasional + sinal de sono frequente
      int cicloM = ((int)(tempoAnim * 0.8f)) % 5;
      if (cicloM == 2) {
        float phZ = fmod(tempoAnim * 1.1f, 1.0f);
        int zx = cx + rx + 2;
        int zy = topHeadY + 4 - (int)(phZ * 10.0f);
        gfx->setTextColor(C_LILAS);
        gfx->setTextSize(1);
        gfx->setCursor(zx, zy);
        gfx->print("z");
      } else if (cicloM == 4) {
        int gx = cx - rx - 3;
        int gy = topHeadY + 8 + (int)(fmod(tempoAnim * 1.4f, 1.0f) * 4.0f);
        gfx->fillCircle(gx, gy, 2, C_AGUA_RASA);
        gfx->drawPixel(gx, gy - 2, C_ESPUMA);
      }
      if (querendoDormir) {
        desenharSinalSonoPet(cx, topHeadY);
      }
    } else if (pers == 0 && !andando) {
      // NATUREBA: folhinhas/pétalas pastel e mini borboleta ocasional
      for (int p = 0; p < 2; p++) {
        float ph = fmod(tempoAnim * 0.55f + p * 0.5f, 1.0f);
        int lx = cx + ((p == 0) ? -rx - 6 : rx + 4) + (int)round(sin(tempoAnim * 2.4f + p * 2.0f) * 4.0f);
        int ly = topHeadY + (int)(ph * 26.0f);
        gfx->fillEllipse(lx, ly, 2, 1, (p == 0) ? C_GRAMA_LUZ : C_ROSA_DOCE);
      }
      if (((int)(tempoAnim * 0.35f)) % 3 != 2) {
        int bx = cx + (int)round(sin(tempoAnim * 1.9f) * (rx + 10));
        int by = topHeadY + 2 + (int)round(cos(tempoAnim * 3.1f) * 6.0f);
        desenharMiniBorboleta(bx, by, tempoAnim * 14.0f, C_AMARELO_LUZ, C_ROSA_CHQ);
      }
    }
  }
}

void desenharPetComEvolucao(int posX, int posY, int escala, bool piscando) {
  int cx = posX + 8 * escala;
  int groundY = posY + 15 * escala;
  float sc = (escala <= 2) ? 0.65f : ((escala == 3) ? 0.85f : 1.05f);
  desenharPet25D(cx, groundY, sc, 0.0f, animBounce, false, piscando, false, false, C_UI_BORDA);
}


uint16_t obterCorBercoY(int y) {
  uint16_t cLavanda = 0xD61E;
  uint16_t cCremeMenta = blendColor565(C_CREME, C_MENTA_2, 0.42f);
  if (y < 80) return lerpColor565(cLavanda, C_ROSA_DOCE, (float)y / 79.0f);
  if (y < 160) return lerpColor565(C_ROSA_DOCE, cCremeMenta, (float)(y - 80) / 79.0f);
  return lerpColor565(cCremeMenta, C_UI_FUNDO, (float)(y - 160) / 79.0f);
}

void desenharEstrelaCruzFofa(int cx, int cy, int raio, uint16_t corCentro, uint16_t corBraco) {
  gfx->drawPixel(cx, cy, corCentro);
  for (int k = 1; k <= raio; k++) {
    uint16_t c = (k == 1) ? corCentro : corBraco;
    gfx->drawPixel(cx - k, cy, c);
    gfx->drawPixel(cx + k, cy, c);
    gfx->drawPixel(cx, cy - k, c);
    gfx->drawPixel(cx, cy + k, c);
  }
  if (raio >= 3) {
    gfx->drawPixel(cx - 1, cy - 1, corBraco);
    gfx->drawPixel(cx + 1, cy - 1, corBraco);
    gfx->drawPixel(cx - 1, cy + 1, corBraco);
    gfx->drawPixel(cx + 1, cy + 1, corBraco);
  }
}

void desenharCoracaoMini(int cx, int cy, uint16_t corFill, uint16_t corOut) {
  // Mini coração pixel-art 7x6 centrado em (cx, cy)
  static const int8_t ptsFill[][2] = {
    {-2,-2}, {-1,-2}, {1,-2}, {2,-2},
    {-2,-1}, {-1,-1}, {0,-1}, {1,-1}, {2,-1},
    {-1,0},  {0,0},   {1,0},
    {0,1}
  };
  static const int8_t ptsOut[][2] = {
    {-2,-3}, {-1,-3}, {1,-3}, {2,-3},
    {-3,-2}, {0,-2},  {3,-2},
    {-3,-1}, {3,-1},
    {-2,0},  {2,0},
    {-1,1},  {1,1},
    {0,2}
  };
  for (int i = 0; i < 14; i++) {
    gfx->drawPixel(cx + ptsOut[i][0], cy + ptsOut[i][1], corOut);
  }
  for (int i = 0; i < 13; i++) {
    gfx->drawPixel(cx + ptsFill[i][0], cy + ptsFill[i][1], corFill);
  }
  gfx->drawPixel(cx - 2, cy - 2, C_ESPUMA);
}

void desenharLacoFofo(int cx, int cy, uint16_t corBase, uint16_t corLuz, uint16_t corSombra, uint16_t corBorda, int esc) {
  static const uint8_t LACO_SPRITE[13][17] = {
    {0,1,1,1,0,0,0,0,0,0,0,0,0,1,1,1,0},
    {1,2,3,3,1,1,0,1,1,1,0,1,1,3,3,2,1},
    {1,2,3,2,2,4,1,2,3,2,1,4,2,2,3,2,1},
    {1,2,2,4,4,2,1,2,2,2,1,2,4,4,2,2,1},
    {1,2,2,2,4,4,1,4,2,4,1,4,4,2,2,2,1},
    {1,4,2,2,2,4,1,1,1,1,1,4,2,2,2,4,1},
    {0,1,1,4,4,1,2,2,1,2,2,1,4,4,1,1,0},
    {0,0,0,1,1,2,2,4,1,4,2,2,1,1,0,0,0},
    {0,0,0,1,2,3,2,1,0,1,2,3,2,1,0,0,0},
    {0,0,1,2,3,2,4,1,0,1,4,2,3,2,1,0,0},
    {0,1,2,2,4,1,0,0,0,0,0,1,4,2,2,1,0},
    {0,1,2,1,2,1,0,0,0,0,0,1,2,1,2,1,0},
    {0,0,1,0,1,0,0,0,0,0,0,0,1,0,1,0,0}
  };
  int x0 = cx - 8 * esc;
  int y0 = cy - 4 * esc;
  for (int l = 0; l < 13; l++) {
    for (int c = 0; c < 17; c++) {
      uint8_t v = LACO_SPRITE[l][c];
      if (v == 0) continue;
      uint16_t cor = (v == 1) ? corBorda : ((v == 2) ? corBase : ((v == 3) ? corLuz : corSombra));
      if (esc <= 1) {
        gfx->drawPixel(x0 + c, y0 + l, cor);
      } else {
        for (int dy = 0; dy < esc; dy++) {
          gfx->drawFastHLine(x0 + c * esc, y0 + l * esc + dy, esc, cor);
        }
      }
    }
  }
}

void desenharFundoBercoPerolado() {
  for (int y = 0; y < 240; y++) {
    gfx->drawFastHLine(0, y, 240, obterCorBercoY(y));
  }

  // Brilhos cintilantes e estrelinhas '+' no fundo
  for (int i = 0; i < 8; i++) {
    int bx = 34 + ((i * 27) % 174);
    int by = 40 + ((i * 31) % 146) + (int)round(sin(tempoAnim * 2.1f + i * 1.3f) * 4.0f);
    float fase = sin(tempoAnim * 3.4f + i * 1.1f);
    if (fase > 0.25f) {
      desenharEstrelaCruzFofa(bx, by, (i % 2 == 0) ? 2 : 1, C_ESPUMA, (i % 3 == 0) ? C_AMARELO_LUZ : C_ESPUMA);
    } else if (fase > -0.45f) {
      uint16_t cPerola = (i % 3 == 0) ? C_MENTA_2 : ((i % 3 == 1) ? C_NUVEM_AZUL : C_CREME);
      gfx->drawPixel(bx, by, C_ESPUMA);
      gfx->drawPixel(bx + 1, by, cPerola);
    }
  }

  // Fita fina rosa/lavanda rente ao topo com pontinhos de costura
  uint16_t cFitaTopo = blendColor565(C_LILAS, C_ROSA_DOCE, 0.50f);
  uint16_t cCostura = blendColor565(C_ROSA_CHQ, C_ESPUMA, 0.55f);
  uint16_t cRendaContorno = blendColor565(C_LILAS, C_ESPUMA, 0.42f);
  for (int y = 0; y < 14; y++) {
    gfx->drawFastHLine(32, y, 176, cFitaTopo);
  }
  for (int sx = 38; sx <= 198; sx += 4) {
    gfx->drawFastHLine(sx, 11, 2, cCostura);
  }
  gfx->drawFastHLine(32, 13, 176, cRendaContorno);

  // Barrado delicado de renda branca/creme em ondinhas menores com eyelets e picot
  for (int sx = 42; sx <= 198; sx += 12) {
    for (int dy = 0; dy <= 7; dy++) {
      int hw = (dy < 2) ? 6 : ((dy < 4) ? 5 : ((dy < 6) ? 4 : 2));
      int y = 14 + dy;
      gfx->drawFastHLine(sx - hw, y, hw * 2 + 1, (dy % 2 == 0) ? C_ESPUMA : C_CREME);
      gfx->drawPixel(sx - hw, y, cRendaContorno);
      gfx->drawPixel(sx + hw, y, cRendaContorno);
      if (dy >= 6) gfx->drawFastHLine(sx - hw + 1, y, hw * 2 - 1, cRendaContorno);
    }
    gfx->drawFastHLine(sx - 2, 21, 5, cRendaContorno);
    // Eyelet de 1-2px da cor do céu no centro da ondinha
    uint16_t cCeu = obterCorBercoY(18);
    gfx->drawPixel(sx, 17, cCeu);
    gfx->drawPixel(sx, 18, cCeu);
    // Mini pontinhos soltos de acabamento (picot) na borda inferior
    gfx->drawPixel(sx, 23, C_ESPUMA);
    gfx->drawPixel(sx - 6, 21, C_ESPUMA);
  }

  // Dois lacinhos em pixel art bem visíveis dentro da tela redonda (x=68 e x=172, y=30)
  desenharLacoFofo(68, 30, C_AGUA_RASA, C_ESPUMA, C_OUTLINE_MAR, blendColor565(C_OUTLINE_MAR, C_ROSA_CHQ, 0.35f), 1);
  desenharLacoFofo(172, 30, C_ROSA_CHQ, C_UI_DESTAQUE, C_OUTLINE_ROSA, C_OUTLINE_ROSA, 1);
}

void desenharBercoTras(int cx, int cy) {
  // Sombra dithered no chão
  desenharSombraDither3D(cx, cy + 20, 52, 10, C_UI_BORDA);

  // Saia contínua de babados de renda branca/menta ao redor da base
  uint16_t cBordaSuave = blendColor565(C_OUTLINE_ROSA, C_ESPUMA, 0.55f);
  for (int i = -6; i <= 6; i++) {
    int sx = cx + i * 7;
    int sy = cy + 9 + (abs(i) / 3);
    uint16_t cRenda = (i % 2 == 0) ? C_ESPUMA : C_MENTA_2;
    gfx->fillCircle(sx, sy, 6, cBordaSuave);
    gfx->fillCircle(sx, sy - 1, 5, cRenda);
    gfx->drawPixel(sx, sy + 2, obterCorBercoY(sy + 2));
  }

  // Encosto acolchoado em gomos fofos (pêssego, rosa bebê e creme)
  uint16_t cContornoFofo = blendColor565(C_OUTLINE_ROSA, C_ROSA_DOCE, 0.38f);
  static const int8_t gomoX[5] = {-28, -15, 0, 15, 28};
  static const int8_t gomoY[5] = {  1,  -5, -8, -5,  1};
  static const uint8_t gomoR[5] = { 12,  14, 15, 14, 12};
  for (int g = 0; g < 5; g++) {
    int gx = cx + gomoX[g], gy = cy + gomoY[g], r = gomoR[g];
    gfx->fillCircle(gx, gy, r, cContornoFofo);
    gfx->fillCircle(gx, gy + 1, r - 2, (g % 2 == 0) ? C_ROSA_DOCE : C_PESSEGO);
    gfx->fillCircle(gx + 1, gy - 2, r - 5, C_UI_DESTAQUE);
    gfx->fillCircle(gx + 2, gy - 4, max(2, r - 9), C_CREME);
  }

  // Base traseira acolchoada + cavidade escurinha/macia onde o ovo encaixa
  gfx->fillEllipse(cx, cy + 3, 44, 14, cContornoFofo);
  gfx->fillEllipse(cx, cy + 3, 42, 12, C_PESSEGO);
  gfx->fillEllipse(cx, cy + 4, 30, 8, blendColor565(C_OUTLINE_ROSA, C_PESSEGO, 0.35f));
  gfx->fillEllipse(cx, cy + 5, 25, 6, blendColor565(C_OUTLINE_ROSA, C_ROSA_CHQ, 0.45f));
}

void desenharBercoFrente(int cx, int cy) {
  // Cobre suavemente os últimos 5-6px da base do ovo para aninhá-lo dentro da almofada
  uint16_t cContornoFofo = blendColor565(C_OUTLINE_ROSA, C_ROSA_DOCE, 0.32f);
  uint16_t cRendaSuave = blendColor565(C_LILAS, C_ESPUMA, 0.45f);

  // Lábio frontal acolchoado
  gfx->fillEllipse(cx, cy + 7, 37, 7, cContornoFofo);
  gfx->fillEllipse(cx, cy + 7, 35, 5, C_PESSEGO);
  gfx->fillEllipse(cx, cy + 6, 27, 3, C_UI_DESTAQUE);
  gfx->drawFastHLine(cx - 14, cy + 4, 28, C_CREME);

  // Friso delicado de renda frontal
  for (int sx = cx - 30; sx <= cx + 30; sx += 10) {
    gfx->fillCircle(sx, cy + 12, 5, cRendaSuave);
    gfx->fillCircle(sx, cy + 11, 4, C_ESPUMA);
    gfx->drawPixel(sx, cy + 12, C_ROSA_DOCE);
  }

  // Novo laço fofo em pixel art bem no centro do berço
  desenharLacoFofo(cx, cy + 11, C_ROSA_CHQ, C_UI_DESTAQUE, C_OUTLINE_ROSA, C_OUTLINE_ROSA, 1);
}

void desenharEmblemaPatinhaOvo(int px, int py) {
  // Contorno branco em pixel-art
  gfx->fillEllipse(px, py + 3, 7, 5, C_ESPUMA);
  gfx->fillCircle(px - 7, py - 2, 3, C_ESPUMA);
  gfx->fillCircle(px - 3, py - 6, 3, C_ESPUMA);
  gfx->fillCircle(px + 3, py - 6, 3, C_ESPUMA);
  gfx->fillCircle(px + 7, py - 2, 3, C_ESPUMA);

  // Preenchimento rosa choque
  gfx->fillEllipse(px, py + 3, 5, 3, C_ROSA_CHQ);
  gfx->fillCircle(px - 7, py - 2, 2, C_ROSA_CHQ);
  gfx->fillCircle(px - 3, py - 6, 2, C_ROSA_CHQ);
  gfx->fillCircle(px + 3, py - 6, 2, C_ROSA_CHQ);
  gfx->fillCircle(px + 7, py - 2, 2, C_ROSA_CHQ);
  gfx->drawPixel(px - 2, py + 2, C_UI_DESTAQUE);
  gfx->drawPixel(px - 1, py + 2, C_ESPUMA);
}

void desenharEmblemaCoracaoOvo(int px, int py) {
  gfx->fillCircle(px - 3, py - 2, 4, C_ESPUMA);
  gfx->fillCircle(px + 3, py - 2, 4, C_ESPUMA);
  gfx->fillTriangle(px - 7, py - 1, px + 7, py - 1, px, py + 7, C_ESPUMA);
  gfx->fillCircle(px - 3, py - 2, 3, C_ROSA_CHQ);
  gfx->fillCircle(px + 3, py - 2, 3, C_ROSA_CHQ);
  gfx->fillTriangle(px - 5, py - 1, px + 5, py - 1, px, py + 5, C_ROSA_CHQ);
  gfx->fillCircle(px - 1, py - 1, 2, C_AMARELO_LUZ);
  gfx->drawPixel(px - 2, py - 3, C_ESPUMA);
}

void desenharEmblemaEstrelaOvo(int px, int py) {
  // Estrela dourada com contorno branco em pixel art
  gfx->fillTriangle(px, py - 8, px - 7, py + 5, px + 7, py + 5, C_ESPUMA);
  gfx->fillTriangle(px, py + 8, px - 7, py - 4, px + 7, py - 4, C_ESPUMA);
  gfx->fillTriangle(px, py - 6, px - 5, py + 4, px + 5, py + 4, C_OURO);
  gfx->fillTriangle(px, py + 6, px - 5, py - 3, px + 5, py - 3, C_OURO);
  gfx->fillCircle(px, py, 2, C_AMARELO_LUZ);
  gfx->drawPixel(px - 1, py - 1, C_ESPUMA);
}

void desenharEmblemaFolhaOvo(int px, int py) {
  // Folhinha verde viva com bolinha creme e contorno branco
  gfx->fillEllipse(px + 1, py - 1, 7, 5, C_ESPUMA);
  gfx->fillCircle(px - 4, py + 2, 4, C_ESPUMA);
  gfx->fillEllipse(px + 2, py - 1, 5, 3, C_GRAMA_LUZ);
  gfx->drawLine(px - 2, py + 2, px + 4, py - 2, C_VERDE_FOL);
  gfx->fillCircle(px - 4, py + 2, 2, C_CREME_AMARELO);
  gfx->drawPixel(px + 2, py - 2, C_ESPUMA);
}

int ovoHalfWidth(int dy, int ryI, float rxMax) {
  float ny = (float)dy / (float)ryI;
  float baseArc = sqrtf(fmaxf(0.0f, 1.0f - ny * ny));
  float taper = 0.83f + 0.24f * ((ny + 1.0f) * 0.5f);
  return (int)round(rxMax * baseArc * taper * 1.03f);
}

int ovoZigY(int dx) {
  int phase = (dx + 40) % 10;
  return (phase <= 5) ? (-3 + phase) : (7 - phase);
}

uint16_t corPixelOvoCel(int dx, int dy, int hw, int ryI, int esp) {
  uint16_t cBase, cSombra, cSpec;
  if (esp == 1) {
    // Ovo 1 (GATO): base rosa bebê pastel bem clarinho + sombra curva rosa-pêssego suave + brilho branco
    cBase = blendColor565(C_ROSA_DOCE, C_ESPUMA, 0.35f);
    cSombra = blendColor565(C_PESSEGO, C_UI_FUNDO, 0.45f);
    cSpec = C_ESPUMA;
  } else if (esp == 2) {
    // Ovo 2 (AXOLOTE): base lavanda-lilás bem clarinho + sombra curva lilás-azulado suave + brilho branco
    cBase = blendColor565(C_LILAS, C_ESPUMA, 0.38f);
    cSombra = blendColor565(C_LILAS, C_CHUVA_CEU1, 0.46f);
    cSpec = C_ESPUMA;
  } else if (esp == 3) {
    // Ovo 3 (COELHO): base creme-pêssego suave + sombra curva caramelo suave + brilho branco
    cBase = blendColor565(C_CREME, C_PESSEGO, 0.36f);
    cSombra = blendColor565(C_AREIA_SOMBRA, C_PESSEGO, 0.52f);
    cSpec = C_ESPUMA;
  } else if (esp == 4) {
    // Ovo 4 (SAPO): base menta clarinho + sombra curva verde-água suave + brilho branco
    cBase = blendColor565(C_MENTA_2, C_ESPUMA, 0.34f);
    cSombra = blendColor565(C_MENTA_1, C_AGUA_RASA, 0.38f);
    cSpec = C_ESPUMA;
  } else {
    // Ovo 0 (FOCA): base creme-amarelo manteiga suave + sombra curva caramelo-dourado claro + brilho branco-creme
    cBase = blendColor565(C_CREME, C_CREME_AMARELO, 0.48f);
    cSombra = blendColor565(C_AREIA, C_PESSEGO, 0.52f);
    cSpec = blendColor565(C_ESPUMA, C_CREME, 0.25f);
  }

  // Brilho especular nítido em pixel art (oval + gotinha no canto superior direito)
  float rxS = ((float)(dx - 8) + (float)(dy + 13) * 0.22f) / 3.8f;
  float ryS = ((float)(dy + 13) - (float)(dx - 8) * 0.22f) / 6.2f;
  if ((rxS * rxS + ryS * ryS) <= 1.0f) return cSpec;
  if (dx >= 9 && dx <= 11 && dy >= -4 && dy <= -2 && !((dx == 11) && (dy == -4))) return cSpec;

  // Sombra lateral cel-shading em formato de meia-lua curva nítida (esquerda e curvando pela base)
  float lx = (float)(dx - 6) / fmaxf(4.0f, (float)hw * 0.94f);
  float ly = (float)(dy + 6) / ((float)ryI * 0.93f);
  if ((lx * lx + ly * ly) >= 0.96f) {
    return cSombra;
  }
  return cBase;
}

void desenharTexturaCelOvo(int cx, int cy, int esp, int modoParte) {
  // Micro cruzinhas '+' e coraçõezinhos bem clarinhos (modoParte: 0=tudo, 1=topo, 2=baixo)
  uint16_t cCruz = C_ESPUMA;
  uint16_t cCor = (esp == 2) ? C_CEU_PASTEL_3 : ((esp == 1) ? C_CREME : blendColor565(C_AMARELO_LUZ, C_CREME, 0.55f));
  if (modoParte != 2) {
    // Micro cruz '+' topo esquerdo
    int x1 = cx - 10, y1 = cy - 15;
    gfx->drawPixel(x1, y1, C_ESPUMA);
    gfx->drawPixel(x1 - 1, y1, cCruz); gfx->drawPixel(x1 + 1, y1, cCruz);
    gfx->drawPixel(x1, y1 - 1, cCruz); gfx->drawPixel(x1, y1 + 1, cCruz);
    // Micro coração bem clarinho no topo direito
    int x2 = cx + 11, y2 = cy - 22;
    gfx->drawPixel(x2 - 1, y2 - 1, cCor); gfx->drawPixel(x2 + 1, y2 - 1, cCor);
    gfx->drawPixel(x2 - 1, y2, cCor); gfx->drawPixel(x2, y2, cCor); gfx->drawPixel(x2 + 1, y2, cCor);
    gfx->drawPixel(x2, y2 + 1, cCor);
  }
  if (modoParte != 1) {
    // Micro cruz '+' direita inferior
    int x3 = cx + 13, y3 = cy + 7;
    gfx->drawPixel(x3, y3, C_ESPUMA);
    gfx->drawPixel(x3 - 1, y3, cCruz); gfx->drawPixel(x3 + 1, y3, cCruz);
    gfx->drawPixel(x3, y3 - 1, cCruz); gfx->drawPixel(x3, y3 + 1, cCruz);
    // Micro coração clarinho à esquerda inferior
    int x4 = cx - 12, y4 = cy + 9;
    gfx->drawPixel(x4 - 1, y4 - 1, cCor); gfx->drawPixel(x4 + 1, y4 - 1, cCor);
    gfx->drawPixel(x4 - 1, y4, cCor); gfx->drawPixel(x4, y4, cCor); gfx->drawPixel(x4 + 1, y4, cCor);
    gfx->drawPixel(x4, y4 + 1, cCor);
  }
}

void desenharLacoOvo(int cx, int cy, int esp) {
  if (esp == 1) {
    desenharLacoFofo(cx, cy, C_ESPUMA, C_CREME, C_MENTA_2, C_MENTA_1, 1);
  } else if (esp == 2 || esp == 3) {
    desenharLacoFofo(cx, cy, C_ROSA_CHQ, C_UI_DESTAQUE, C_OUTLINE_ROSA, C_OUTLINE_ROSA, 1);
  } else if (esp == 4) {
    desenharLacoFofo(cx, cy, C_AMARELO_LUZ, C_ESPUMA, C_OURO, C_OUTLINE_ROSA, 1);
  } else {
    desenharLacoFofo(cx, cy, C_AGUA_RASA, C_ESPUMA, C_OUTLINE_MAR, C_ROSA_CHQ, 1);
  }
}

void desenharEmblemaOvo(int cx, int cy, int esp) {
  if (esp == 1 || esp == 3) {
    desenharEmblemaCoracaoOvo(cx, cy);
  } else if (esp == 2) {
    desenharEmblemaEstrelaOvo(cx, cy);
  } else if (esp == 4) {
    desenharEmblemaFolhaOvo(cx, cy);
  } else {
    desenharEmblemaPatinhaOvo(cx, cy);
  }
}

void desenharOvoMagico(int cx, int cy, int offsetPx, int crackNivel, float glowPulse, int esp) {
  const int ryI = 32;
  const float rxMax = 24.0f;
  uint16_t cRoxoAmeixa = 0x8171;
  int ocx = cx + offsetPx;

  for (int dy = -ryI; dy <= ryI; dy++) {
    int hw = ovoHalfWidth(dy, ryI, rxMax);
    int y = cy + dy;
    if (y < 24 || y > 232) continue;

    if (dy <= -ryI + 1 || dy >= ryI - 1) {
      gfx->drawFastHLine(ocx - hw - 1, y, (hw + 1) * 2 + 1, cRoxoAmeixa);
      continue;
    }

    gfx->drawPixel(ocx - hw - 1, y, cRoxoAmeixa);
    gfx->drawPixel(ocx - hw, y, cRoxoAmeixa);
    for (int dx = -hw + 1; dx <= hw - 1; dx++) {
      gfx->drawPixel(ocx + dx, y, corPixelOvoCel(dx, dy, hw, ryI, esp));
    }
    gfx->drawPixel(ocx + hw, y, cRoxoAmeixa);
    gfx->drawPixel(ocx + hw + 1, y, cRoxoAmeixa);
  }

  // Micro texturas cel-shading + emblema temático central + laço na base
  desenharTexturaCelOvo(ocx, cy, esp, 0);
  desenharEmblemaOvo(ocx, cy - 3, esp);
  desenharLacoOvo(ocx, cy + 20, esp);

  // Rachaduras em zigue-zague + raios na Fase 2
  if (crackNivel >= 1) {
    static const int8_t zigX[6] = {-21, -11, -3, 4, 13, 21};
    static const int8_t zigY[6] = { -2,   4, -4, 3, -3,  2};
    int sIni = (crackNivel == 1) ? 1 : 0;
    int sFim = (crackNivel == 1) ? 4 : 5;
    for (int s = sIni; s < sFim; s++) {
      int x1 = ocx + zigX[s], y1 = cy + zigY[s];
      int x2 = ocx + zigX[s + 1], y2 = cy + zigY[s + 1];
      gfx->drawLine(x1, y1 - 1, x2, y2 - 1, C_AMARELO_LUZ);
      gfx->drawLine(x1, y1 + 1, x2, y2 + 1, cRoxoAmeixa);
      gfx->drawLine(x1, y1, x2, y2, C_ESPUMA);
    }

    int rLuz = (glowPulse > 0.5f) ? 3 : 2;
    gfx->fillCircle(ocx, cy - 1, rLuz + 1, C_AMARELO_LUZ);
    gfx->fillCircle(ocx, cy - 1, rLuz - 1, C_ESPUMA);

    if (crackNivel >= 2) {
      static const float angRaios[5] = {-2.55f, -1.95f, -0.55f, 0.42f, 2.35f};
      for (int r = 0; r < 5; r++) {
        float ang = angRaios[r];
        int rx0 = ocx + (r - 2) * 5;
        int ry0 = cy - 1;
        int len = 18 + (int)round(glowPulse * 14.0f);
        int rx1 = rx0 + (int)round(cos(ang) * len);
        int ry1 = ry0 + (int)round(sin(ang) * len);
        uint16_t cRaio = (r % 2 == 0) ? C_ESPUMA : blendColor565(C_AMARELO_LUZ, C_ESPUMA, 0.35f);
        gfx->drawLine(rx0, ry0, rx1, ry1, cRaio);
      }
    }
  }
}

void desenharCascaBaixo(int cx, int cy, int esp) {
  const int ryI = 32;
  const float rxMax = 24.0f;
  uint16_t cRoxoAmeixa = 0x8171;

  for (int dy = -4; dy <= ryI; dy++) {
    int hw = ovoHalfWidth(dy, ryI, rxMax);
    int y = cy + dy;
    if (y < 24 || y > 232) continue;

    for (int dx = -hw - 1; dx <= hw + 1; dx++) {
      int zy = ovoZigY(dx);
      if (dy < zy) continue;
      if (abs(dx) >= hw || dy >= ryI - 1 || dy == zy) {
        gfx->drawPixel(cx + dx, y, cRoxoAmeixa);
      } else if (dy == zy + 1) {
        gfx->drawPixel(cx + dx, y, C_ESPUMA);
      } else {
        gfx->drawPixel(cx + dx, y, corPixelOvoCel(dx, dy, hw, ryI, esp));
      }
    }
  }

  desenharTexturaCelOvo(cx, cy, esp, 2);
  desenharLacoOvo(cx, cy + 20, esp);
}

void desenharCascaCima(int cx, int cy, int esp, int dxFly, int dyFly, float tiltF) {
  const int ryI = 32;
  const float rxMax = 24.0f;
  uint16_t cRoxoAmeixa = 0x8171;

  for (int dy = -ryI; dy <= 3; dy++) {
    int hw = ovoHalfWidth(dy, ryI, rxMax);
    float ny = (float)dy / (float)ryI;
    int rcx = cx + dxFly + (int)round(-ny * tiltF);
    int y = cy + dy + dyFly;
    if (y < 14 || y > 226) continue;

    for (int dx = -hw - 1; dx <= hw + 1; dx++) {
      int zy = ovoZigY(dx);
      if (dy > zy) continue;
      int px = rcx + dx;
      // Desaparece suavemente ao sair da borda circular da tela
      int ddx = px - 120, ddy = y - 120;
      if (ddx * ddx + ddy * ddy > 116 * 116) continue;
      if (abs(dx) >= hw || dy <= -ryI + 1 || dy == zy) {
        gfx->drawPixel(px, y, cRoxoAmeixa);
      } else if (dy == zy - 1) {
        gfx->drawPixel(px, y, C_CREME);
      } else {
        gfx->drawPixel(px, y, corPixelOvoCel(dx, dy, hw, ryI, esp));
      }
    }
  }

  int shiftMidX = cx + dxFly + (int)round(0.45f * tiltF);
  int shiftMidY = cy + dyFly;
  if (shiftMidY > 28 && shiftMidY < 200) {
    desenharTexturaCelOvo(shiftMidX, shiftMidY, esp, 1);
  }
}


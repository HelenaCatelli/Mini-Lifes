#pragma once

// =====================================================================
// ARCADE: SELETOR + MINIGAME 1 (CHUVA DE ESTRELAS) + MINIGAME 2 (PALCO IDOL)
// =====================================================================

void desenharIconeNotaMusical(int cx, int cy, uint16_t corFill, uint16_t corOut, int esc) {
  if (esc <= 1) {
    gfx->fillCircle(cx - 2, cy + 3, 4, corOut);
    gfx->fillCircle(cx - 2, cy + 3, 3, corFill);
    gfx->drawPixel(cx - 3, cy + 2, C_ESPUMA);
    gfx->fillRect(cx + 1, cy - 6, 3, 10, corOut);
    gfx->fillRect(cx + 2, cy - 5, 1, 8, corFill);
    gfx->fillRect(cx + 2, cy - 6, 5, 3, corOut);
    gfx->fillRect(cx + 3, cy - 5, 3, 1, corFill);
    gfx->fillRect(cx + 4, cy - 4, 3, 3, corOut);
    gfx->drawPixel(cx + 5, cy - 3, corFill);
  } else {
    gfx->fillCircle(cx - 5, cy + 6, 7, corOut);
    gfx->fillCircle(cx - 5, cy + 6, 5, corFill);
    gfx->fillCircle(cx - 7, cy + 4, 1, C_ESPUMA);

    gfx->fillRect(cx, cy - 11, 4, 18, corOut);
    gfx->fillRect(cx + 1, cy - 10, 2, 16, corFill);

    gfx->fillTriangle(cx + 2, cy - 11, cx + 11, cy - 6, cx + 2, cy - 4, corOut);
    gfx->fillTriangle(cx + 3, cy - 9, cx + 9, cy - 6, cx + 3, cy - 5, corFill);
    gfx->fillCircle(cx + 9, cy - 3, 2, corOut);
    gfx->drawPixel(cx + 9, cy - 3, corFill);
  }
}

void desenharCoracaoRitmo(int cx, int cy, uint16_t corFill, uint16_t corOut) {
  gfx->fillCircle(cx - 3, cy - 2, 4, corOut);
  gfx->fillCircle(cx + 3, cy - 2, 4, corOut);
  gfx->fillTriangle(cx - 7, cy - 1, cx + 7, cy - 1, cx, cy + 7, corOut);

  gfx->fillCircle(cx - 3, cy - 2, 3, corFill);
  gfx->fillCircle(cx + 3, cy - 2, 3, corFill);
  gfx->fillTriangle(cx - 5, cy - 1, cx + 5, cy - 1, cx, cy + 5, corFill);
  gfx->drawPixel(cx - 4, cy - 3, C_ESPUMA);
  gfx->drawPixel(cx - 3, cy - 3, C_ESPUMA);
}

// ---------------------------------------------------------------------
// INICIALIZACAO DOS MODOS DO ARCADE
// ---------------------------------------------------------------------

void iniciarMinigame() {
  arcadeModo = 0;
  arcadeCursor = 0;
  minigameFinalizado = false;
  petEscalaExtra = 1.0f;
  dancaPose = 0;
  palcoPose = 0;
  dancaPoseTimer = 0.0f;
  cenaAtual = CENA_MINIGAME;
}

int sortearTipoObjetoMini() {
  int r = random(0, 100);
  if (r < 45) return 0; // Morango/Doce (+5 pts)
  if (r < 75) return 1; // Estrela Brilhante (+10 pts)
  return 2;             // Nuvem Roxa de Chuva/Raio (-5 pts)
}

void resetarObjetoMini(int idx, int yInicial) {
  objetosChuva[idx].x = (float)random(48, 193);
  objetosChuva[idx].y = (float)yInicial;
  objetosChuva[idx].velY = 2.4f + (random(0, 14) * 0.1f);
  objetosChuva[idx].tipo = sortearTipoObjetoMini();
}

void iniciarChuvaDeEstrelas() {
  arcadeModo = 1;
  petEscalaExtra = 1.0f;
  dancaPose = 0;
  palcoPose = 0;
  dancaPoseTimer = 0.0f;
  petMiniX = 120;
  petMiniDir = 1;
  petMiniYaw = 0.85f;
  pontosMini = 0;
  tempoRestanteMini = 25;
  minigameInicioMs = millis();
  minigameFinalizado = false;
  moedasGanhasMini = 0;
  animDanoMini = 0;
  animPontoMini = 0;
  ultimoPontoMini = 0;
  for (int i = 0; i < 4; i++) {
    resetarObjetoMini(i, 24 - (i * 42));
  }
  cenaAtual = CENA_MINIGAME;
}

void iniciarPalcoIdol() {
  arcadeModo = 2;
  petEscalaExtra = 1.0f;
  dancaPose = 0;
  palcoPose = 0;
  dancaPoseTimer = 0.0f;
  passoCoreo = 0;
  petMiniX = 120;
  petMiniYaw = 0.0f;
  pontosMini = 0;
  tempoRestanteMini = 32;
  minigameInicioMs = millis();
  minigameFinalizado = false;
  moedasGanhasMini = 0;
  animDanoMini = 0;
  animPontoMini = 0;
  ultimoPontoMini = 0;

  comboRitmo = 0;
  maxComboRitmo = 0;
  velRitmo = 86.0f;
  ritSpawnTimer = 0.25f;
  ritPatternIdx = 0;
  alvoFlashTimer = 0;
  alvoFlashCor = C_AMARELO_LUZ;
  feedbackRitmoTimer = 0;
  feedbackRitmoTexto = "";
  dancaRitmoTimer = 0;
  dancaRitmoNivel = 0;
  dancaLado = 1;

  for (int i = 0; i < 6; i++) {
    notasRitmo[i].ativa = false;
    notasRitmo[i].x = 220.0f;
    notasRitmo[i].tipo = 0;
    notasRitmo[i].acertou = false;
  }
  for (int i = 0; i < 8; i++) {
    ritPartVida[i] = 0;
  }
  for (int i = 0; i < 24; i++) {
    confAtivo[i] = false;
    confY[i] = -20.0f;
  }
  cenaAtual = CENA_MINIGAME;
}

void coletarPremioMinigame() {
  petEscalaExtra = 1.0f;
  dancaPose = 0;
  palcoPose = 0;
  dancaPoseTimer = 0.0f;
  moedas += moedasGanhasMini;
  animMoeda = 15;
  ganharXP(40);
  if (arcadeModo == 2 && fome < 4) {
    fome++;
  }
  salvarProgresso();
  iniciarTransicao(TRANS_CENA, CENA_MAPA);
}

// ---------------------------------------------------------------------
// ATUALIZACAO: CHUVA DE ESTRELAS (arcadeModo == 1)
// ---------------------------------------------------------------------

void atualizarChuvaDeEstrelas() {
  if (minigameFinalizado) return;

  unsigned long decorrido = (millis() - minigameInicioMs) / 1000UL;
  int restante = 25 - (int)decorrido;
  if (restante <= 0) {
    tempoRestanteMini = 0;
    minigameFinalizado = true;
    moedasGanhasMini = max(10, pontosMini / 2);
    if (estadoBotaoEstavel) {
      acaoJaExecutadaNoHold = true;
    }
    return;
  }
  tempoRestanteMini = restante;

  if (animDanoMini > 0) animDanoMini--;
  if (animPontoMini > 0) animPontoMini--;

  petMiniX += petMiniDir * 4;
  if (petMiniX <= 45) {
    petMiniX = 45;
    petMiniDir = 1;
  } else if (petMiniX >= 195) {
    petMiniX = 195;
    petMiniDir = -1;
  }
  petMiniYaw += ((petMiniDir * 0.85f) - petMiniYaw) * 0.28f;

  const int petTopoY = 146;
  for (int i = 0; i < 4; i++) {
    objetosChuva[i].y += objetosChuva[i].velY;

    int ox = (int)objetosChuva[i].x;
    int oy = (int)objetosChuva[i].y;

    if (abs(ox - petMiniX) < 22 && oy >= petTopoY + 6 && oy <= petTopoY + 44) {
      if (objetosChuva[i].tipo == 0) {
        pontosMini += 5;
        ultimoPontoMini = 5;
        animPontoMini = 10;
      } else if (objetosChuva[i].tipo == 1) {
        pontosMini += 10;
        ultimoPontoMini = 10;
        animPontoMini = 10;
      } else {
        pontosMini = max(0, pontosMini - 5);
        animDanoMini = 12;
        ultimoPontoMini = -5;
        animPontoMini = 10;
      }
      resetarObjetoMini(i, -12 - random(0, 28));
    } else if (oy > 205) {
      resetarObjetoMini(i, -10 - random(0, 25));
    }
  }
}

// ---------------------------------------------------------------------
// ATUALIZACAO & COREOGRAFIA: PALCO IDOL (arcadeModo == 2)
// ---------------------------------------------------------------------

void emitirParticulaPalco(float x, float y, float vx, float vy, int tipo, uint16_t cor, int vida) {
  for (int i = 0; i < 8; i++) {
    if (ritPartVida[i] <= 0) {
      ritPartX[i] = x;
      ritPartY[i] = y;
      ritPartVx[i] = vx;
      ritPartVy[i] = vy;
      ritPartTipo[i] = tipo;
      ritPartCor[i] = cor;
      ritPartVida[i] = vida;
      return;
    }
  }
}

void dispararCoreografiaAcerto(bool perfeito) {
  if (passoCoreo == 0) {
    // Acerto 1: braço esquerdo alto + piscadinha + nota ♪ esquerda
    palcoPose = 1;
    dancaPoseTimer = 0.42f;
    emitirParticulaPalco(84.0f, 114.0f, -14.0f, -52.0f, 1, perfeito ? C_AMARELO_LUZ : C_AGUA_RASA, 14);
  } else if (passoCoreo == 1) {
    // Acerto 2: braço direito alto + piscadinha + nota ♪ direita
    palcoPose = 2;
    dancaPoseTimer = 0.42f;
    emitirParticulaPalco(156.0f, 114.0f, 14.0f, -52.0f, 1, perfeito ? C_AMARELO_LUZ : C_ROSA_CHQ, 14);
  } else if (passoCoreo == 2) {
    // Acerto 3: pulo alto em V + olhos estrela + estrelinhas das mãozinhas
    palcoPose = 3;
    dancaPoseTimer = 0.46f;
    petMiniYaw = 0.0f;
    emitirParticulaPalco(86.0f, 84.0f, -22.0f, -58.0f, 0, C_AMARELO_LUZ, 15);
    emitirParticulaPalco(154.0f, 84.0f, 22.0f, -58.0f, 0, C_ESPUMA, 15);
    if (perfeito) {
      emitirParticulaPalco(120.0f, 76.0f, 0.0f, -66.0f, 0, C_ROSA_CHQ, 15);
    }
  } else {
    // Acerto 4: giro 360 suave + braços abertos + coraçãozinho rosa
    palcoPose = 4;
    dancaPoseTimer = 0.50f;
    emitirParticulaPalco(120.0f, 94.0f, 0.0f, -46.0f, 2, C_ROSA_CHQ, 18);
    if (perfeito) {
      emitirParticulaPalco(96.0f, 108.0f, -18.0f, -48.0f, 0, C_AMARELO_LUZ, 14);
      emitirParticulaPalco(144.0f, 108.0f, 18.0f, -48.0f, 0, C_AGUA_RASA, 14);
    }
  }
  passoCoreo = (passoCoreo + 1) % 4;
}

void julgarBatidaPalcoIdol() {
  if (minigameFinalizado) return;

  const float targetX = 68.0f;
  int bestIdx = -1;
  float bestDist = 999.0f;

  for (int i = 0; i < 6; i++) {
    if (notasRitmo[i].ativa && !notasRitmo[i].acertou) {
      float d = fabs(notasRitmo[i].x - targetX);
      if (d < bestDist) {
        bestDist = d;
        bestIdx = i;
      }
    }
  }

  if (bestIdx >= 0 && bestDist <= 9.0f) {
    pontosMini += 15;
    comboRitmo++;
    if (comboRitmo > maxComboRitmo) maxComboRitmo = comboRitmo;
    notasRitmo[bestIdx].ativa = false;
    notasRitmo[bestIdx].acertou = true;

    alvoFlashCor = C_AMARELO_LUZ;
    alvoFlashTimer = 10;
    feedbackRitmoTexto = "PERFEITO!";
    feedbackRitmoCor = C_AMARELO_LUZ;
    feedbackRitmoTimer = 10;

    dispararCoreografiaAcerto(true);
  } else if (bestIdx >= 0 && bestDist <= 18.0f) {
    pontosMini += 8;
    comboRitmo++;
    if (comboRitmo > maxComboRitmo) maxComboRitmo = comboRitmo;
    notasRitmo[bestIdx].ativa = false;
    notasRitmo[bestIdx].acertou = true;

    alvoFlashCor = C_AGUA_RASA;
    alvoFlashTimer = 8;
    feedbackRitmoTexto = "BOM!";
    feedbackRitmoCor = C_AGUA_RASA;
    feedbackRitmoTimer = 10;

    dispararCoreografiaAcerto(false);
  } else {
    comboRitmo = 0;
    animDanoMini = 9;
    palcoPose = 5;
    dancaPoseTimer = 0.45f;
    alvoFlashCor = C_ROXO_TELHA;
    alvoFlashTimer = 6;
    feedbackRitmoTexto = "OPS!";
    feedbackRitmoCor = C_ROXO_TELHA;
    feedbackRitmoTimer = 10;
  }
}

void spawnNotaRitmo() {
  // 12 passos rítmicos alternando batidas simples e duplas (~36 notas em 30.2s)
  static const float RITMO_INTERVALOS[12] = {
    1.5f, 1.5f, 0.7f, 1.3f,
    1.5f, 0.7f, 0.7f, 1.6f,
    1.5f, 1.5f, 0.7f, 1.8f
  };
  static const int RITMO_TIPOS[12] = {
    0, 1, 0, 2,
    1, 0, 0, 2,
    1, 2, 1, 2
  };

  for (int i = 0; i < 6; i++) {
    if (!notasRitmo[i].ativa) {
      notasRitmo[i].ativa = true;
      notasRitmo[i].x = 220.0f;
      notasRitmo[i].tipo = RITMO_TIPOS[ritPatternIdx % 12];
      notasRitmo[i].acertou = false;
      break;
    }
  }
  float beatSeg = 0.64f;
  ritSpawnTimer = RITMO_INTERVALOS[ritPatternIdx % 12] * beatSeg;
  ritPatternIdx = (ritPatternIdx + 1) % 12;
}

void atualizarConfetesCombo(float dt) {
  static const uint16_t CORES_CONF[5] = {
    C_ROSA_CHQ, C_AMARELO_LUZ, C_AGUA_RASA, C_MENTA_2, C_ESPUMA
  };
  bool febre = (comboRitmo >= 20 && !minigameFinalizado);

  for (int i = 0; i < 24; i++) {
    if (!confAtivo[i]) {
      if (febre) {
        confAtivo[i] = true;
        confX[i] = (float)random(24, 216);
        confY[i] = (float)(-8 - (i * 5));
        confVelY[i] = 38.0f + (float)random(0, 30);
        confFase[i] = (float)random(0, 628) * 0.01f;
        confCor[i] = CORES_CONF[i % 5];
      }
    } else {
      confY[i] += confVelY[i] * dt;
      if (confY[i] > 186.0f) {
        if (febre) {
          confX[i] = (float)random(24, 216);
          confY[i] = (float)random(-18, 6);
          confVelY[i] = 38.0f + (float)random(0, 30);
          confCor[i] = CORES_CONF[(i + random(0, 5)) % 5];
        } else {
          confAtivo[i] = false;
        }
      }
    }
  }
}

void atualizarPalcoIdol(float dt) {
  if (minigameFinalizado) return;

  unsigned long elapsedMs = millis() - minigameInicioMs;
  int restante = 32 - (int)(elapsedMs / 1000UL);
  if (restante <= 0) {
    tempoRestanteMini = 0;
    minigameFinalizado = true;
    moedasGanhasMini = max(10, pontosMini / 2);
    if (estadoBotaoEstavel) {
      acaoJaExecutadaNoHold = true;
    }
    return;
  }
  tempoRestanteMini = restante;

  float prog = min(1.0f, (float)elapsedMs / 32000.0f);
  velRitmo = 86.0f + (18.0f * prog);

  if (animDanoMini > 0) animDanoMini--;
  if (alvoFlashTimer > 0) alvoFlashTimer--;
  if (feedbackRitmoTimer > 0) feedbackRitmoTimer--;

  // Coreografia sincronizada com o timer da pose
  if (dancaPoseTimer > 0.0f) {
    dancaPoseTimer -= dt;
    if (dancaPoseTimer <= 0.0f) {
      dancaPoseTimer = 0.0f;
      palcoPose = 0;
    } else if (palcoPose == 1) {
      petMiniYaw += (-0.55f - petMiniYaw) * 0.42f;
    } else if (palcoPose == 2) {
      petMiniYaw += (0.55f - petMiniYaw) * 0.42f;
    } else if (palcoPose == 3) {
      petMiniYaw += (0.0f - petMiniYaw) * 0.50f;
    } else if (palcoPose == 4) {
      float p = 1.0f - (dancaPoseTimer / 0.50f);
      petMiniYaw = -sin(p * 6.283185f);
    } else if (palcoPose == 5) {
      petMiniYaw *= 0.70f;
    }
  } else {
    palcoPose = 0;
    petMiniYaw += (sin(tempoAnim * 5.6f) * 0.18f - petMiniYaw) * 0.25f;
  }

  // Atualiza partículas da coreografia (notas, estrelas e corações)
  for (int i = 0; i < 8; i++) {
    if (ritPartVida[i] > 0) {
      ritPartX[i] += ritPartVx[i] * dt;
      ritPartY[i] += ritPartVy[i] * dt;
      ritPartVy[i] += 55.0f * dt;
      ritPartVida[i]--;
    }
  }

  atualizarConfetesCombo(dt);

  // Spawn contínuo de notas em padrão ritmado até ~30.2s
  if (elapsedMs < 30200UL) {
    ritSpawnTimer -= dt;
    if (ritSpawnTimer <= 0.0f) {
      spawnNotaRitmo();
    }
  }

  // Deslize contínuo das notas e checagem de nota perdida (targetX - 20 = 48)
  for (int i = 0; i < 6; i++) {
    if (notasRitmo[i].ativa) {
      notasRitmo[i].x -= velRitmo * dt;
      if (notasRitmo[i].x < 48.0f) {
        notasRitmo[i].ativa = false;
        comboRitmo = 0;
        animDanoMini = 9;
        palcoPose = 5;
        dancaPoseTimer = 0.45f;
        alvoFlashCor = C_ROXO_TELHA;
        alvoFlashTimer = 6;
        feedbackRitmoTexto = "OPS!";
        feedbackRitmoCor = C_ROXO_TELHA;
        feedbackRitmoTimer = 10;
      }
    }
  }
}

void atualizarMinigame(float dt) {
  if (arcadeModo == 1) {
    atualizarChuvaDeEstrelas();
  } else if (arcadeModo == 2) {
    atualizarPalcoIdol(dt);
  }
}

// ---------------------------------------------------------------------
// RENDERIZACAO: SELETOR DO ARCADE (arcadeModo == 0)
// ---------------------------------------------------------------------

void renderizarSeletorArcade() {
  for (int y = 0; y < 240; y++) {
    uint16_t col;
    if (y < 120) {
      col = lerpColor565(0xA33B, C_UI_FUNDO, (float)y / 119.0f);
    } else {
      col = lerpColor565(C_UI_FUNDO, C_PESSEGO, (float)(y - 120) / 119.0f);
    }
    gfx->drawFastHLine(0, y, 240, col);
  }

  for (int i = 0; i < 12; i++) {
    int sx = 30 + ((i * 37) % 180);
    int sy = 24 + ((i * 29) % 192);
    float pulso = sin(tempoAnim * 3.8f + i * 1.3f);
    if (pulso > 0.0f) {
      uint16_t cSp = (i % 2 == 0) ? C_ESPUMA : C_AMARELO_LUZ;
      gfx->drawPixel(sx, sy, cSp);
      if (pulso > 0.55f) {
        gfx->drawPixel(sx - 1, sy, cSp);
        gfx->drawPixel(sx + 1, sy, cSp);
        gfx->drawPixel(sx, sy - 1, cSp);
        gfx->drawPixel(sx, sy + 1, cSp);
      }
    }
  }

  gfx->fillRoundRect(64, 18, 112, 24, 9, C_OUTLINE_ROSA);
  gfx->fillRoundRect(66, 20, 108, 20, 8, C_CREME);
  printCentralizado(66, 108, 23, 2, C_OUTLINE_ROSA, "ARCADE");
  desenharEstrelinhaMapa(74, 30);
  desenharEstrelinhaMapa(166, 30);

  printCentralizado(0, 240, 48, 1, C_OUTLINE_ROSA, "ESCOLHA O JOGO");

  const int cardX[2] = {36, 126};
  const int cardW = 78;
  const int cardH = 98;
  for (int i = 0; i < 2; i++) {
    bool sel = (arcadeCursor == i);
    int cy = sel ? 68 : 71;
    int cx = cardX[i];

    if (sel) {
      gfx->fillRoundRect(cx - 3, cy - 3, cardW + 6, cardH + 6, 13, C_AMARELO_LUZ);
      gfx->fillRoundRect(cx - 1, cy - 1, cardW + 2, cardH + 2, 12, C_ROSA_CHQ);
    }
    gfx->fillRoundRect(cx, cy, cardW, cardH, 11, C_OUTLINE_ROSA);
    gfx->fillRoundRect(cx + 2, cy + 2, cardW - 4, cardH - 4, 10, sel ? C_ESPUMA : C_UI_BORDA);
    gfx->fillRoundRect(cx + 4, cy + 4, cardW - 8, cardH - 8, 9, sel ? C_UI_DESTAQUE : C_CREME);

    uint16_t corIconBox = (i == 0) ? C_CEU_PASTEL_3 : blendColor565(C_LILAS, C_ESPUMA, 0.35f);
    gfx->fillRoundRect(cx + 11, cy + 12, cardW - 22, 50, 8, C_OUTLINE_ROSA);
    gfx->fillRoundRect(cx + 13, cy + 14, cardW - 26, 46, 7, corIconBox);

    if (i == 0) {
      desenharSprite8x8(icone_estrela, cx + 23, cy + 21, 4);
      if (sin(tempoAnim * 5.0f) > 0.0f) {
        gfx->drawPixel(cx + 19, cy + 21, C_ESPUMA);
        gfx->drawPixel(cx + 58, cy + 25, C_AMARELO_LUZ);
      }
      printCentralizado(cx, cardW, cy + 72, 1, C_OUTLINE_ROSA, "ESTRELAS");
    } else {
      desenharIconeNotaMusical(cx + 34, cy + 37, C_AGUA_RASA, C_OUTLINE_ROSA, 2);
      desenharCoracaoRitmo(cx + 54, cy + 25, C_ROSA_CHQ, C_OUTLINE_ROSA);
      printCentralizado(cx, cardW, cy + 72, 1, C_OUTLINE_ROSA, "DANCA");
    }
  }

  bool selVoltar = (arcadeCursor == 2);
  if (selVoltar) {
    gfx->fillRoundRect(73, 175, 94, 26, 10, C_AMARELO_LUZ);
    gfx->fillRoundRect(75, 177, 90, 22, 9, C_ROSA_CHQ);
  }
  gfx->fillRoundRect(76, 178, 88, 20, 8, C_OUTLINE_ROSA);
  gfx->fillRoundRect(78, 180, 84, 16, 7, selVoltar ? C_UI_DESTAQUE : C_UI_FUNDO);
  printCentralizado(76, 88, 184, 1, C_OUTLINE_ROSA, "VOLTAR");

  desenharMolduraCircular();
}

// ---------------------------------------------------------------------
// RENDERIZACAO: CHUVA DE ESTRELAS (arcadeModo == 1)
// ---------------------------------------------------------------------

void desenharObjetoChuva(const ObjetoChuva &obj) {
  int cx = (int)obj.x;
  int cy = (int)obj.y;
  if (cy < 22) return;

  if (obj.tipo == 0) {
    desenharSprite8x8(icone_morango, cx - 8, cy - 8, 2);
  } else if (obj.tipo == 1) {
    desenharSprite8x8(icone_estrela, cx - 8, cy - 8, 2);
    if (sin(tempoAnim * 10.0f + cx) >= 0.0f) {
      gfx->drawPixel(cx - 10, cy - 5, C_ESPUMA);
      gfx->drawPixel(cx + 9, cy - 6, C_AMARELO_LUZ);
      gfx->drawPixel(cx + 8, cy + 7, C_ESPUMA);
    } else {
      gfx->drawPixel(cx - 9, cy + 6, C_AMARELO_LUZ);
      gfx->drawPixel(cx + 10, cy - 2, C_ESPUMA);
    }
  } else {
    gfx->fillCircle(cx - 5, cy - 1, 6, C_OUTLINE_ROSA);
    gfx->fillCircle(cx + 5, cy - 1, 6, C_OUTLINE_ROSA);
    gfx->fillCircle(cx, cy - 4, 7, C_OUTLINE_ROSA);
    gfx->fillRoundRect(cx - 10, cy - 2, 20, 9, 4, C_OUTLINE_ROSA);

    gfx->fillCircle(cx - 5, cy - 1, 4, C_ROXO_TELHA);
    gfx->fillCircle(cx + 5, cy - 1, 4, C_ROXO_TELHA);
    gfx->fillCircle(cx, cy - 4, 5, C_ROXO_TELHA);
    gfx->fillRoundRect(cx - 8, cy - 1, 16, 6, 3, C_ROXO_TELHA);
    gfx->fillCircle(cx - 2, cy - 4, 2, C_LILAS);

    gfx->fillTriangle(cx, cy + 3, cx + 4, cy + 3, cx - 2, cy + 9, C_OUTLINE_ROSA);
    gfx->fillTriangle(cx + 1, cy + 4, cx + 3, cy + 4, cx - 1, cy + 8, C_AMARELO_LUZ);
    gfx->fillTriangle(cx - 1, cy + 7, cx + 3, cy + 7, cx - 1, cy + 12, C_AMARELO_LUZ);
    gfx->drawPixel(cx - 6, cy + 8, C_AGUA_RASA);
    gfx->drawPixel(cx - 6, cy + 9, C_AGUA_RASA);
    gfx->drawPixel(cx + 6, cy + 7, C_AGUA_RASA);
    gfx->drawPixel(cx + 6, cy + 8, C_AGUA_RASA);
  }
}

void desenharPopupVitoriaMini() {
  int px = 30;
  int py = 36;
  int pw = 180;
  int ph = 168;

  gfx->fillRoundRect(px, py, pw, ph, 14, C_OUTLINE_ROSA);
  gfx->fillRoundRect(px + 3, py + 3, pw - 6, ph - 6, 12, C_ESPUMA);
  gfx->fillRoundRect(px + 5, py + 5, pw - 10, ph - 10, 11, C_OUTLINE_ROSA);
  gfx->fillRoundRect(px + 7, py + 7, pw - 14, ph - 14, 10, C_CREME);

  gfx->fillRoundRect(46, 46, 148, 26, 8, C_OUTLINE_ROSA);
  gfx->fillRoundRect(48, 48, 144, 22, 7, C_UI_FUNDO);
  printCentralizado(48, 144, 51, 2, C_OUTLINE_ROSA, "PARABENS!");
  desenharEstrelinhaMapa(56, 59);
  desenharEstrelinhaMapa(184, 59);

  gfx->fillRoundRect(44, 79, 152, 82, 9, C_OUTLINE_ROSA);
  gfx->fillRoundRect(46, 81, 148, 78, 8, C_UI_BORDA);
  gfx->fillRoundRect(48, 83, 144, 74, 7, C_ESPUMA);

  if (arcadeModo == 2) {
    char bufPts[24];
    snprintf(bufPts, sizeof(bufPts), "PONTOS: %d", pontosMini);
    printCentralizado(48, 144, 87, 1, C_OUTLINE_ROSA, bufPts);

    char bufCombo[24];
    snprintf(bufCombo, sizeof(bufCombo), "COMBO MAX: %d", maxComboRitmo);
    printCentralizado(48, 144, 98, 1, C_ROSA_CHQ, bufCombo);

    gfx->fillRoundRect(58, 110, 124, 21, 6, C_OUTLINE_ROSA);
    gfx->fillRoundRect(60, 112, 120, 17, 5, C_AMARELO_LUZ);
    desenharMoedaIcone(73, 120, 5);
    char bufMoedas[20];
    snprintf(bufMoedas, sizeof(bufMoedas), "+%d MOEDAS", moedasGanhasMini);
    gfx->setTextColor(C_OUTLINE_ROSA);
    gfx->setTextSize(1);
    gfx->setCursor(86, 117);
    gfx->print(bufMoedas);

    gfx->fillRoundRect(56, 136, 128, 17, 6, C_OUTLINE_ROSA);
    gfx->fillRoundRect(58, 138, 124, 13, 5, C_UI_DESTAQUE);
    printCentralizado(58, 124, 141, 1, C_OUTLINE_ROSA, "+40 XP  +1 HUMOR");
  } else {
    char bufPts[24];
    snprintf(bufPts, sizeof(bufPts), "PONTOS: %d", pontosMini);
    printCentralizado(48, 144, 92, 1, C_OUTLINE_ROSA, bufPts);

    gfx->fillRoundRect(58, 106, 124, 22, 6, C_OUTLINE_ROSA);
    gfx->fillRoundRect(60, 108, 120, 18, 5, C_AMARELO_LUZ);
    desenharMoedaIcone(73, 117, 6);
    char bufMoedas[20];
    snprintf(bufMoedas, sizeof(bufMoedas), "+%d MOEDAS", moedasGanhasMini);
    gfx->setTextColor(C_OUTLINE_ROSA);
    gfx->setTextSize(1);
    gfx->setCursor(86, 113);
    gfx->print(bufMoedas);

    gfx->fillRoundRect(74, 134, 92, 18, 6, C_OUTLINE_ROSA);
    gfx->fillRoundRect(76, 136, 88, 14, 5, C_UI_DESTAQUE);
    printCentralizado(76, 88, 139, 1, C_OUTLINE_ROSA, "+40 XP");
  }

  gfx->fillRoundRect(52, 169, 136, 20, 7, C_OUTLINE_ROSA);
  gfx->fillRoundRect(54, 171, 132, 16, 6, C_ROSA_CHQ);
  printCentralizado(54, 132, 175, 1, C_ESPUMA, "SEGURE: COLETAR");
}

void renderizarChuvaDeEstrelas(bool piscando) {
  gfx->fillRect(0, 0, 240, 34, C_AZUL_CEU_2);
  gfx->fillRect(0, 34, 240, 28, C_CEU_PASTEL_1);
  gfx->fillRect(0, 62, 240, 28, C_CEU_PASTEL_2);
  gfx->fillRect(0, 90, 240, 28, C_NUVEM_AZUL);
  gfx->fillRect(0, 118, 240, 27, C_CEU_PASTEL_3);

  desenharNuvem(50, 54, 2);
  desenharNuvem(186, 58, 2);
  desenharNuvem(120, 48, 1);

  gfx->fillRect(0, 145, 240, 2, C_OUTLINE_MAR);
  gfx->fillRect(0, 147, 240, 20, C_MAR_PROFUNDO);
  gfx->fillRect(0, 167, 240, 15, C_AGUA_RASA);
  gfx->fillRect(0, 182, 240, 3, C_ESPUMA);
  for (int x = 10; x < 235; x += 28) {
    gfx->fillCircle(x, 183, 3, C_ESPUMA);
    gfx->drawPixel(x + 12, 160, C_AGUA_RASA);
    gfx->drawPixel(x + 14, 174, C_ESPUMA);
  }

  gfx->fillRect(0, 185, 240, 3, C_AREIA_SOMBRA);
  gfx->fillRect(0, 188, 240, 52, C_AREIA);
  for (int x = 36; x < 208; x += 22) {
    gfx->drawPixel(x, 198 + (x % 5), C_AREIA_SOMBRA);
    gfx->drawPixel(x + 9, 208 - (x % 4), C_CREME);
  }

  for (int i = 0; i < 4; i++) {
    desenharObjetoChuva(objetosChuva[i]);
  }

  float escMini = (estagio == 0) ? 0.78f : 0.90f;
  petEscalaExtra = 1.0f;
  dancaPose = 0;
  desenharPet25D(petMiniX, 191, escMini, petMiniYaw, animBounce, !minigameFinalizado, piscando, false, (animDanoMini > 0), C_AREIA_SOMBRA);

  if (animPontoMini > 0) {
    char pBuf[10];
    if (ultimoPontoMini > 0) snprintf(pBuf, sizeof(pBuf), "+%d", ultimoPontoMini);
    else snprintf(pBuf, sizeof(pBuf), "%d", ultimoPontoMini);
    gfx->setTextColor(ultimoPontoMini > 0 ? C_OUTLINE_ROSA : C_ROXO_TELHA);
    gfx->setTextSize(1);
    gfx->setCursor(petMiniX - 8, 134 - (10 - animPontoMini));
    gfx->print(pBuf);
  }

  gfx->fillRoundRect(56, 20, 58, 17, 6, C_OUTLINE_ROSA);
  gfx->fillRoundRect(58, 22, 54, 13, 5, (tempoRestanteMini <= 5) ? C_ROSA_CHQ : C_CREME);
  char tBuf[10];
  snprintf(tBuf, sizeof(tBuf), "T:%02dS", tempoRestanteMini);
  gfx->setTextColor((tempoRestanteMini <= 5) ? C_ESPUMA : C_OUTLINE_ROSA);
  gfx->setTextSize(1);
  gfx->setCursor(70, 25);
  gfx->print(tBuf);

  gfx->fillRoundRect(122, 20, 62, 17, 6, C_OUTLINE_ROSA);
  gfx->fillRoundRect(124, 22, 58, 13, 5, C_AMARELO_LUZ);
  char sBuf[12];
  snprintf(sBuf, sizeof(sBuf), "PTS:%d", pontosMini);
  gfx->setTextColor(C_OUTLINE_ROSA);
  gfx->setTextSize(1);
  gfx->setCursor(132, 25);
  gfx->print(sBuf);

  printCentralizado(0, 240, 214, 1, C_OUTLINE_ROSA, "CLIQUE: VIRAR");

  if (minigameFinalizado) {
    desenharPopupVitoriaMini();
  }

  desenharMolduraCircular();
}

// ---------------------------------------------------------------------
// RENDERIZACAO: PALCO IDOL / RITMO (arcadeModo == 2)
// ---------------------------------------------------------------------

uint16_t obterCorPalcoFundoY(int y) {
  uint16_t cTopo = 0x5934;
  uint16_t cMeio = 0x9A38;
  uint16_t cBaixo = C_UI_FUNDO;
  if (y < 68) return lerpColor565(cTopo, cMeio, (float)y / 67.0f);
  return lerpColor565(cMeio, cBaixo, (float)(y - 68) / 68.0f);
}

void renderizarPalcoIdol(bool piscando) {
  bool febre20 = (comboRitmo >= 20);

  // 1. Fundo degradê roxo-uva -> rosa-magenta pastel
  for (int y = 0; y < 136; y++) {
    gfx->drawFastHLine(0, y, 240, obterCorPalcoFundoY(y));
  }

  // 2. 2 Holofotes triangulares translúcidos varrendo o palco (brilho extra em Combo 20+)
  float spotSpeed = febre20 ? 1.85f : 1.45f;
  float alvoSpot1 = 120.0f + sin(tempoAnim * spotSpeed) * 62.0f;
  float alvoSpot2 = 120.0f + cos(tempoAnim * (spotSpeed * 0.80f)) * 62.0f;
  float spotAlpha1 = febre20 ? 0.38f : 0.28f;
  float spotAlpha2 = febre20 ? 0.35f : 0.25f;

  for (int y = 14; y < 136; y++) {
    uint16_t bg = obterCorPalcoFundoY(y);
    float t = (float)(y - 14) / 122.0f;

    float cx1 = 68.0f + (alvoSpot1 - 68.0f) * t;
    float hw1 = 3.0f + (febre20 ? 30.0f : 26.0f) * t;
    int l1 = max(0, (int)round(cx1 - hw1));
    int r1 = min(239, (int)round(cx1 + hw1));

    float cx2 = 172.0f + (alvoSpot2 - 172.0f) * t;
    float hw2 = 3.0f + (febre20 ? 30.0f : 26.0f) * t;
    int l2 = max(0, (int)round(cx2 - hw2));
    int r2 = min(239, (int)round(cx2 + hw2));

    uint16_t cSpot1 = blendColor565(bg, C_AGUA_RASA, spotAlpha1);
    uint16_t cSpot2 = blendColor565(bg, C_AMARELO_LUZ, spotAlpha2);
    if (r1 >= l1) gfx->drawFastHLine(l1, y, r1 - l1 + 1, cSpot1);
    if (r2 >= l2) gfx->drawFastHLine(l2, y, r2 - l2 + 1, cSpot2);

    int ovL = max(l1, l2);
    int ovR = min(r1, r2);
    if (ovR >= ovL) {
      uint16_t cOv = blendColor565(cSpot1, C_ESPUMA, febre20 ? 0.35f : 0.22f);
      gfx->drawFastHLine(ovL, y, ovR - ovL + 1, cOv);
    }
  }

  // 3. Estrelinhas cintilantes no fundo do palco
  for (int i = 0; i < 14; i++) {
    int sx = 24 + ((i * 31) % 192);
    int sy = 38 + ((i * 19) % 80);
    float p = sin(tempoAnim * 4.2f + i * 1.4f);
    if (p > -0.1f) {
      uint16_t cEst = (i % 3 == 0) ? C_AMARELO_LUZ : ((i % 3 == 1) ? C_ESPUMA : C_AGUA_RASA);
      gfx->drawPixel(sx, sy, cEst);
      if (p > 0.55f) {
        gfx->drawPixel(sx - 1, sy, cEst);
        gfx->drawPixel(sx + 1, sy, cEst);
        gfx->drawPixel(sx, sy - 1, cEst);
        gfx->drawPixel(sx, sy + 1, cEst);
      }
    }
  }

  // 4. Piso de palco curvo em perspectiva com textura de dithering (acima da barra y=186)
  uint16_t cPisoTopo = C_LILAS;
  uint16_t cPisoBase = blendColor565(C_ROXO_TELHA, C_UI_BORDA, 0.50f);
  uint16_t cPisoSombra = 0x79D4;
  for (int x = 0; x < 240; x += 2) {
    float dxN = (float)(x - 120) / 120.0f;
    int yTop = 126 + (int)round(dxN * dxN * 8.0f);
    gfx->fillRect(x, yTop, 2, 2, C_OUTLINE_ROSA);
    gfx->fillRect(x, yTop + 2, 2, 2, C_AMARELO_LUZ);
    for (int y = yTop + 4; y < 186; y += 2) {
      float py = (float)(y - 126) / 60.0f;
      uint16_t cBase = lerpColor565(cPisoTopo, cPisoBase, py);
      int tile = ((int)((x - 120) / (10.0f + py * 14.0f) + 12.0f) + (y / 4)) & 1;
      if (tile != 0 && (((x >> 1) + (y >> 1)) & 1) == 0) {
        cBase = lerpColor565(cBase, cPisoSombra, 0.35f);
      }
      if (fabs((float)x - alvoSpot1) < 22.0f && y > 134 && y < 172) {
        cBase = blendColor565(cBase, C_AGUA_RASA, febre20 ? 0.35f : 0.25f);
      }
      if (fabs((float)x - alvoSpot2) < 22.0f && y > 134 && y < 172) {
        cBase = blendColor565(cBase, C_AMARELO_LUZ, febre20 ? 0.32f : 0.22f);
      }
      gfx->drawPixel(x, y, cBase);
      gfx->drawPixel(x + 1, y, cBase);
      gfx->drawPixel(x, y + 1, cBase);
      gfx->drawPixel(x + 1, y + 1, cBase);
    }
  }
  // Luzinhas na borda frontal do palco (piscam mais animado no Combo 20+)
  gfx->drawFastHLine(0, 180, 240, C_OUTLINE_ROSA);
  gfx->fillRect(0, 181, 240, 5, blendColor565(C_ROXO_TELHA, C_OUTLINE_ROSA, 0.35f));
  float bulbVel = febre20 ? 12.0f : 5.0f;
  for (int x = 16; x < 232; x += 20) {
    int idxLuz = (int)(tempoAnim * bulbVel) + (x / 20);
    uint16_t cLuz = febre20
      ? ((idxLuz % 3 == 0) ? C_AMARELO_LUZ : ((idxLuz % 3 == 1) ? C_AGUA_RASA : C_ROSA_CHQ))
      : ((idxLuz % 2 == 0) ? C_AMARELO_LUZ : C_ROSA_CHQ);
    gfx->fillCircle(x, 183, 2, cLuz);
  }

  // 5. Pet 2.5D maior (~1.45x) centralizado no palco com coreografia de braços e expressões
  int petPalcoX = 120;
  int petPalcoY = 164;
  if (dancaPoseTimer > 0.0f && palcoPose == 5) {
    petPalcoX += (animDanoMini % 2 == 0) ? -3 : 3;
  }

  float escPalco = (estagio == 0) ? 0.80f : 0.92f;
  petEscalaExtra = 1.45f;
  dancaPose = (dancaPoseTimer > 0.0f) ? palcoPose : 0;
  desenharPet25D(petPalcoX, petPalcoY, escPalco, petMiniYaw, animBounce, false, piscando, false, (animDanoMini > 0), C_OUTLINE_ROSA);
  petEscalaExtra = 1.0f;
  dancaPose = 0;

  // Partículas da coreografia (estrelas, notas musicais ♪ e corações)
  for (int i = 0; i < 8; i++) {
    if (ritPartVida[i] > 0) {
      int px = (int)round(ritPartX[i]);
      int py = (int)round(ritPartY[i]);
      if (ritPartTipo[i] == 1) {
        gfx->fillCircle(px, py + 2, 2, C_OUTLINE_ROSA);
        gfx->drawPixel(px, py + 2, ritPartCor[i]);
        gfx->drawLine(px + 1, py + 2, px + 1, py - 3, C_OUTLINE_ROSA);
        gfx->drawPixel(px + 2, py - 3, ritPartCor[i]);
        gfx->drawPixel(px + 3, py - 2, ritPartCor[i]);
      } else if (ritPartTipo[i] == 2) {
        desenharCoracaoRitmo(px, py, C_ROSA_CHQ, C_OUTLINE_ROSA);
      } else {
        gfx->drawPixel(px, py, C_ESPUMA);
        gfx->drawPixel(px - 1, py, ritPartCor[i]);
        gfx->drawPixel(px + 1, py, ritPartCor[i]);
        gfx->drawPixel(px, py - 1, ritPartCor[i]);
        gfx->drawPixel(px, py + 1, ritPartCor[i]);
      }
    }
  }

  // 6. Chuva contínua de 24 confetes em todo o palco (Combo 20+)
  for (int i = 0; i < 24; i++) {
    if (confAtivo[i]) {
      int cx = (int)round(confX[i] + sin(tempoAnim * 4.0f + confFase[i]) * 7.0f);
      int cy = (int)round(confY[i]);
      if (cy >= 10 && cy <= 183) {
        bool rot = (((int)(tempoAnim * 8.0f + confFase[i]) & 1) == 0);
        if (rot) {
          gfx->fillRect(cx, cy, 3, 2, confCor[i]);
        } else {
          gfx->fillRect(cx, cy, 2, 3, confCor[i]);
        }
      }
    }
  }

  // 7. Pista de Ritmo (y = 186..214)
  uint16_t cFaixa = blendColor565(C_NOITE_ROXO, C_LILAS, 0.30f);
  for (int y = 186; y <= 214; y++) {
    uint16_t colF = (y == 186 || y == 214) ? C_OUTLINE_ROSA : ((y == 187 || y == 213) ? C_UI_DESTAQUE : cFaixa);
    gfx->drawFastHLine(0, y, 240, colF);
  }
  for (int x = 82; x < 220; x += 10) {
    gfx->drawFastHLine(x, 200, 4, blendColor565(cFaixa, C_ESPUMA, 0.35f));
  }

  const int targetX = 68;
  const int targetY = 200;
  uint16_t cAnelExt = (alvoFlashTimer > 0) ? alvoFlashCor : (febre20 ? C_AMARELO_LUZ : C_UI_DESTAQUE);
  gfx->drawCircle(targetX, targetY, 13, cAnelExt);
  gfx->drawCircle(targetX, targetY, 12, C_ESPUMA);
  gfx->fillCircle(targetX, targetY, 10, C_OUTLINE_ROSA);
  gfx->fillCircle(targetX, targetY, 8, (alvoFlashTimer > 0) ? blendColor565(cFaixa, alvoFlashCor, 0.55f) : blendColor565(cFaixa, C_UI_FUNDO, 0.35f));
  gfx->drawPixel(targetX, targetY, C_ESPUMA);

  for (int i = 0; i < 6; i++) {
    if (notasRitmo[i].ativa) {
      int nx = (int)round(notasRitmo[i].x);
      if (nx >= 42 && nx <= 226) {
        if (notasRitmo[i].tipo == 0) {
          gfx->fillCircle(nx, targetY, 9, C_OUTLINE_ROSA);
          gfx->fillCircle(nx, targetY, 7, blendColor565(C_AGUA_RASA, C_ESPUMA, 0.35f));
          desenharIconeNotaMusical(nx, targetY, C_AGUA_RASA, C_OUTLINE_ROSA, 1);
        } else if (notasRitmo[i].tipo == 1) {
          gfx->fillCircle(nx, targetY, 9, C_OUTLINE_ROSA);
          gfx->fillCircle(nx, targetY, 7, C_UI_DESTAQUE);
          desenharCoracaoRitmo(nx, targetY, C_ROSA_CHQ, C_OUTLINE_ROSA);
        } else {
          desenharSprite8x8(icone_estrela, nx - 8, targetY - 8, 2);
        }
      }
    }
  }

  if (feedbackRitmoTimer > 0) {
    int fy = 166 - (10 - feedbackRitmoTimer);
    gfx->setTextSize(1);
    gfx->setTextColor(C_OUTLINE_ROSA);
    gfx->setCursor(targetX - 18 + 1, fy + 1);
    gfx->print(feedbackRitmoTexto);
    gfx->setTextColor(feedbackRitmoCor);
    gfx->setCursor(targetX - 18, fy);
    gfx->print(feedbackRitmoTexto);
  }

  // 8. HUD topo seguro para tela redonda (Barra de tempo 32s + Placar + Combo)
  float fracTempo = minigameFinalizado ? 0.0f : constrain((float)tempoRestanteMini / 32.0f, 0.0f, 1.0f);
  gfx->fillRoundRect(54, 18, 70, 14, 6, C_OUTLINE_ROSA);
  gfx->fillRoundRect(56, 20, 66, 10, 5, C_CREME);
  int barW = (int)round(64.0f * fracTempo);
  if (barW > 0) {
    uint16_t cBar = (tempoRestanteMini <= 5) ? C_ROSA_CHQ : ((tempoRestanteMini <= 12) ? C_AMARELO_LUZ : C_AGUA_RASA);
    gfx->fillRoundRect(57, 21, barW, 8, 4, cBar);
  }

  gfx->fillRoundRect(128, 18, 58, 14, 6, C_OUTLINE_ROSA);
  gfx->fillRoundRect(130, 20, 54, 10, 5, C_AMARELO_LUZ);
  char sBuf[12];
  snprintf(sBuf, sizeof(sBuf), "PTS:%d", pontosMini);
  printCentralizado(130, 54, 21, 1, C_OUTLINE_ROSA, sBuf);

  if (comboRitmo >= 2) {
    char cBuf[16];
    if (febre20) {
      snprintf(cBuf, sizeof(cBuf), "COMBO X%d!", comboRitmo);
      gfx->fillRoundRect(76, 34, 88, 15, 6, C_ROSA_CHQ);
      gfx->fillRoundRect(78, 35, 84, 13, 5, C_OUTLINE_ROSA);
      gfx->fillRoundRect(79, 36, 82, 11, 4, C_AMARELO_LUZ);
      printCentralizado(79, 82, 38, 1, C_OUTLINE_ROSA, cBuf);
      if (((int)(tempoAnim * 8.0f) & 1) == 0) {
        gfx->drawPixel(73, 41, C_ESPUMA);
        gfx->drawPixel(166, 41, C_ESPUMA);
      }
    } else {
      snprintf(cBuf, sizeof(cBuf), "COMBO X%d", comboRitmo);
      gfx->fillRoundRect(82, 35, 76, 13, 5, C_OUTLINE_ROSA);
      gfx->fillRoundRect(83, 36, 74, 11, 4, C_ROSA_CHQ);
      printCentralizado(83, 74, 38, 1, C_ESPUMA, cBuf);
    }
  }

  printCentralizado(0, 240, 220, 1, C_ESPUMA, "TAP: RITMO");

  if (minigameFinalizado) {
    desenharPopupVitoriaMini();
  }

  desenharMolduraCircular();
}

void renderizarMinigame(bool piscando) {
  if (arcadeModo == 0) {
    renderizarSeletorArcade();
  } else if (arcadeModo == 1) {
    renderizarChuvaDeEstrelas(piscando);
  } else {
    renderizarPalcoIdol(piscando);
  }
}

#pragma once

Preferences prefs;


void salvarProgresso() {
  if (modoDebug) return;
  prefs.begin("tamasate", false);
  prefs.putBool("existe", true);
  prefs.putString("nomePet", nomePet);
  prefs.putInt("especie", especiePet);
  prefs.putInt("nivel", nivel);
  prefs.putInt("xp", xp);
  prefs.putInt("estagio", estagio);
  prefs.putInt("rota", rotaAdulto);
  prefs.putInt("moedas", moedas);
  prefs.putInt("coracoes", fome);
  prefs.putInt("ptsDoces", pontosDoces);
  prefs.putInt("ptsNat", pontosNatureba);
  prefs.putInt("erros", errosCuidado);
  for (int c = 0; c < 6; c++) {
    char k[6];
    snprintf(k, sizeof(k), "mm%d", c);
    prefs.putUInt(k, maskMoveis[c]);
  }
  prefs.putBytes("movEq", movelEquipado, sizeof(movelEquipado));
  prefs.putUInt("ml0", maskLooks[0]);
  prefs.putUInt("ml1", maskLooks[1]);
  prefs.putBytes("lookEq", lookEquipado, sizeof(lookEquipado));
  for (int b = 0; b < 8; b++) {
    char kEq[6], kMask[6];
    snprintf(kEq, sizeof(kEq), "beq%d", b);
    snprintf(kMask, sizeof(kMask), "mb%d", b);
    prefs.putInt(kEq, banhoEquipado[b]);
    prefs.putUInt(kMask, maskBanho[b]);
  }
  prefs.putInt("comidaAt", comidaAtual);
  prefs.putInt("qtdCom", qtdComidaAtual);
  prefs.putInt("comFav", comidaFavorita);
  prefs.putInt("comOd", comidaOdiada);
  prefs.putBool("descFav", descobriuFavorita);
  prefs.putBool("descOd", descobriuOdiada);
  prefs.putInt("qtdCocos", qtdCocos);
  prefs.putBool("sujeira", sujeiraAtiva);
  prefs.putUInt("seedLoja", (uint32_t)sementeLojaDia);
  prefs.end();
}

bool carregarProgresso() {
  prefs.begin("tamasate", true);
  bool existe = prefs.getBool("existe", false);
  if (!existe) {
    prefs.end();
    return false;
  }
  String sNome = prefs.getString("nomePet", "TAMA");
  sNome.toUpperCase();
  if (sNome.length() == 0) sNome = "TAMA";
  strncpy(nomePet, sNome.c_str(), 7);
  nomePet[7] = '\0';

  especiePet = constrain((int)prefs.getInt("especie", 0), 0, 4);
  nivel = constrain((int)prefs.getInt("nivel", 1), 1, 99);
  xp = constrain((int)prefs.getInt("xp", 0), 0, xpMax - 1);
  estagio = constrain((int)prefs.getInt("estagio", 0), 0, 2);
  rotaAdulto = constrain((int)prefs.getInt("rota", ROTA_MIMADO), ROTA_NATUREBA, ROTA_MIMADO);
  moedas = max(0, (int)prefs.getInt("moedas", 100));
  fome = constrain((int)prefs.getInt("coracoes", 2), 0, 4);
  pontosDoces = max(0, (int)prefs.getInt("ptsDoces", 0));
  pontosNatureba = max(0, (int)prefs.getInt("ptsNat", 0));
  errosCuidado = max(0, (int)prefs.getInt("erros", 0));

  bool temLegacyMov = (!prefs.isKey("mm0") && prefs.getBytesLength("movComp") == (size_t)(6 * 3 * sizeof(bool)));
  bool legacyMov[6][3];
  if (temLegacyMov) prefs.getBytes("movComp", legacyMov, sizeof(legacyMov));
  for (int c = 0; c < 6; c++) {
    char k[6];
    snprintf(k, sizeof(k), "mm%d", c);
    maskMoveis[c] = (uint32_t)prefs.getUInt(k, 1UL);
    if (temLegacyMov) {
      for (int m = 0; m < 3; m++) {
        if (legacyMov[c][m]) desbloquearItemMask(maskMoveis[c], m);
      }
    }
    maskMoveis[c] |= 1UL;
  }
  if (prefs.getBytesLength("movEq") == sizeof(movelEquipado)) {
    prefs.getBytes("movEq", movelEquipado, sizeof(movelEquipado));
  }
  for (int c = 0; c < 6; c++) movelEquipado[c] = constrain(movelEquipado[c], 0, 2);

  bool temLegacyLook = (!prefs.isKey("ml0") && prefs.getBytesLength("lookComp") == (size_t)(2 * 4 * sizeof(bool)));
  bool legacyLook[2][4];
  if (temLegacyLook) prefs.getBytes("lookComp", legacyLook, sizeof(legacyLook));
  maskLooks[0] = ((uint32_t)prefs.getUInt("ml0", 3UL)) | 3UL;
  maskLooks[1] = ((uint32_t)prefs.getUInt("ml1", 1UL)) | 1UL;
  if (temLegacyLook) {
    for (int c = 0; c < 2; c++) {
      for (int j = 0; j < 4; j++) {
        if (legacyLook[c][j]) desbloquearItemMask(maskLooks[c], j);
      }
    }
  }
  if (prefs.getBytesLength("lookEq") == sizeof(lookEquipado)) {
    prefs.getBytes("lookEq", lookEquipado, sizeof(lookEquipado));
  }
  for (int c = 0; c < 2; c++) lookEquipado[c] = constrain(lookEquipado[c], 0, 3);

  for (int b = 0; b < 8; b++) {
    char kEq[6], kMask[6];
    snprintf(kEq, sizeof(kEq), "beq%d", b);
    snprintf(kMask, sizeof(kMask), "mb%d", b);
    banhoEquipado[b] = constrain((int)prefs.getInt(kEq, 0), 0, BANHO_QTD[b] - 1);
    maskBanho[b] = ((uint32_t)prefs.getUInt(kMask, 1UL)) | 1UL;
  }
  comidaAtual = constrain((int)prefs.getInt("comidaAt", 0), 0, 19);
  qtdComidaAtual = max(0, (int)prefs.getInt("qtdCom", 0));
  comidaFavorita = constrain((int)prefs.getInt("comFav", 2), 0, 19);
  comidaOdiada = constrain((int)prefs.getInt("comOd", 19), 0, 19);
  if (comidaOdiada == comidaFavorita) {
    comidaOdiada = (comidaFavorita + 1) % 20;
  }
  descobriuFavorita = prefs.getBool("descFav", false);
  descobriuOdiada = prefs.getBool("descOd", false);
  qtdCocos = constrain((int)prefs.getInt("qtdCocos", 0), 0, 3);
  for (int i = 0; i < 3; i++) {
    cocoSlot[i] = (i < qtdCocos);
  }
  sujeiraAtiva = prefs.getBool("sujeira", false);
  sementeLojaDia = (uint32_t)prefs.getUInt("seedLoja", 20261126UL);
  if (sementeLojaDia == 0UL) sementeLojaDia = 20261126UL;
  prefs.end();
  sortearVitrineDoDia(sementeLojaDia);
  return true;
}

void ganharXP(int qtd) {
  xp += qtd;
  if (xp >= xpMax) {
    nivel++;
    xp = 0;
    animLevelUp = 20;
    if (!modoDebug) {
      atualizarEstagioERota();
      salvarProgresso();
    }
  }
}


void resetarSaveEReabrirBatismo() {
  modoDebug = false;
  prefs.begin("tamasate", false);
  prefs.clear();
  prefs.end();

  snprintf(nomePet, sizeof(nomePet), "TAMA");
  especiePet = (int)random(0, 5);
  nivel = 1;
  xp = 0;
  estagio = 0;
  rotaAdulto = ROTA_MIMADO;
  pontosDoces = 0;
  pontosNatureba = 0;
  errosCuidado = 0;
  fome = 3;
  moedas = 100;
  comidaAtual = 0;
  qtdComidaAtual = 0;
  reacaoComidaTipo = 0;
  reacaoComidaTimer = 0.0f;
  comidaReacaoId = 0;
  sortearGostosComida();
  qtdCocos = 0;
  for (int i = 0; i < 3; i++) cocoSlot[i] = false;
  sujeiraAtiva = false;
  tempoComSujeira = 0;
  pedindoCarinho = false;
  dormindo = false;
  querendoDormir = false;
  tempoParadoPet = 0.0f;
  unsigned long agoraReset = millis();
  timerSujeira = agoraReset;
  timerCarinho = agoraReset;
  timerFome = agoraReset;
  timerSono = agoraReset;
  timerCoco = agoraReset;

  for (int c = 0; c < 6; c++) {
    movelEquipado[c] = 0;
    maskMoveis[c] = 1UL;
  }
  for (int b = 0; b < 8; b++) {
    banhoEquipado[b] = 0;
    maskBanho[b] = 1UL;
  }
  lookEquipado[0] = 0;
  lookEquipado[1] = 0;
  maskLooks[0] = 3UL;
  maskLooks[1] = 1UL;
  sementeLojaDia = 20261126UL;
  abaLoja = 0;
  sortearVitrineDoDia(sementeLojaDia);

  popupFichaAberto = false;
  popupArmarioAberto = false;
  batismoFase = 0;
  batismoAnimTimer = 0;
  batismoCursor = 0;
  batismoLen = 0;
  batismoBuffer[0] = '\0';
  iniciarTransicao(TRANS_CENA, CENA_BATISMO);
}


inline void resetarSave() {
  resetarSaveEReabrirBatismo();
}

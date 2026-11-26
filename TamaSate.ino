// Mini Lifes — Pet Virtual Portátil (ESP32-C3 + Display IPS Redondo 240x240)
#include "tipos.h"
#include "estado.h"
#include "catalogo.h"
#include "sprites_comidas.h"
#include "save.h"
#include "pets.h"
#include "cenarios.h"
#include "minigame.h"
#include "menus.h"

static int ilhaPontoIdx = 0;

void executarAcaoMenu() {
  if (transicaoAtiva) return;

  if (cenaAtual == CENA_BATISMO) {
    executarAcaoBatismo();
    return;
  }

  if (popupArmarioAberto) {
    executarAcaoArmario();
    return;
  }

  if (cenaAtual == CENA_MAPA) {
    if (animNpcTimer > 0.0f) return;
    int alvoIlha = obterAlvoInteracaoIlha();
    if (alvoIlha == 11) {
      conchaAtiva = false;
      animConchaBurstX = conchaX;
      animConchaTimer = 0.7f;
      moedas += 10;
      ultimaMoedaGanha = 10;
      animMoeda = 15;
      ganharXP(10);
      salvarProgresso();
      return;
    }
    if (alvoIlha == 10) {
      animNpcTimer = 1.8f;
      npcPresenteEntregueAnim = false;
      petIlhaAndando = false;
      petCaminhandoIlha = false;
      return;
    }
    int predio = (alvoIlha >= 0) ? alvoIlha : localMapa;
    if (predio == 0) {
      petX = 198.0f;
      petDestinoX = 198.0f;
      petAndando = false;
      cameraCasaX = 0.0f;
      menuSelecionado = 4;
      iniciarTransicao(TRANS_CENA, CENA_QUARTO);
    } else if (predio == 4) {
      iniciarTransicao(TRANS_CENA, CENA_MINIGAME);
    } else {
      iniciarTransicao(TRANS_CENA, CENA_LOJA, predio);
    }
    return;
  }

  if (cenaAtual == CENA_MINIGAME) {
    if (arcadeModo == 0) {
      if (arcadeCursor == 0) {
        iniciarChuvaDeEstrelas();
      } else if (arcadeCursor == 1) {
        iniciarPalcoIdol();
      } else {
        iniciarTransicao(TRANS_CENA, CENA_MAPA);
      }
    } else if (minigameFinalizado) {
      coletarPremioMinigame();
    }
    return;
  }

  if (cenaAtual == CENA_LOJA) {
    bool temAbas = (lojaAtual == 1 || lojaAtual == 2);
    int totalItens = obterTotalItensLoja();
    int sairIdx = temAbas ? (totalItens + 1) : totalItens;
    if (temAbas && itemSelecionadoLoja == totalItens) {
      abaLoja = (abaLoja == 0) ? 1 : 0;
      itemSelecionadoLoja = 0;
      animMsgLoja = 0;
    } else if (itemSelecionadoLoja >= sairIdx) {
      iniciarTransicao(TRANS_CENA, CENA_MAPA);
    } else {
      comprarOuEquiparLoja();
    }
    return;
  }

  // CENA_QUARTO: interagir com a estação próxima ao pet
  if (animBanhoTimer > 0 || animCarinho > 0 || cutsceneComidaAtiva) return;
  int est = obterEstacaoProximaQuarto();
  if (est < 0) est = menuSelecionado;

  switch (est) {
    case 0: // Comida (x=35)
      if (!dormindo && !cutsceneComidaAtiva) {
        int comidaNaMesa = constrain(comidaAtual, 0, TOTAL_COMIDAS - 1);
        comidaCutsceneId = comidaNaMesa;
        comidaReacaoId = comidaNaMesa;
        timerFome = millis();
        tempoParadoPet = 0.0f;
        petAndando = false;
        petCaminhandoCasa = false;

        if (comidaNaMesa == comidaFavorita) {
          reacaoComidaTipo = 2;
        } else if (comidaNaMesa == comidaOdiada) {
          reacaoComidaTipo = 3;
        } else {
          reacaoComidaTipo = 1;
        }

        if (qtdComidaAtual > 0) {
          qtdComidaAtual--;
          if (qtdComidaAtual <= 0) {
            qtdComidaAtual = 0;
            comidaAtual = 0;
          }
        }

        cutsceneComidaAtiva = true;
        tempoCutsceneComida = 0.0f;
        comerExpr = 0;
        reacaoComidaTimer = 0.0f;
      }
      break;
    case 1: // Guarda-Roupa / Armário (x=80)
      iniciarTransicao(TRANS_ABRIR_ARMARIO);
      break;
    case 2: // Centro / Ficha LV ou Carinho (x=120)
      if (pedindoCarinho && !dormindo) {
        animCarinho = 28;
        petAndando = false;
      } else {
        iniciarTransicao(TRANS_ABRIR_FICHA);
      }
      break;
    case 3: // Cama / Dormir (x=165)
      dormindo = !dormindo;
      passosDormindo = 0;
      distDormindo = 0.0f;
      petAndando = false;
      querendoDormir = false;
      timerSono = millis();
      tempoParadoPet = 0.0f;
      if (dormindo) {
        ganharXP(35);
      } else {
        moedas += 15;
        ultimaMoedaGanha = 15;
        animMoeda = 15;
      }
      salvarProgresso();
      break;
    case 4: // Porta Sair para a Ilha 2.5D (x=205)
      petIlhaX = (float)locaisIlhaX[0];
      petIlhaDestinoX = petIlhaX;
      petIlhaAndando = false;
      cameraX = petIlhaX - 120.0f;
      localMapa = 0;
      ilhaPontoIdx = 0;
      ilhaAlvoTipo = 0;
      sortearEventosIlha();
      iniciarTransicao(TRANS_CENA, CENA_MAPA);
      break;
    case 5: // Banheira no Banheiro (x=-120)
      if (!dormindo) {
        animBanhoTimer = ANIM_BANHO_DURACAO;
        petAndando = false;
      }
      break;
    case 6: // Limpar cocozinho próximo no banheiro
      if (!dormindo) {
        float dC = 9999.0f;
        int cIdx = obterCocoMaisProximo(dC);
        if (cIdx >= 0) {
          limparCocoSlot(cIdx);
        }
      }
      break;
  }
}

void atualizarFisicaPet25D(float dt) {
  int pers = obterPersonalidadeAtiva();
  float velMult = (pers == 1) ? 1.15f : ((pers == 2) ? 1.35f : ((pers == 3) ? 0.65f : 1.0f));
  float passoCasa = 4.2f * velMult;
  float passoManualCasa = 3.5f * velMult;
  float passoIlha = 5.2f * velMult;
  float passoManualIlha = 4.5f * velMult;
  float snapCasa = max(3.5f, passoCasa + 0.3f);
  float snapIlha = max(4.5f, passoIlha + 0.3f);

  if (cenaAtual == CENA_QUARTO && !popupFichaAberto && !popupArmarioAberto) {
    if (animBanhoTimer > 0) {
      petAndando = false;
      petCaminhandoCasa = false;
      tempoParadoPet = 0.0f;
      petX += (banheiraX - petX) * 0.30f;
      cameraCasaX += (-240.0f - cameraCasaX) * 0.25f;
      float prog = (float)(ANIM_BANHO_DURACAO - animBanhoTimer) / (float)ANIM_BANHO_DURACAO;
      if (prog < 0.75f) {
        petYaw = sin(prog * 26.0f);
      } else {
        petYaw *= 0.78f;
      }
      petYawAlvo = 0.0f;
      animBounce += 0.35f;
      petY = 176.0f;
      return;
    }
    if (animCarinho > 0) {
      petAndando = false;
      petCaminhandoCasa = false;
      tempoParadoPet = 0.0f;
      petYawAlvo = 0.0f;
      petYaw += (petYawAlvo - petYaw) * 0.25f;
      animBounce += 0.35f;
      float cHop = fabs(sin(animBounce * 1.6f));
      petY = 176.0f - (cHop * 8.0f);
      float targetCam = constrain(petX - 120.0f, -240.0f, 0.0f);
      cameraCasaX += (targetCam - cameraCasaX) * 0.20f;
      return;
    }
    if (cutsceneComidaAtiva) {
      petAndando = false;
      petCaminhandoCasa = false;
      tempoParadoPet = 0.0f;
      animBounce += 0.25f;
      return;
    }

    bool movManual = false;
    bool autoAndando = false;
    if (petAndando) {
      float diff = petDestinoX - petX;
      if (fabs(diff) <= snapCasa) {
        petX = petDestinoX;
        petAndando = false;
        petYawAlvo = 0.0f;
      } else {
        float dir = (diff > 0.0f) ? 1.0f : -1.0f;
        petX += dir * passoCasa;
        petYawAlvo = dir * 0.85f;
        autoAndando = true;
        if (dormindo) {
          distDormindo += passoCasa;
          if (distDormindo >= 16.0f) {
            dormindo = false;
            passosDormindo = 0;
            distDormindo = 0.0f;
            querendoDormir = false;
            timerSono = millis();
          }
        }
      }
    } else {
      petYawAlvo = 0.0f;
    }

#if PIN_BTN_ESQ >= 0
    if (digitalRead(PIN_BTN_ESQ) == LOW) {
      petAndando = false;
      autoAndando = false;
      movManual = true;
      petX = max(-190.0f, petX - passoManualCasa);
      petYawAlvo = -0.85f;
      if (dormindo) {
        distDormindo += passoManualCasa;
        if (distDormindo >= 16.0f) {
          dormindo = false;
          passosDormindo = 0;
          distDormindo = 0.0f;
          querendoDormir = false;
          timerSono = millis();
        }
      }
    }
#endif
#if PIN_BTN_DIR >= 0
    if (digitalRead(PIN_BTN_DIR) == LOW) {
      petAndando = false;
      autoAndando = false;
      movManual = true;
      petX = min(205.0f, petX + passoManualCasa);
      petYawAlvo = 0.85f;
      if (dormindo) {
        distDormindo += passoManualCasa;
        if (distDormindo >= 16.0f) {
          dormindo = false;
          passosDormindo = 0;
          distDormindo = 0.0f;
          querendoDormir = false;
          timerSono = millis();
        }
      }
    }
#endif

    petCaminhandoCasa = (movManual || autoAndando);
    if (!petCaminhandoCasa && !dormindo && !cutsceneComidaAtiva) {
      tempoParadoPet += dt;
      if (pers == 1 && tempoParadoPet >= 1.5f) {
        petYawAlvo = sin((tempoParadoPet - 1.5f) * 3.8f) * 0.45f;
      } else if (pers == 2 && tempoParadoPet >= 0.4f) {
        petYawAlvo = sin(tempoAnim * 6.0f) * 0.10f;
      }
    } else {
      tempoParadoPet = 0.0f;
    }

    float targetCam = constrain(petX - 120.0f, -240.0f, 0.0f);
    cameraCasaX += (targetCam - cameraCasaX) * 0.20f;
    petYaw += (petYawAlvo - petYaw) * 0.25f;
    float bounceStep = petCaminhandoCasa ? ((pers == 2) ? 0.72f : ((pers == 1) ? 0.58f : ((pers == 3) ? 0.32f : 0.50f)))
                                         : (dormindo ? 0.08f : ((pers == 1 && tempoParadoPet >= 1.5f) ? 0.36f : 0.20f));
    animBounce += bounceStep;
    float walkAmp = (pers == 1) ? 10.5f : ((pers == 2) ? 7.5f : ((pers == 3) ? 3.8f : 9.0f));
    float hop = petCaminhandoCasa ? fabs(sin(animBounce)) : 0.0f;
    petY = 176.0f - (hop * walkAmp);
  } else if (cenaAtual == CENA_MAPA) {
    bool movManual = false;
    bool autoAndando = false;
    if (animNpcTimer > 0.0f) {
      petIlhaAndando = false;
      petYawAlvo = (npcX >= petIlhaX) ? 0.85f : -0.85f;
    } else {
      if (petIlhaAndando) {
        if (ilhaAlvoTipo == 1 && npcAtivo) {
          petIlhaDestinoX = (npcX >= petIlhaX) ? (npcX - 26.0f) : (npcX + 26.0f);
        }
        float diff = petIlhaDestinoX - petIlhaX;
        if (fabs(diff) <= snapIlha) {
          petIlhaX = petIlhaDestinoX;
          petIlhaAndando = false;
          petYawAlvo = (ilhaAlvoTipo == 1 && npcAtivo) ? ((npcX >= petIlhaX) ? 0.82f : -0.82f) : 0.0f;
        } else {
          float dir = (diff > 0.0f) ? 1.0f : -1.0f;
          petIlhaX += dir * passoIlha;
          petYawAlvo = dir * 0.85f;
          autoAndando = true;
        }
      } else {
        petYawAlvo = 0.0f;
      }

#if PIN_BTN_ESQ >= 0
      if (digitalRead(PIN_BTN_ESQ) == LOW) {
        petIlhaAndando = false;
        ilhaAlvoTipo = 0;
        autoAndando = false;
        movManual = true;
        petIlhaX = max(60.0f, petIlhaX - passoManualIlha);
        petYawAlvo = -0.85f;
      }
#endif
#if PIN_BTN_DIR >= 0
      if (digitalRead(PIN_BTN_DIR) == LOW) {
        petIlhaAndando = false;
        ilhaAlvoTipo = 0;
        autoAndando = false;
        movManual = true;
        petIlhaX = min(720.0f, petIlhaX + passoManualIlha);
        petYawAlvo = 0.85f;
      }
#endif
    }

    // Movimento e rotação suave do NPC Visitante na avenida da Ilha
    if (npcAtivo) {
      float npcYawAlvo = npcYaw;
      if (animNpcTimer > 0.0f) {
        npcYawAlvo = (petIlhaX >= npcX) ? 0.85f : -0.85f;
      } else if (fabs(petIlhaX - npcX) > 42.0f) {
        npcX += npcDir * 22.0f * dt;
        if (npcX <= npcMinX) {
          npcX = npcMinX;
          npcDir = 1.0f;
        } else if (npcX >= npcMaxX) {
          npcX = npcMaxX;
          npcDir = -1.0f;
        }
        npcYawAlvo = npcDir * 0.80f;
      } else {
        npcYawAlvo = (petIlhaX >= npcX) ? 0.82f : -0.82f;
      }
      npcYaw += (npcYawAlvo - npcYaw) * min(1.0f, dt * 8.0f);
    }

    petCaminhandoIlha = (movManual || autoAndando);
    if (!petCaminhandoIlha && animNpcTimer <= 0.0f) {
      tempoParadoPet += dt;
      if (pers == 1 && tempoParadoPet >= 1.5f) {
        petYawAlvo = sin((tempoParadoPet - 1.5f) * 3.8f) * 0.45f;
      } else if (pers == 2 && tempoParadoPet >= 0.4f) {
        petYawAlvo = sin(tempoAnim * 6.0f) * 0.10f;
      }
    } else {
      tempoParadoPet = 0.0f;
    }

    petYaw += (petYawAlvo - petYaw) * 0.25f;
    float targetCam = petIlhaX - 120.0f;
    cameraX += (targetCam - cameraX) * 0.20f;
    float bounceStep = petCaminhandoIlha ? ((pers == 2) ? 0.72f : ((pers == 1) ? 0.58f : ((pers == 3) ? 0.32f : 0.50f)))
                                         : ((pers == 1 && tempoParadoPet >= 1.5f) ? 0.36f : 0.20f);
    animBounce += bounceStep;
    float walkAmp = (pers == 1) ? 10.5f : ((pers == 2) ? 7.5f : ((pers == 3) ? 3.8f : 9.0f));
    float hop = petCaminhandoIlha ? fabs(sin(animBounce)) : 0.0f;
    petY = 190.0f - (hop * walkAmp);
  } else {
    petCaminhandoCasa = false;
    petCaminhandoIlha = false;
    tempoParadoPet = 0.0f;
    animBounce += 0.28f;
  }
}

void avancarParadaIlhaBOOT() {
  // Lista sequencial fixa: 0=Casa, 1=Boutique, 2=Móveis, 3=Restaurante, 4=Arcade, 5=Visitante NPC, 6=Conchinha
  const int totalPontos = 7;
  for (int tent = 0; tent < totalPontos; tent++) {
    ilhaPontoIdx = (ilhaPontoIdx + 1) % totalPontos;
    if (ilhaPontoIdx == 5 && !npcAtivo) continue;
    if (ilhaPontoIdx == 6 && !conchaAtiva) continue;
    break;
  }

  if (ilhaPontoIdx < 5) {
    ilhaAlvoTipo = 0;
    localMapa = ilhaPontoIdx;
    petIlhaDestinoX = (float)locaisIlhaX[ilhaPontoIdx];
  } else if (ilhaPontoIdx == 5) {
    ilhaAlvoTipo = 1;
    petIlhaDestinoX = (npcX >= petIlhaX) ? (npcX - 26.0f) : (npcX + 26.0f);
  } else {
    ilhaAlvoTipo = 2;
    petIlhaDestinoX = conchaX;
  }
  petIlhaAndando = true;
}

void atualizarBotao() {
  if (transicaoAtiva) return;

#if PIN_BTN_ESQ >= 0
  static bool esqAnterior = false;
  bool esqAtual = (digitalRead(PIN_BTN_ESQ) == LOW);
  if (esqAtual && !esqAnterior) {
    if (cenaAtual == CENA_BATISMO) {
      if (batismoFase == 0) especiePet = (especiePet + 4) % 5;
      else if (batismoFase == 2) batismoCursor = (batismoCursor + 27) % 28;
    } else if (cenaAtual == CENA_MINIGAME && arcadeModo == 0) {
      arcadeCursor = (arcadeCursor + 2) % 3;
    } else if (cenaAtual == CENA_LOJA) {
      int extra = (lojaAtual == 1 || lojaAtual == 2) ? 2 : 1;
      int totalOpcoes = obterTotalItensLoja() + extra;
      itemSelecionadoLoja = (itemSelecionadoLoja + totalOpcoes - 1) % totalOpcoes;
    } else if (cenaAtual == CENA_QUARTO && dormindo && !popupFichaAberto && !popupArmarioAberto) {
      passosDormindo++;
      distDormindo += 7.0f;
      petAndando = false;
      petX = max(-190.0f, petX - 7.0f);
      petYawAlvo = -0.85f;
      if (passosDormindo >= 2 || distDormindo >= 16.0f) {
        dormindo = false;
        passosDormindo = 0;
        distDormindo = 0.0f;
        querendoDormir = false;
        timerSono = millis();
      }
    }
  }
  esqAnterior = esqAtual;
#endif
#if PIN_BTN_DIR >= 0
  static bool dirAnterior = false;
  bool dirAtual = (digitalRead(PIN_BTN_DIR) == LOW);
  if (dirAtual && !dirAnterior) {
    if (cenaAtual == CENA_BATISMO) {
      if (batismoFase == 0) especiePet = (especiePet + 1) % 5;
      else if (batismoFase == 2) batismoCursor = (batismoCursor + 1) % 28;
    } else if (cenaAtual == CENA_MINIGAME && arcadeModo == 0) {
      arcadeCursor = (arcadeCursor + 1) % 3;
    } else if (cenaAtual == CENA_LOJA) {
      int extra = (lojaAtual == 1 || lojaAtual == 2) ? 2 : 1;
      int totalOpcoes = obterTotalItensLoja() + extra;
      itemSelecionadoLoja = (itemSelecionadoLoja + 1) % totalOpcoes;
    } else if (cenaAtual == CENA_QUARTO && dormindo && !popupFichaAberto && !popupArmarioAberto) {
      passosDormindo++;
      distDormindo += 7.0f;
      petAndando = false;
      petX = min(205.0f, petX + 7.0f);
      petYawAlvo = 0.85f;
      if (passosDormindo >= 2 || distDormindo >= 16.0f) {
        dormindo = false;
        passosDormindo = 0;
        distDormindo = 0.0f;
        querendoDormir = false;
        timerSono = millis();
      }
    }
  }
  dirAnterior = dirAtual;
#endif
#if PIN_BTN_ABA >= 0
  static bool abaAnterior = false;
  bool abaAtual = (digitalRead(PIN_BTN_ABA) == LOW);
  if (abaAtual && !abaAnterior) {
    if (cenaAtual == CENA_LOJA && (lojaAtual == 1 || lojaAtual == 2)) {
      abaLoja = (abaLoja == 0) ? 1 : 0;
      itemSelecionadoLoja = 0;
      animMsgLoja = 0;
    }
  }
  abaAnterior = abaAtual;
#endif
#if PIN_BTN_ACAO >= 0
  static bool acaoAnterior = false;
  bool acaoAtual = (digitalRead(PIN_BTN_ACAO) == LOW);
  if (acaoAtual && !acaoAnterior) {
    if (popupFichaAberto && modoDebug) {
      ilhaPontoIdx = 0;
      resetarSave();
    } else if (cenaAtual == CENA_MINIGAME && arcadeModo == 1 && !minigameFinalizado) {
      petMiniDir = -petMiniDir;
    } else if (cenaAtual == CENA_MINIGAME && arcadeModo == 2 && !minigameFinalizado) {
      julgarBatidaPalcoIdol();
    } else {
      executarAcaoMenu();
    }
  }
  acaoAnterior = acaoAtual;
#endif
#if PIN_BTN_VOLTAR >= 0
  static bool voltarAnterior = false;
  bool voltarAtual = (digitalRead(PIN_BTN_VOLTAR) == LOW);
  if (voltarAtual && !voltarAnterior) {
    if (cenaAtual == CENA_BATISMO && batismoFase == 2) {
      if (batismoLen > 0) {
        batismoLen--;
        batismoBuffer[batismoLen] = '\0';
      }
    } else if (popupFichaAberto) iniciarTransicao(TRANS_FECHAR_FICHA);
    else if (popupArmarioAberto) iniciarTransicao(TRANS_FECHAR_ARMARIO);
    else if (cenaAtual == CENA_MINIGAME) {
      if (arcadeModo != 0) {
        arcadeModo = 0;
        minigameFinalizado = false;
      } else {
        iniciarTransicao(TRANS_CENA, CENA_MAPA);
      }
    } else if (cenaAtual == CENA_LOJA) iniciarTransicao(TRANS_CENA, CENA_MAPA);
    else if (cenaAtual == CENA_MAPA) iniciarTransicao(TRANS_CENA, CENA_QUARTO);
  }
  voltarAnterior = voltarAtual;
#endif

  bool leituraBruta = (digitalRead(BTN_BOOT) == LOW);
  unsigned long agora = millis();

  if (leituraBruta != ultimoEstadoBruto) {
    ultimoDebounce = agora;
    ultimoEstadoBruto = leituraBruta;
  }

  if ((agora - ultimoDebounce) > 20) {
    if (leituraBruta != estadoBotaoEstavel) {
      estadoBotaoEstavel = leituraBruta;
      if (estadoBotaoEstavel) {
        tempoPressionou = agora;
        acaoJaExecutadaNoHold = false;
        if (cenaAtual == CENA_MINIGAME && !minigameFinalizado) {
          if (arcadeModo == 1) {
            petMiniDir = -petMiniDir;
          } else if (arcadeModo == 2) {
            julgarBatidaPalcoIdol();
          }
        }
      } else {
        unsigned long duracao = agora - tempoPressionou;
        if (!acaoJaExecutadaNoHold) {
          if (popupFichaAberto) {
            if (duracao < 450) {
              if (modoDebug) {
                int combo = (especiePet * 6 + debugIndice + 1) % 30;
                especiePet = combo / 6;
                debugIndice = combo % 6;
                aplicarEstadoDebug(debugIndice);
              }
            } else if (duracao < 3500) {
              if (modoDebug && duracao >= 1500) {
                ilhaPontoIdx = 0;
                resetarSave();
              } else {
                iniciarTransicao(TRANS_FECHAR_FICHA);
              }
            }
          } else if (popupArmarioAberto) {
            if (duracao < 400) {
              ItemArmario lista[64];
              int total = montarListaArmario(lista, 64);
              indiceArmario = (indiceArmario + 1) % (total + 1);
            }
          } else if (cenaAtual == CENA_BATISMO) {
            if (duracao < 400) {
              if (batismoFase == 0) {
                especiePet = (especiePet + 1) % 5;
              } else if (batismoFase == 2) {
                batismoCursor = (batismoCursor + 1) % 28;
              }
            }
          } else if (cenaAtual == CENA_MINIGAME) {
            if (arcadeModo == 0 && duracao < 400) {
              arcadeCursor = (arcadeCursor + 1) % 3;
            }
          } else if (duracao < 400) {
            if (cenaAtual == CENA_QUARTO) {
              if (animBanhoTimer == 0 && animCarinho == 0 && !cutsceneComidaAtiva) {
                if (dormindo) {
                  passosDormindo++;
                  distDormindo += 8.0f;
                  petX = min(205.0f, petX + 7.0f);
                  petYawAlvo = 0.85f;
                  if (passosDormindo >= 2 || distDormindo >= 16.0f) {
                    dormindo = false;
                    passosDormindo = 0;
                    distDormindo = 0.0f;
                    querendoDormir = false;
                    timerSono = millis();
                  }
                } else {
                  menuSelecionado = proximoMenuQuarto(menuSelecionado);
                  petDestinoX = obterDestinoEstacaoQuarto(menuSelecionado);
                  petAndando = true;
                }
              }
            } else if (cenaAtual == CENA_MAPA) {
              if (animNpcTimer <= 0.0f) avancarParadaIlhaBOOT();
            } else if (cenaAtual == CENA_LOJA) {
              int extra = (lojaAtual == 1 || lojaAtual == 2) ? 2 : 1;
              int totalOpcoes = obterTotalItensLoja() + extra;
              itemSelecionadoLoja = (itemSelecionadoLoja + 1) % totalOpcoes;
            }
          }
        }
      }
    }
  }

  if (estadoBotaoEstavel && !acaoJaExecutadaNoHold) {
    unsigned long duracao = agora - tempoPressionou;
    if (popupFichaAberto) {
      if (duracao >= 3500) {
        acaoJaExecutadaNoHold = true;
        alternarModoDebug();
      }
    } else if (cenaAtual == CENA_MINIGAME && arcadeModo != 0 && !minigameFinalizado) {
      if (duracao >= 1200) {
        acaoJaExecutadaNoHold = true;
        arcadeModo = 0;
        minigameFinalizado = false;
      }
    } else if (duracao >= 400) {
      acaoJaExecutadaNoHold = true;
      executarAcaoMenu();
    }
  }
}

void setup() {
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  pinMode(BTN_BOOT, INPUT_PULLUP);
#if PIN_BTN_ESQ >= 0
  pinMode(PIN_BTN_ESQ, INPUT_PULLUP);
#endif
#if PIN_BTN_DIR >= 0
  pinMode(PIN_BTN_DIR, INPUT_PULLUP);
#endif
#if PIN_BTN_ACAO >= 0
  pinMode(PIN_BTN_ACAO, INPUT_PULLUP);
#endif
#if PIN_BTN_VOLTAR >= 0
  pinMode(PIN_BTN_VOLTAR, INPUT_PULLUP);
#endif
#if PIN_BTN_ABA >= 0
  pinMode(PIN_BTN_ABA, INPUT_PULLUP);
#endif

  randomSeed(esp_random());
  inicializarGotasChuva();

  if (carregarProgresso()) {
    atualizarEstagioERota();
    cenaAtual = CENA_QUARTO;
  } else {
    especiePet = (int)random(0, 5);
    sortearGostosComida();
    sortearVitrineDoDia(sementeLojaDia);
    atualizarEstagioERota();
    batismoFase = 0;
    batismoAnimTimer = 0;
    batismoCursor = 0;
    batismoLen = 0;
    batismoBuffer[0] = '\0';
    cenaAtual = CENA_BATISMO;
  }
  sortearEventosIlha();

  unsigned long agoraIni = millis();
  timerSujeira = agoraIni;
  timerCarinho = agoraIni;
  timerFome = agoraIni;
  timerSono = agoraIni;
  timerCoco = agoraIni;
  timerClima = agoraIni;
  ultimoTickEventos = agoraIni;

  gfx->begin();
}

void atualizarEventosCuidadoQuarto(unsigned long agora) {
  if (ultimoTickEventos == 0) {
    ultimoTickEventos = agora;
    timerSujeira = agora;
    timerCarinho = agora;
    timerFome = agora;
    timerSono = agora;
    timerCoco = agora;
    timerClima = agora;
    return;
  }
  unsigned long dt = agora - ultimoTickEventos;
  ultimoTickEventos = agora;

  // Ciclo automático de horário/clima a cada 120s (120000 ms)
  if (agora - timerClima >= INTERVALO_CLIMA) {
    timerClima = agora;
    climaAtual = (climaAtual + 1) % 4;
  }

  int pers = obterPersonalidadeAtiva();
  unsigned long intvFome = (pers == 3) ? 58500UL : ((pers == 0) ? 121500UL : 90000UL);
  unsigned long intvCarinho = (pers == 2) ? 112500UL : ((pers == 3) ? 99000UL : 45000UL);
  unsigned long intvCoco = (pers == 0) ? (unsigned long)(INTERVALO_COCO * 1.35f) : INTERVALO_COCO;
  unsigned long intvSujeira = (pers == 0) ? 81000UL : 60000UL;
  int limiteSujeiraSeg = (pers == 0) ? 61 : 45;
  unsigned long intvSono = (pers == 3) ? 20000UL : 90000UL;

  bool quartoAtivoAcordado = (cenaAtual == CENA_QUARTO && !dormindo && !popupFichaAberto && !popupArmarioAberto && !transicaoAtiva && !cutsceneComidaAtiva);
  bool petAcordadoLivre = ((cenaAtual == CENA_QUARTO || cenaAtual == CENA_MAPA) && !dormindo && !popupFichaAberto && !popupArmarioAberto && !transicaoAtiva && !cutsceneComidaAtiva);

  // Fome passiva modulada por personalidade (Mimado 0.65x mais rápido, Natureba 1.35x mais resistente)
  if (quartoAtivoAcordado && animBanhoTimer == 0) {
    if (agora - timerFome >= intvFome) {
      timerFome = agora;
      if (fome > 0) fome--;
    }
  } else {
    timerFome += dt;
  }

  // Sinal de sono (Mimado sente vontade de dormir bem mais rápido)
  if (dormindo) {
    querendoDormir = false;
    timerSono = agora;
  } else if (petAcordadoLivre) {
    if (agora - timerSono >= intvSono) {
      querendoDormir = true;
    }
  } else {
    timerSono += dt;
  }

  // Timer lento de cocozinhos no banheiro
  static unsigned long acum3CocosMs = 0;
  if (quartoAtivoAcordado && animBanhoTimer == 0) {
    if (qtdCocos < 3) {
      tempoCom3Cocos = 0;
      acum3CocosMs = 0;
      if (agora - timerCoco >= intvCoco) {
        timerCoco = agora;
        adicionarUmCoco(agora);
      }
    } else {
      timerCoco = agora;
      acum3CocosMs += dt;
      if (acum3CocosMs >= 1000UL) {
        acum3CocosMs -= 1000UL;
        if (acum3CocosMs >= 1000UL) acum3CocosMs = 0;
        tempoCom3Cocos++;
        if (tempoCom3Cocos >= 60) {
          tempoCom3Cocos = 0;
          errosCuidado++;
          if (!modoDebug) atualizarEstagioERota();
        }
      }
    }
  } else {
    timerCoco += dt;
  }

  if (!sujeiraAtiva) {
    if (quartoAtivoAcordado && animBanhoTimer == 0) {
      if (agora - timerSujeira >= intvSujeira) {
        sujeiraAtiva = true;
        sujeiraX = 148.0f;
        tempoComSujeira = 0;
        timerSujeira = agora;
      }
    } else {
      timerSujeira += dt;
    }
  } else {
    if (quartoAtivoAcordado && animBanhoTimer == 0) {
      if (agora - timerSujeira >= 1000UL) {
        timerSujeira += 1000UL;
        if (agora - timerSujeira >= 1000UL) timerSujeira = agora;
        tempoComSujeira++;
        if (tempoComSujeira >= limiteSujeiraSeg) {
          tempoComSujeira = 0;
          errosCuidado++;
          if (!modoDebug) atualizarEstagioERota();
          if (fome > 0) fome--;
        }
      }
    } else {
      timerSujeira += dt;
    }
  }

  if (!pedindoCarinho) {
    if (quartoAtivoAcordado && !sujeiraAtiva && animBanhoTimer == 0 && animCarinho == 0) {
      if (agora - timerCarinho >= intvCarinho) {
        pedindoCarinho = true;
        timerCarinho = agora;
      }
    } else {
      timerCarinho += dt;
    }
  }
}

void atualizarAnimacoesContinuas(float dt) {
  tempoAnim += dt;
  estrelaCadT += dt;
  if (estrelaCadT >= 6.5f) estrelaCadT -= 6.5f;

  // Nuvens deslizando continuamente com wrap suave fora das bordas
  for (int i = 0; i < 5; i++) {
    nuvemMapaX[i] -= nuvemMapaVel[i] * dt;
    if (nuvemMapaX[i] < -44.0f) nuvemMapaX[i] += 332.0f;
  }

  // Pássaros voando continuamente com wrap suave fora das bordas
  for (int b = 0; b < 3; b++) {
    passaroX[b] += passaroVel[b] * dt;
    if (passaroX[b] > 254.0f) passaroX[b] = -14.0f;
  }

  // Chuva contínua na janela do Quarto
  for (int i = 0; i < 10; i++) {
    winGotaY[i] += winGotaVel[i] * dt;
    winGotaX[i] -= winGotaVel[i] * 0.25f * dt;
    if (winGotaX[i] < 0.0f) winGotaX[i] += 56.0f;
    if (winGotaY[i] > 38.0f) {
      winGotaY[i] = 0.0f;
      winGotaX[i] = (float)random(2, 54);
    }
  }

  // Chuva contínua na Ilha (16 gotas independentes)
  for (int i = 0; i < 16; i++) {
    gotaY[i] += gotaVel[i] * dt;
    gotaX[i] -= gotaVel[i] * 0.25f * dt;
    if (gotaX[i] < -6.0f) gotaX[i] += 252.0f;
    if (gotaY[i] > 240.0f) {
      gotaY[i] = -6.0f;
      gotaX[i] = (float)random(6, 250);
    }
  }

  // Timers contínuos da Conchinha e do Visitante NPC na Ilha
  if (animConchaTimer > 0.0f) {
    animConchaTimer -= dt;
    if (animConchaTimer < 0.0f) animConchaTimer = 0.0f;
  }
  if (animNpcTimer > 0.0f) {
    animNpcTimer -= dt;
    if (animNpcTimer <= 0.9f && !npcJaPresenteou) {
      moedas += 20;
      ultimaMoedaGanha = 20;
      animMoeda = 15;
      ganharXP(20);
      if (fome < 4) fome++;
      npcJaPresenteou = true;
      npcPresenteEntregueAnim = true;
      salvarProgresso();
    }
    if (animNpcTimer <= 0.0f) {
      animNpcTimer = 0.0f;
      npcPresenteEntregueAnim = false;
    }
  }

  // Timer continuo da Cutscene de Refeicao (0.0f -> 4.2f)
  if (cutsceneComidaAtiva) {
    tempoCutsceneComida += dt;
    if (tempoCutsceneComida >= 4.2f) {
      cutsceneComidaAtiva = false;
      tempoCutsceneComida = 0.0f;
      comerExpr = 0;
      petEscalaExtra = 1.0f;
      timerFome = millis();

      if (comidaCutsceneId == 2 || comidaCutsceneId == 3 || (comidaCutsceneId >= 10 && comidaCutsceneId <= 15)) {
        pontosDoces += 2;
      } else {
        pontosNatureba += 2;
      }

      if (reacaoComidaTipo == 2) { // AMOU
        fome = 4;
        ganharXP(35);
        moedas += 10;
        ultimaMoedaGanha = 10;
        animMoeda = 15;
        descobriuFavorita = true;
      } else if (reacaoComidaTipo == 3) { // ECA
        if (fome < 4) fome++;
        descobriuOdiada = true;
      } else { // NORMAL
        fome = min(4, fome + 2);
        ganharXP(15);
      }

      reacaoComidaTipo = 0;
      salvarProgresso();
    }
  }
}

unsigned long ultimoFrame = 0;
int contadorPiscar = 0;

void loop() {
  atualizarBotao();

  if (millis() - ultimoFrame > 50) {
    unsigned long agora = millis();
    float dt = (ultimoFrame == 0) ? 0.05f : min(0.1f, (float)(agora - ultimoFrame) * 0.001f);
    ultimoFrame = agora;

    atualizarAnimacoesContinuas(dt);

    int offsetSuave = dormindo ? 0 : (int)(sin(anguloRespiracao) * 3.0);
    anguloRespiracao += 0.25;

    contadorPiscar = (contadorPiscar + 1) % 60;
    bool piscando = (contadorPiscar > 55);

    if (cenaAtual == CENA_BATISMO && batismoFase == 1 && batismoAnimTimer > 0) {
      batismoAnimTimer--;
      if (batismoAnimTimer == 0) {
        batismoFase = 2;
        batismoCursor = 0;
        batismoLen = 0;
        batismoBuffer[0] = '\0';
      }
    }

    if (animBanhoTimer > 0) {
      animBanhoTimer--;
      if (animBanhoTimer == 0) {
        if (sujeiraAtiva) {
          sujeiraAtiva = false;
          tempoComSujeira = 0;
          timerSujeira = agora;
          moedas += 15;
          ultimaMoedaGanha = 15;
          animMoeda = 15;
          ganharXP(25);
          if (fome < 4) fome++;
        } else {
          ganharXP(5);
        }
        petX = banheiraX;
        petYawAlvo = 0.0f;
        animBrilhoBanho = 18;
        salvarProgresso();
      }
    }
    if (animBrilhoBanho > 0) animBrilhoBanho--;

    if (animCarinho > 0) {
      animCarinho--;
      if (animCarinho == 0) {
        pedindoCarinho = false;
        timerCarinho = agora;
        moedas += 10;
        ultimaMoedaGanha = 10;
        animMoeda = 15;
        ganharXP(20);
        if (fome < 4) fome++;
        salvarProgresso();
      }
    }
    if (animMoeda > 0) animMoeda--;
    if (animFelizLoja > 0) animFelizLoja--;
    if (animMsgLoja > 0) animMsgLoja--;
    if (animLevelUp > 0) animLevelUp--;
    if (animLimpaCocoTimer > 0) animLimpaCocoTimer--;

    atualizarEventosCuidadoQuarto(agora);
    atualizarFisicaPet25D(dt);

    if (transicaoAtiva) {
      transicaoFrame++;
      if (transicaoFrame == 6) {
        if (transicaoTipo == TRANS_CENA) {
          if (transicaoCenaAlvo == CENA_MINIGAME) {
            iniciarMinigame();
          } else {
            cenaAtual = transicaoCenaAlvo;
            if (cenaAtual == CENA_LOJA) {
              lojaAtual = transicaoLojaAlvo;
              abaLoja = 0;
              itemSelecionadoLoja = 0;
              animMsgLoja = 0;
              animFelizLoja = 0;
            }
          }
        } else if (transicaoTipo == TRANS_ABRIR_FICHA) {
          popupFichaAberto = true;
        } else if (transicaoTipo == TRANS_FECHAR_FICHA) {
          popupFichaAberto = false;
        } else if (transicaoTipo == TRANS_ABRIR_ARMARIO) {
          indiceArmario = 0;
          popupArmarioAberto = true;
        } else if (transicaoTipo == TRANS_FECHAR_ARMARIO) {
          popupArmarioAberto = false;
        }
      }
    }

    if (cenaAtual == CENA_BATISMO) {
      renderizarBatismo(piscando);
    } else if (cenaAtual == CENA_QUARTO) {
      renderizarQuadroCompleto(piscando, offsetSuave);
    } else if (cenaAtual == CENA_MAPA) {
      renderizarMapa(piscando);
    } else if (cenaAtual == CENA_MINIGAME) {
      atualizarMinigame(dt);
      renderizarMinigame(piscando);
    } else {
      renderizarLoja();
    }

    if (transicaoAtiva) {
      desenharTransicao(transicaoFrame);
      if (transicaoFrame >= 12) {
        transicaoAtiva = false;
        transicaoFrame = 0;
        transicaoTipo = TRANS_NENHUMA;
      }
    }

    gfx->flush();
  }
}

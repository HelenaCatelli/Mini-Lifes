#pragma once

const int TOTAL_COMIDAS = 20;

// Paleta kawaii/Sanrio com pares de preenchimento + contorno colorido por material (SEM preto!)
static const uint16_t PALETA_COMIDA_AZ[26] PROGMEM = {
  0x8F1F, // A: Vidro / Taça / Prato azul claro (#8FE0FF)
  0x345B, // B: Contorno Azul (#3088D8)
  0xFFDD, // C: Creme / Chantilly / Arroz sombra (#FFF8EC)
  0xD9D1, // D: Contorno Rosa (#D83888)
  0x6F10, // E: Verde menta/vivo (#6CE080)
  0x23E8, // F: Contorno Verde (#207C44)
  0xFD48, // G: Dourado / Laranja quente (#FFAA44)
  0xD3C7, // H: Caramelo / Assado médio (#D47838)
  0x8C55, // I: Contorno Branco / Chantilly / Prato (#8C8AA8)
  0x0000, // J: (não utilizado)
  0x81E3, // K: Contorno Marrom quente (#843C18)
  0xBC5E, // L: Lilás pastel (#B888F0)
  0x4944, // M: Chocolate escuro / Alga nori / Café fundo (#4C2820)
  0x0000, // N: (não utilizado)
  0x0000, // O: (não utilizado)
  0xFCB9, // P: Rosa pastel (#FF94CC)
  0xA8C6, // Q: Contorno Vermelho (#A81834)
  0xFA0B, // R: Vermelho vivo (#FF4058)
  0x0000, // S: (não utilizado)
  0x0000, // T: (não utilizado)
  0x69D5, // U: Contorno Roxo (#6838A8)
  0x0000, // V: (não utilizado)
  0xFFFF, // W: Branco puro (#FFFFFF)
  0x0000, // X: (não utilizado)
  0xFF2D, // Y: Amarelo manteiga (#FFE468)
  0x0000  // Z: (não utilizado)
};

const char SPRITES_COMIDAS[TOTAL_COMIDAS][16][17] PROGMEM = {
  // 0: MORANGO (folha verde E/F + morango vermelho R/Q + brilho W + sementes Y)
  {
    "......FFFF......",
    "....FFEEEEFF....",
    "...FEFEEFEFEF...",
    "..FFEEEEEEEEFF..",
    "..QRRRREEERRRQ..",
    ".QRWWPRRRRRRRRQ.",
    ".QRWRRYRRRRYRRQ.",
    ".QRRRRRRRRRRRRQ.",
    "..QRRRYRRRYRRQ..",
    "..QRRRRRRRRRRQ..",
    "...QRYRRRRYRQ...",
    "...QRRRRRRRRQ...",
    "....QRRRRRRQ...." ,
    ".....QRRRRQ.....",
    "......QQQQ......",
    "................"
  },
  // 1: ONIGIRI (arroz W/C contorno cinza-lavanda I + alga nori M bordada em verde F)
  {
    "................",
    "......IIII......",
    ".....IWWWWI.....",
    "....IWWWCWWI....",
    "...IWWWWWWWWI...",
    "...IWWCWWWWCI...",
    "..IWWWWWWWWWWI..",
    "..IWCWWWWWWCWI..",
    ".IWWWWFFFFWWWWI.",
    ".IWWWFMFFMFWWWI.",
    ".ICCCFMFFMFCCCI.",
    ".ICCCFMMMMFCCCI.",
    "..IIIIFFFFIIII..",
    ".....IIIIII.....",
    "................",
    "................"
  },
  // 2: PUDIM (pudim Y/G + calda H/M contorno marrom K + pratinho C/A contorno azul B)
  {
    "................",
    ".....KKKKKK.....",
    "....KHHHHHHK....",
    "...KHWGGGGGHK...",
    "...KHHMMMMHHK...",
    "...KYGYYYYGYK...",
    "..KYYYYYYYYGGK..",
    "..KYWYYYYYYGGK..",
    "..KYYYYYYYYGGK..",
    "..KYYYYYYGGGGK..",
    ".BCCCCCCCCCCCCB.",
    ".BWWWWWWWWWWWWB.",
    ".BAWAAAAAAAAAAB.",
    "..BBBBBBBBBBBB..",
    "................",
    "................"
  },
  // 3: PARFAIT (cereja R/Q + chantilly W/I + sorvete P/D + taça azul A/B)
  {
    "......QQQQ......",
    ".....QRRRRQ.....",
    ".....QRWWRQ.....",
    "....IIWWWWII....",
    "...IWWCCCCWWI...",
    "...DPPPPPPPPD...",
    "..DPPPPWWPPPPD..",
    "..DPPPPPPPPPPD..",
    "..BWWWWWWWWWWB..",
    "...BAPPPPPPPB...",
    "...BAWAAAAWAB...",
    "....BAWAAWAB....",
    ".....BBWWBB.....",
    "......BWWB......",
    "....BBWWWWBB....",
    "...BBBBBBBBBB..."
  },
  // 4: LAMEN (hashi K + borda creme I + macarrão Y/G, naruto P/D, cebolinha E + tigela L/U)
  {
    ".........KKKKK..",
    "....IIIIIII.....",
    "...ICCCCCCCCI...",
    "..ICYWYYWYYECI..",
    "..IYYGYGYYPDPI..",
    ".UYYYYEFYYYYYYU.",
    ".UGYYYFEYYYYYGU.",
    ".ULLLLLLLLLLLLU.",
    ".ULPLLLLLLLLLPU.",
    "..ULLLLLLLLLLU..",
    "..ULLLLLLLLLLU..",
    "...ULLLLLLLLU...",
    "....UUUUUUUU....",
    ".....UUUUUU.....",
    "................",
    "................"
  },
  // 5: CURRY (prato branco-azul W/A/B + arroz W/C + molho H/G/K com legumes Y/R/E)
  {
    "................",
    "....BBBBBBBB....",
    "..BBWWWWWWWWBB..",
    ".BWWWWWCCHHHHHB.",
    ".BWWCWWCHHYGHHB.",
    ".BWWWWWCCHRGHKB.",
    ".BWCWWCCHHEGHKB.",
    ".BCCCCCCHHGHHKB.",
    ".BAAACCCCHHHHKB.",
    "..BBAAAAHHHHBB..",
    "...BBBBBBBBBB...",
    "....BAAAAAAB....",
    ".....BBBBBB.....",
    "................",
    "................",
    "................"
  },
  // 6: SUSHI (2 makis nori M contorno verde F + arroz W + salmão/abacate P/G/E + tábua G/H/K)
  {
    "................",
    "...FFFF..FFFF...",
    "..FMMMMFFMMMMF..",
    "..FMWWWFFWWWMF..",
    "..FMWGPFFWEGMF..",
    "..FMWGGFFWEEMF..",
    "..FMWWWFFWWWMF..",
    "..FMMMMFFMMMMF..",
    ".KGGGGGGGGGGGGK.",
    ".KGGWGGGGGGGGGK.",
    ".KHHHHHHHHHHHHK.",
    ".KKHKKKKKKKKHKK.",
    "..KK........KK..",
    "................",
    "................",
    "................"
  },
  // 7: BURGER (pão G/H/K + gergelim W + alface E/F + queijo Y/G + carne M/H/K)
  {
    "................",
    "....KKKKKKKK....",
    "...KGGGGGGGGK...",
    "..KGGWGGGGWGGK..",
    "..KGGGGGGGGGGK..",
    ".FEEEEFEEFEEEEF.",
    ".KYYYYYYYYYYYYK.",
    "..KYYGYYYYGYYK..",
    "..KHMMMMMMMMHK..",
    "..KMMMMMMMMMMK..",
    ".KGGGGGGGGGGGGK.",
    ".KHHHHHHHHHHHHK.",
    "..KKKKKKKKKKKK..",
    "................",
    "................",
    "................"
  },
  // 8: BATATA (fritas Y/G contorno marrom K + caixinha vermelha R contorno Q)
  {
    "................",
    "...KK.KKKK.KK...",
    "..KYKKYGGYKGYK..",
    "..KYGKYGYKYGYK..",
    "..KYGKYGYKYGYK..",
    "..QRRRRYYRRRRQ..",
    "..QRRRRRRRRRRQ..",
    "..QRRRWYYWRRRQ..",
    "..QRRRYGGYRRRQ..",
    "..QRRRRYYRRRRQ..",
    "...QRRRRRRRRQ...",
    "...QRRRRRRRRQ...",
    "....QQQQQQQQ....",
    "................",
    "................",
    "................"
  },
  // 9: PIZZA (borda assada G/H contorno marrom K + queijo Y/W + pepperoni R/Q + manjericão E)
  {
    "................",
    "....KKKKKKKK...." ,
    "...KGGGGGGGGK...",
    "...KHHHHHHHHK...",
    "....KYYRRYYK....",
    "....KYWQRYRK...." ,
    ".....KYYYYK.....",
    ".....KYRRYK.....",
    "......KYEK......",
    "......KYYK......",
    ".......KK.......",
    "................",
    "................",
    "................",
    "................",
    "................"
  },
  // 10: BOLO (morango R/Q/E/F + chantilly W/C/I + cobertura rosa P/D + massa G/H/K + prato W/A/B)
  {
    "................",
    "......QQQQ......",
    ".....QRRRRQ.....",
    ".....QRWWEF.....",
    "...IIWWWWWWII...",
    "..IWWWWWWWWWWI..",
    ".ICCCCCCCCCCCCI.",
    ".DPPPPPPPPPPPPD.",
    ".KGGGGGGGGGGGGK.",
    ".DPPPPPPPPPPPPD.",
    ".KHHHHHHHHHHHHK.",
    ".BBBBBBBBBBBBBB.",
    "..BWWWWWWWWWWB..",
    "...BBBBBBBBBB...",
    "................",
    "................"
  },
  // 11: WAFFLE (disco baixo/inclinado G/H grid nítido + manteiga Y/W contorno K + pratinho W/A/B)
  {
    "................",
    "................",
    "................",
    "................",
    "....KKKKKKKK....",
    "...KGGHGGHGGK...",
    "..KHHHYWWYHHHK..",
    "..KGGHYYYYHGGK..",
    "..KHHHYGGYHHHK..",
    "..KGGHGGGGHGGK..",
    ".BBWWWWWWWWWWBB.",
    ".BAWWWWWWAAAAAB.",
    "..BBBBBBBBBBBB..",
    "................",
    "................",
    "................"
  },
  // 12: TORTA (borda dourada ondulada G/H/K + recheio roxo-amora L/U brilho W + forminha W/A/B)
  {
    "................",
    "................",
    "................",
    "................",
    "....KKKKKKKK....",
    "..KKGGGGGGGGKK..",
    ".KGGULLWLLUUGGK.",
    ".KHULLLLLLLLUHK.",
    ".KGUUULLLLUUUGK.",
    ".KGHGHGHGHGHGHK.",
    ".BWWWWWWWWWWWWB.",
    "..BAWWWWWWWWAB..",
    "...BBBBBBBBBB...",
    "................",
    "................",
    "................"
  },
  // 13: MUFFIN (topo dourado G contorno K + gotas M + forminha rosa P/W 100% simétrica contorno D)
  {
    "................",
    ".....KKKKKK.....",
    "...KKGGGGGGKK...",
    "..KGGWGGMGGGGK..",
    "..KGGGGGGGGMGK..",
    ".KGGMGGGGGGGGGK.",
    ".KKKKKKKKKKKKKK.",
    "..DPPPWPPWPPPD..",
    "..DPPPDPPDPPPD..",
    "...DPPDWWDPPD...",
    "...DPPDPPDPPD...",
    "....DPPPPPPD....",
    ".....DDDDDD.....",
    "................",
    "................",
    "................"
  },
  // 14: PIRULITO (círculo simétrico espiral rosa/amarelo/azul contorno D/B + palito W contorno I)
  {
    ".....DDDDDD.....",
    "...DDPPPPPPBB...",
    "..DPYYYYYYYYAB..",
    "..DPYAAAAAAWPB..",
    "..DPYAPPPPAWPB..",
    "..DPYAPWWYAPPB..",
    "..DPYAPYYPPAPB..",
    "..DPYAAAAAAAAB..",
    "..DPYYYYYYYYAB..",
    "...DDPPPPPPBB...",
    ".....DDDDDD.....",
    "......IWWI......",
    "......IWWI......",
    "......IWWI......",
    "......ICCI......",
    "......IIII......"
  },
  // 15: CAFE (vapor W/C + xícara creme C/W contorno I + café M/H + pires branco/azul B)
  {
    ".....W....W.....",
    "......C..C......",
    "..IIIIIIIIII....",
    ".ICMMMMMMMMCI...",
    ".ICMWWMMMMMCI...",
    ".ICCCCCCCCCCII..",
    ".ICWCCCCCCPICCI.",
    ".ICCCCCCCCCICCI.",
    "..ICCCCCCCCCII..",
    "..ICCCCCCCCI....",
    ".BBWWWWWWWWWWBB.",
    ".BAWWWWWWAAAAAB.",
    "..BBBBBBBBBBBB..",
    "................",
    "................",
    "................"
  },
  // 16: TACO (alface E/F + tomate R/Q + carne M + casca dourada Y/G/H contorno K)
  {
    "................",
    "................",
    "....FFQQQQFF....",
    "...FEERRRRREF...",
    "..FEEMMYRRMMEF..",
    ".KYYYYYYYYYYYYK.",
    ".KYWYYYYYYYYGGK.",
    ".KYYYYGGGGGGGGK.",
    ".KGGGGGHHHHGGGK.",
    "..KHHHHHHHHHHK..",
    "..KHHHHHHHHHHK..",
    "...KKKKKKKKKK...",
    "................",
    "................",
    "................",
    "................"
  },
  // 17: OVO FRITO (prato branco/azul A/B + clara fofinha W/C contorno I + gema única Y/G brilho W)
  {
    "................",
    "................",
    "....BBBBBBBB....",
    "..BBAAAAAAAABB..",
    ".BAAIIIIIIIIAAB.",
    ".BAIWWWWWWWWIAB.",
    ".BAIWWWYYWWWCIB.",
    ".BIWWWYWYGWWWIB.",
    ".BIWWWYGGGWWWIB.",
    ".BAIIWWGGWWWCIB.",
    "..BAIIIIIIIIAB..",
    "..BBAAAAAAAABB..",
    "....BBBBBBBB....",
    "................",
    "................",
    "................"
  },
  // 18: ESPAGUETE (massa Y/G contorno K + molho R/Q + manjericão E + carne M + tigela W/A/B)
  {
    "................",
    "................",
    ".....KKKKKK.....",
    "...KKYYYYYYKK...",
    "..KYQRRRRRRQYK..",
    "..KYRWRRRWRRYK..",
    "..KYRMMRREMMRK..",
    ".KYYYYQRRQYYYYK.",
    ".KYYGGYYYYGGYYK.",
    ".BWWWWWWWWWWWWB.",
    ".BAAAAAAAAAAAAB.",
    "..BBBBBBBBBBBB..",
    "................",
    "................",
    "................",
    "................"
  },
  // 19: SOPA (2 pontinhos vapor W + colherinha I/W + tigela creme/laranja C/G contorno K + sopa Y/R/E)
  {
    ".....W....W..II.",
    "............IWWI",
    ".....KKKKKKKIWI.",
    "..KKKCCGGGGGKII.",
    ".KCCGGYRERGGCCK.",
    ".KCCGYGGYGGYCCK.",
    "..KKCCCCCCCCCKK.",
    ".KGGGGGGGGGGGGK.",
    ".KGWGGGGGGGGGGK.",
    "..KGGGGCCGGGGK..",
    "..KGGGCCCCGGGK..",
    "...KGGGGGGGGK...",
    "....KKKKKKKK....",
    "................",
    "................",
    "................"
  }
};

void desenharSpriteComida(int id, int x, int y, int escala) {
  if (id < 0 || id >= TOTAL_COMIDAS) id = 0;
  for (int lin = 0; lin < 16; lin++) {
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

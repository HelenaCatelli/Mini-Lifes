# Mini Lifes

Bichinho virtual portátil em pixel art *kawaii* com estética estilo Nintendo DS / Precure e contornos coloridos por material, desenvolvido em C++ para hardware embarcado **ESP32-C3**.

## Hardware
- **Placa:** ESP32-2424S012 (ESP32-C3)
- **Tela:** Display IPS redondo 240×240 RGB565 (controlador GC9A01 via Arduino_GFX com `Arduino_Canvas` para zero flicker)
- **Alimentação:** Bateria LiPo portátil com suporte a botões físicos dedicados e botão `BOOT` (GPIO 9)

## Principais Funcionalidades
- **5 Espécies 2.5D Expressivas:** Foca, Gato, Axolote, Coelho Lop e Sapo, com rotação suave em eixo Y (`petYaw`), animação *squash & stretch*, piscar, bochechas, evolução em 3 estágios (`BEBE`, `CRIANCA`, `ADULTO`) e 4 rotas de personalidade (`NATUREBA`, `DOCE IDOL`, `REBELDE`, `MIMADO`).
- **Casa 2.5D (Quarto & Banheiro):** Perspectiva de 1 ponto com rolagem contínua de câmera entre o Quarto e o Banheiro, janela dinâmica para 4 climas/horários (*Dia, Pôr do Sol, Noite, Chuva*) e Banheiro com 8 slots personalizáveis + animação de banho e limpeza.
- **Mini Ilha Explorável:** Mundo *rolling* horizontal com casa, lojas, Arcade, conchinha premiada e amigo visitante NPC.
- **20 Comidas em `PROGMEM`:** Sprites 16×16 e cutscene *close-up* estilo *Tomodachi Life* com gostos sorteados por save e reações animadas (`NHAM!`, `AMOU!!`, `ECA!!`).
- **Loja Rotativa Diária + Inventário:** Banco centralizado em `PROGMEM` com vitrine determinística diária (`sortearVitrineDoDia`), selos de raridade (*Comum, Raro, Especial*), abas `LOJA` / `MEUS`, móveis expansíveis para a Sala e roupas na Boutique — tudo persistido na Flash via bitmasks `uint32_t` (`Preferences`).
- **Arcade (Minigames):** *Chuva de Estrelas* e *Palco Idol* com recompensas em moedas e XP.

## Simulador Web (`preview.html`)
O projeto conta com um simulador fiel 240×240 em HTML5 Canvas para testes rápidos sem gravar a placa:
1. Abra o arquivo `preview.html` diretamente no navegador (duplo clique ou servidor local).
2. Alterne entre **Modo Jogável** (carcaça portátil com botões táteis `◀`, `●`, `▶`, `↩` e atalhos `⬅️`/`➡️`, `Espaço`/`Enter`, `Esc`) e **Modo Debug** (teleporte de cenas, troca de espécie/clima/personalidade, atalhos de loja e testes de save) usando a barra no topo ou as teclas **`D`** / **`F2`**.

## Arquitetura Modular
- `TamaSate.ino` — Loop principal, física 2.5D, entrada dos botões e temporizadores de cuidado/eventos.
- `tipos.h` — Tipos e structs base (`Cena`, `TipoTransicao`, `ItemArmario`).
- `estado.h` — Configuração de pinos, canvas `gfx`, paleta RGB565 e variáveis globais de estado.
- `catalogo.h` — Banco de dados em `PROGMEM`, filtros ativos, leitura segura via `memcpy_P` e motor determinístico da vitrine diária.
- `pets.h` — Renderizador 2.5D multi-espécies, roupas paramétricas, expressões, ovo mágico e tela de nascimento.
- `cenarios.h` — Quarto/Banheiro 2.5D, móveis paramétricos, animações de banho/cutscene e cenários da Mini Ilha.
- `sprites_comidas.h` — Catálogo de 20 comidas 16×16 em `PROGMEM`, preços e paleta dedicada.
- `menus.h` — Batismo de nome, Ficha do Pet, Popup Armário e interface completa das Lojas (Vitrine + Meus Itens).
- `minigame.h` — Arcade (*Chuva de Estrelas* e *Palco Idol*).
- `save.h` — Persistência em Flash NVS via `Preferences`.
- `preview.html` — Simulador web sincronizado 1:1 com o firmware.

## Próximos Passos (Roadmap)
- **Case Impressa em 3D:** Gabinete portátil sob medida com botões físicos dedicados (`◀`, `●`, `▶`, `↩`, `Aba`).
- **Sincronização Wi-Fi:** Atualização automática da semente diária da loja via NTP, clima em tempo real e catálogo em JSON/LittleFS.
- **Modo Standby:** Gerenciamento de energia (*Deep/Light Sleep*) no ESP32-C3 para maior autonomia de bateria.

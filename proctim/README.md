# Proctim — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 344 da frente ZX 81 - MC 1000. No laboratório
fotográfico, acerte o tempo de cada etapa do processo —
revelar, parar, fixar e lavar — antes que a luz vaze e
vele a foto.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Ass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 distinta confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Proctim**, type-in **ZX81** de **Peter Coupe**;
- revista ***ZX Computing***, edição de **fevereiro/março
  de 1983** (nº 5), página **27**, na seção **ZX81
  Domestic**;
- o corpo da edição foi conferido: o programa usa o ZX81
  como temporizador de processo para o laboratório
  fotográfico (darkroom), com etapas de tempos diferentes
  e leitura gráfica do tempo — não é Spectrum nem ZX80.

Anti-duplicado: slug `proctim`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-fox-ass/` foi renomeada para
`proctim/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública (temporizador de processo fotográfico), com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 etapas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada foto tem **4 etapas** na ordem: **REVELAR** (base
  90 s), **PARAR** (30 s), **FIXAR** (120 s) e **LAVAR**
  (180 s), tempos-base a 20 °C mostrados no painel junto
  com a temperatura, a diluição e a foto/etapa (`F1 E1/4`).
- **O/P** e **A/Z** movem o cursor entre os 4 cartões de
  tempo e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Fácil:** sempre 20 °C e diluição 1+1 — o tempo certo é
  o próprio tempo-base. **Normal:** a temperatura é 16, 18,
  22 ou 24 °C e cada 2 °C muda o tempo em 10% (frio
  aumenta, calor diminui). **Difícil:** além da temperatura,
  a diluição pode ser 1+3, que dobra o tempo.
- Os cartões errados ficam a 10% do tempo-base do certo.
  Acerto vale 50 pontos mais 25 por nível mais os segundos
  restantes do relógio da etapa, com **+50 ao fechar a
  foto** na quarta etapa. Erro ou tempo esgotado custa uma
  vida, mostra o tempo certo (`ERA 108S`) e repete a etapa.
- Um **vazamento de luz** cruza o topo do laboratório de
  tempos em tempos e rouba 5 s do relógio; a pinça anda
  sobre as bandejas e a imagem aparece no papel etapa a
  etapa. A bandeja da etapa atual é vermelha, as já feitas
  ficam verdes.
- **Cota:** 8 etapas (padrão, 2 fotos) ou 12 (3 fotos).
  São 3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, etapas/cota, vidas e o relógio
  da etapa; as linhas de informação mostram a etapa e o
  tempo-base (`REVELAR 90S`) e as condições (`20C 1+1 F1
  E1/4`).

## Adaptações declaradas

- Do original vêm o título, o tema do temporizador de
  processo do laboratório e as etapas com tempos
  diferentes; as 4 etapas fixas com tempos-base, a
  correção por temperatura e diluição, os cartões de
  tempo, o vazamento de luz que rouba 5 s, a cota de
  8/12 etapas, níveis, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta —
  o utilitário vira jogo.
- Controles do MC-1000 (O/P e A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/proctim.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `proctim.wav` / `proctim.cas` | `proctim-basic.wav` / `proctim-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `proctim-mono.wav` / `proctim-mono.cas` | `proctim-mono-basic.wav` / `proctim-mono-basic.cas` |
| SG6 em blocos | `proctim-sg6.wav` / `proctim-sg6.cas` | `proctim-sg6-basic.wav` / `proctim-sg6-basic.cas` |

Na CG6, laboratório azul, papel, bandejas, pinça e textos
amarelos, ampliador, imagem e luz de segurança vermelhos,
líquidos e bancada verdes. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `proctim` | `$36A5` |
| `proctim-basic` | `$3883` |
| `proctim-mono` | `$3646` |
| `proctim-mono-basic` | `$3824` |
| `proctim-sg6` | `$3581` |
| `proctim-sg6-basic` | `$375F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e cartão certo, acerta as 8 etapas da cota pelo
  teclado (com erro, vida extra na metade e bônus), tempo
  esgotado, pausa, cota 12, nível difícil e partida pelo
  joystick 1 até a derrota:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

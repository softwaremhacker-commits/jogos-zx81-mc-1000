# Slot/Fruit Machines — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 409 da frente ZX 81 - MC 1000. Leia a aposta e o
multiplicador da combinação de frutas e escolha, entre quatro
cartões, o prêmio certo da máquina.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wheelwrights
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi substituído por
um programa ZX81 confirmado ainda não convertido:

- **Slot/Fruit Machines**, de **Tim Hartnell**, em **Making
  the Most of Your ZX81** (Reston, **1981**), página **43**;
- o sumário da edição confere título e página, num livro de
  programas type-in para o ZX81.

Anti-duplicado: slug `slot-fruit-machines`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes com e sem
hífen, com espaço, com barra e tudo junto — livres, e
distinto de **Slot Machine** e de **Fruit Machine**, já
convertidos de outras fontes. Candidatos descartados:
**About this Book** (Computer Spacegames, Usborne, 1982,
p. 2) foi reivindicado por uma irmã da sequência 409;
**Space Rescue** (idem, p. 26) já foi convertido de outra
fonte; **Days of Our Lives**, **Moving Graphics** e
**Labyrinth**, do mesmo livro de Hartnell, já foram
convertidos. As irmãs da sequência 409 reivindicaram
`about-this-book`, `typing-in-the-programs` e
`playing-the-games`, sem colisão com este. A pasta reservada
`cogitado-wheelwrights-apprentice-rat/` foi renomeada para
`slot-fruit-machines/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 prêmios), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada giro mostra a combinação numerada (10, 20, 30) e
  **quatro cartões** com números: um é o prêmio certo
  (aposta × multiplicador) e três são distratores. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- São **7 combinações** em ciclo: trinca (aposta 5 × 10 = 50),
  par (2 × 3 = 6), duas cerejas (5 × 2 = 10), limão
  (ficha 4 × 5 = 20), uva (3 × 8 = 24), BAR (2 × 20 = 40) e
  sete da sorte (2 × 15 = 30). A ajuda resume a tabela.
- **Nível fácil:** 20 s por giro e distratores longe.
  **Normal:** 15 s. **Difícil:** 10 s e distratores perto.
- Acertar vale **100 + 5 por segundo restante + 10 da
  sequência** (uva e sete dão 50 a mais); errar ou deixar o
  tempo acabar custa uma vida e mostra o prêmio certo
  (“ERA …”).
- **Cota:** 6 prêmios (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, prêmios/cota e vidas, o número do
  giro, o tempo e a sequência (`GIRO2 T19 SER1`).

## Adaptações declaradas

- A tabela de prêmios e as sete combinações são próprias, em
  pt-BR sem acentos; do programa original vêm o tema da
  máquina caça-níqueis de frutas do ZX81 e o espírito de
  conferir a combinação contra a tabela. O sinal de vezes vai
  como “X”, pois a fonte de blocos não tem “*”.
- Cartões de prêmio, relógio por giro, pontos, vidas, cota
  e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/slot-fruit-machines.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `slot-fruit-machines.wav` / `.cas` | `slot-fruit-machines-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `slot-fruit-machines-mono.wav` / `.cas` | `slot-fruit-machines-mono-basic.wav` / `.cas` |
| SG6 em blocos | `slot-fruit-machines-sg6.wav` / `.cas` | `slot-fruit-machines-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, combinação e cartões vermelhos, placar e
mensagens amarelos. Na RG6, tudo preto sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (placar, tempo,
  cartões) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `slot-fruit-machines` | `$31FE` |
| `slot-fruit-machines-basic` | `$33DC` |
| `slot-fruit-machines-mono` | `$3221` |
| `slot-fruit-machines-mono-basic` | `$33FF` |
| `slot-fruit-machines-sg6` | `$33A2` |
| `slot-fruit-machines-sg6-basic` | `$3580` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a coerência aposta × multiplicador = prêmio de cada combinação,
  acerta até a cota de 6 pelo teclado, pausa/recomeça/título,
  cota 10, nível normal e derrota pelo joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

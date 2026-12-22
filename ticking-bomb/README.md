# Ticking Bomb — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 556 da frente ZX 81 - MC 1000. A bomba tiquetaqueia
no centro da tela: leia a pista do manual e corte o fio certo
antes que o relógio — e a faísca — acabem com você.

## Origem e troca declarada

O cogitado reservado da sequência era **“Sweethomemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Ticking Bomb**, de **Mark Howlett**, type-in para **ZX81**
  em ***Home Computing Weekly*** nº **106**, **2 de abril de
  1985**, p. **33**;
- a confirmação vem do índice de type-ins da revista
  (lista CSV publicada no fórum World of Spectrum), que
  registra data, edição, página, autor e máquina ZX81 —
  não Spectrum nem ZX80.

Anti-duplicado: slug `ticking-bomb`, título, variantes e
fonte+edição+página conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/` — livres (Darts Scoreboard e
outros da mesma lista foram descartados por colisão de
família). A pasta reservada
`cogitado-sweethomemen-apprentice-rat/` foi renomeada para
`ticking-bomb/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 bombas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada bomba mostra quatro **cartões de fio** (VERM, AZUL,
  VERD, AMAR) e a **pista do manual** no topo. **O/P** e
  **A/Z** movem o cursor e **M** (ou fogo) corta o fio. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** o manual diz a cor (“CORTE VERMELHO”),
  30 s por bomba. **Normal:** cor de associação (“COR DE
  SANGUE/CEU/GRAMA/SOL”), 25 s. **Difícil:** o manual elimina
  três cores (“NAO AZUL NEM VERD NEM AMAR”), 20 s.
- Cortar certo vale **50 + 25 por nível + segundos
  restantes**; fio errado ou tempo esgotado custa uma vida e
  mostra o fio certo (“ERA …”).
- A **faísca** cruza o topo de tempos em tempos (aviso
  “FAISCA VEM!”); se chegar ao detonador antes do corte,
  rouba **5 s** do relógio.
- **Cota:** 6 bombas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.

## Adaptações declaradas

- Do título vêm a bomba com relógio e a urgência de desarmar;
  fios coloridos, pista do manual nos três níveis, faísca que
  rouba tempo, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente. Desenho próprio, textos em pt-BR sem
  acentos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/ticking-bomb.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ticking-bomb.wav` / `ticking-bomb.cas` | `ticking-bomb-basic.wav` / `ticking-bomb-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ticking-bomb-mono.wav` / `ticking-bomb-mono.cas` | `ticking-bomb-mono-basic.wav` / `ticking-bomb-mono-basic.cas` |
| SG6 em blocos | `ticking-bomb-sg6.wav` / `ticking-bomb-sg6.cas` | `ticking-bomb-sg6-basic.wav` / `ticking-bomb-sg6-basic.cas` |

Na CG6, fundo azul, bomba vermelha, fios coloridos, caixote e
chão verdes, detonador amarelo. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ticking-bomb` | `$3687` |
| `ticking-bomb-basic` | `$3865` |
| `ticking-bomb-mono` | `$3616` |
| `ticking-bomb-mono-basic` | `$37F4` |
| `ticking-bomb-sg6` | `$361A` |
| `ticking-bomb-sg6-basic` | `$37F8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/fio certo, espera a faísca cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 bombas pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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

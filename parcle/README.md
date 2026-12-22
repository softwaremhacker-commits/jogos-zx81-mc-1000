# Parcle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 442 da frente ZX 81 - MC 1000.
Limpar só um pedaço da tela: sorteada a
linha de início, o jogador escolhe entre
quatro cartões quantas casas a rotina
varre, quantos 118 ficam ou quantos
zeros são gravados, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Strikers Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **Parcle**, type-in TS1000/ZX81 na revista
  **SYNC**, vol. 4, nº 2, março/abril de
  **1984**, página **95** (autor não consta
  na página do catálogo Timex/Sinclair
  Computers);
- a descrição pública diz: rotina em código
  de máquina para limpar só parte da tela,
  a partir da posição do PRINT AT, varrendo
  o arquivo de tela, preservando o 118 de
  fim de linha e gravando zero nas demais
  casas; não é programa só de Spectrum nem
  de ZX80.

Anti-duplicado: slug `parcle`, título e fonte
revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen — livres (SYNC v4n2 p. 95 sem uso
anterior; Boule, da mesma edição, p. 82, e
The Circle Game, pp. 46–54, são outros
títulos já convertidos).

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada sorteia uma **linha inicial de 4
  a 18** (de 24) e um dos **3 tipos** de
  pergunta: casas a varrer até o fim
  ((24−linha)×33), 118 que ficam (24−linha)
  ou zeros gravados ((24−linha)×32). A tela
  mostra o jogo em cima, o marcador
  `>LINHA N DE 24` e a dica `32+1=33 CASAS`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com valores embaralhados e
  distratores vizinhos pelo passo do tipo
  (33, 1 ou 32); **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e
  mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de zeros e nas linhas
  de 14 em diante. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O programa original é um utilitário: rotina
  em código de máquina chamada por USR que
  limpa a tela da posição do PRINT AT até o
  contador dado, preservando os 118 e
  gravando o caractere do registrador E
  (zero, no exemplo). Virou partida solo
  curta: quiz de 4 cartões sobre a varredura
  (casas, 118 preservados, zeros), com
  níveis, tempo, vidas, cota, pontos e bônus
  do padrão da frente. Do original vêm a
  limpeza parcial a partir de uma linha, o
  118 intocado e o zero nas demais casas; a
  conta usa a tela cheia de 24 linhas × 33
  casas (32 + o 118).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/parcle.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `parcle.wav` / `.cas` | `parcle-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `parcle-mono.wav` / `.cas` | `parcle-mono-basic.wav` / `.cas` |
| SG6 em blocos | `parcle-sg6.wav` / `.cas` | `parcle-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `parcle` | `$307D` |
| `parcle-basic` | `$325B` |
| `parcle-mono` | `$30A0` |
| `parcle-mono-basic` | `$327E` |
| `parcle-sg6` | `$3221` |
| `parcle-sg6-basic` | `$33FF` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a linha inicial e o tipo da
  pergunta, recalcula o valor certo
  ((24−linha)×33, 24−linha ou (24−linha)×32),
  confere distratores distintos e positivos,
  move o cursor 2×2 nos quatro sentidos,
  confirma o certo até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota
  por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

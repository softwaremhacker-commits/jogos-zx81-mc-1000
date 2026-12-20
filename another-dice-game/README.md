# Another Dice Game — ZX81 → CCE MC-1000

Sequência 126 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada

O cogitado era **Mille Bornes**, mas não
há edição ZX81/TS1000 confirmada: nas
buscas (NVG/WOS, INDEX TSLIB/NVG,
Sinclair Library, Timex/Sinclair
Computers, zx81stuff) só consta o
**Mille** do **ZX Spectrum**
(Tonsomo Entertainment, 2025), além do
jogo de cartas físico e versões de
outras plataformas. Não presumimos ZX81.

Substituto: **Another Dice Game**,
programa para **ZX81/TS1000** da lista
de software do Timex/Sinclair Computers,
descrito como jogo de cassino com dois
dados: saldo de **50**, apostas de
**1 a 6**, menor/maior que 7 a dinheiro
par e 7 exato a **4 para 1**. O slug
`another-dice-game` não constava do
catálogo nem do repositório do conjunto
nem das pastas da sequência 126.
Recriação original pelas regras
públicas, sem ROM, código ou arte
copiados, textos em pt-BR sem acentos
pelo charset da máquina.

## O jogo e as adaptações

Escolha **menor que 7**, **7 exato** ou
**maior que 7**, ajuste a aposta e role
os dois dados. Menor/maior acertando
paga **1:1** (devolve o dobro); o
**7 exato** paga **4:1** (devolve cinco
vezes a aposta). Errando, perde a
aposta. O placar mostra saldo/meta,
aposta e máximo, rodada, vitórias e
derrotas e as últimas somas.

No título: **A** saldo inicial (50, 100
ou 200), **B** aposta máxima (6, 12 ou
25), **2** meta de fichas (200, 500 ou
1000), **H** ajuda. O padrão é o fiel
ao original: saldo 50 e aposta até 6.

Adaptações declaradas: opções de saldo,
aposta máxima e meta além do padrão
fiel; bater a meta vence e ficar sem
fichas encerra a partida; histórico das
últimas somas, sequência de acertos e
dados animados rolando.

## Controles

- Teclado: **O/P** ajusta a aposta,
  **A/Z** escolhe menor/7/maior, **M**
  (ou espaço/ENTER) rola, **T** pausa
  (ENTER volta, T de novo sai).
- Joystick 1: esquerda/direita ajusta a
  aposta, cima/baixo escolhe e o fogo
  rola. O baixo do joystick 1 é a linha
  do **Q**, que por isso não é usada no
  teclado.
- Quem começa escolhe: começar pelo **M**
  é teclado, começar pelo fogo/direção do
  joystick é joystick. Não misture os dois
  no meio da partida.

## Versões e fitas

Três versões, cada uma com a fita
principal de modo de jogo (`TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS, tudo em 16 KB.

- **CG6 colorida** (`another-dice-game`,
  `another-dice-game-basic`): feltro
  verde, dados amarelos com pontos
  vermelhos e azuis.
- **RG6 fiel monocromática**
  (`another-dice-game-mono`,
  `another-dice-game-mono-basic`):
  desenho preto sobre fundo branco, como
  no ZX81 (conferido no preview).
- **SG6 em blocos**
  (`another-dice-game-sg6`,
  `another-dice-game-sg6-basic`): tela
  toda em blocos semigráficos, placar em
  letras de bloco. No MC-1000 o SG4/SG6
  é global (porta $80), sem mistura de
  texto e blocos célula a célula.

Para carregar: copie o WAV para a pasta
das ROMs, inicie a máquina até o prompt
do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play. Se não carregar, use a
fita `-basic` com `LOAD`, Play e depois
`RUN` (rebobine antes de tentar de novo).

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os de título
`preview-title*.png`, conferidos
visualmente.

## Construção e teste

`./build.sh` recompila os 6 builds com o
z88dk local (`+mc1000`) e confere
BSS_END < $4000 em todos: CG6 $2778 /
basic $2956; mono $2785 / basic $2963;
SG6 $28FA / basic $2AD8.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três
versões — opções do título, ajuda, Q
inerte no teclado, ajuste de aposta com
trava no mínimo 1 e no máximo 6, escolha
menor/7/maior, pausa e 80 rodadas
validadas uma a uma girando a escolha:
dados de 1 a 6, soma conferida,
resultado conforme a escolha, pagamento
1:1 ou 4:1 no 7 exato, conservação das
fichas (saldo = antes − aposta +
prêmio), histórico com a última soma e
contadores fechando (vitórias+derrotas e
menor+sete+maior = rodadas); e o
joystick 1 ajustando aposta/escolha pelas
direções (Q = baixo) e rolando no fogo:
**42/42 verificações em cada versão**
(CG6, RG6 e SG6), via
`tests/smoke_z80.py`. Nas rodadas do
smoke o 7 exato ganho foi exercitado nas
três versões (2, 5 e 7 vezes).

O que o smoke não prova: a carga de fita,
as cores exatas, o ritmo e o
teclado/joystick no MAME4droid e no
hardware são teste de Marcelo. A SG6 não
tem teste em hardware e o EMU1000 não
renderiza SG6.

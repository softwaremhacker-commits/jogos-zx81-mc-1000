# Baccarat — ZX81 → CCE MC-1000

Sequência 124 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada e confirmação da edição ZX81

O título pedido era **Old Maid** (jogo de
cartas da velha donzela), mas não se
confirmou edição ZX81: as buscas nas
listas ZX81 (NVG/WOS, Sinclair Library,
Timex/Sinclair Computers — inclusive a
lista de software baixável para
ZX81/TS1000/TS1500, sem nenhum Old Maid —
e zx81stuff) não acharam edição ZX81 do
jogo. O slug `old-maid` não constava do
catálogo nem do repositório do conjunto.

Substituto clássico com edição ZX81
confirmada: **Baccarat**, presente no
pacote **Casino**, da **Zemog Scientific**,
para **TS1000** (Timex/Sinclair
Computers: "Slot Machine, Keno, Craps,
Roulette and Baccarat. All played by Las
Vegas rules"), e como **Baccarat II** no
livro *Munchers: The Ultimate
Timex/Sinclair Games Book* (McGraw-Hill,
1984), para TS1500. O slug `baccarat` não
constava do catálogo nem do repositório e
não colide com os conversores paralelos
da sequência (snap, sorry, parcheesi); a
pasta foi renomeada de `old-maid/` para
`baccarat/`. Recriação original pelas
regras públicas do punto banco, sem ROM,
código ou arte copiados, textos em pt-BR
sem acentos pelo charset da máquina.

## O jogo e as adaptações

Bacará (punto banco): aposte no
**Jogador**, na **Banca** ou no **Empate**
e veja as cartas saírem. O total da mão é
a soma dos valores módulo 10 (10, J, Q e K
valem 0; ás vale 1); 8 ou 9 nas duas
primeiras cartas é **natural** e encerra a
mão. Sem natural, o Jogador compra a
terceira carta com total de 0 a 5 e para
com 6 ou 7; a Banca segue a tabela
clássica da terceira carta.

- Jogador paga **1:1**, Banca paga
  **0,95:1** (5% de comissão), Empate paga
  **8:1**; empate devolve as apostas em
  Jogador/Banca.
- Fichas de aposta: 10, 25, 50, 100 e 250.
- Sapato de 1, 2 ou 4 baralhos
  embaralhado, sem repetição dentro de
  cada baralho; reembaralha quando restam
  menos de 15 cartas.
- Bater a meta de fichas vence; ficar com
  menos de 10 fichas encerra a partida.

No título: **A** fichas iniciais (500,
1000 ou 2000), **B** baralhos no sapato
(1, 2 ou 4), **2** meta de fichas (2000,
5000 ou 9000), **H** ajuda. Naipes nas
cartas: **E** espadas, **C** copas, **O**
ouros, **P** paus.

Adaptações declaradas: sem apostas
laterais (pares etc.), comissão da Banca
arredondada para baixo nas fichas de 10 e
25, meta/falência como fim de partida e
naipes por letra, pelo charset.

## Controles

- Teclado: **O/P** escolhe a aposta,
  **A/Z** muda a ficha, **M** (ou
  espaço/ENTER) distribui, **T** pausa
  (ENTER volta, T de novo sai).
- Joystick 1: esquerda/direita escolhe a
  aposta, cima/baixo muda a ficha e o fogo
  distribui. O baixo do joystick 1 é a
  linha do **Q**, que por isso não é usada
  no teclado.
- Quem começa escolhe: começar pelo **M**
  é teclado, começar pelo fogo/direção do
  joystick é joystick. Não misture os dois
  no meio da partida.

## Versões e fitas

Três versões, cada uma com a fita
principal de modo de jogo (`TLOAD`) e a
reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS, tudo em 16 KB.

- **CG6 colorida** (`baccarat`,
  `baccarat-basic`): feltro verde, cartas
  amarelas com naipe vermelho ou azul.
- **RG6 fiel monocromática**
  (`baccarat-mono`, `baccarat-mono-basic`):
  desenho preto sobre fundo branco, como
  no ZX81 (conferido no preview).
- **SG6 em blocos** (`baccarat-sg6`,
  `baccarat-sg6-basic`): tela toda em
  blocos semigráficos, placar em letras
  de bloco. No MC-1000 o SG4/SG6 é global
  (porta $80), sem mistura de texto e
  blocos célula a célula.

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
BSS_END < $4000 em todos: CG6 $2C28 /
basic $2E06; mono $2C12 / basic $2DF0;
SG6 $2DB2 / basic $2F90.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três
versões — opções do título, ajuda, Q
inerte no teclado, escolha de aposta e
ficha, pausa e 50 rodadas validadas uma a
uma: sapato como permutação sem repetição
além das cópias dos baralhos, ordem de
distribuição Jogador/Banca, totais módulo
10, natural sem terceira carta, tabela
clássica da terceira carta do Jogador e
da Banca, resultado, pagamento
(1:1 / 0,95:1 / 8:1, empate devolvendo) e
conservação das fichas; e o joystick 1
escolhendo aposta/ficha pelas direções
(Q = baixo) e distribuindo no fogo:
**39/39 verificações em cada versão**
(CG6, RG6 e SG6), via `tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita,
as cores exatas, o ritmo e o
teclado/joystick no MAME4droid e no
hardware são teste de Marcelo. A SG6 não
tem teste em hardware e o EMU1000 não
renderiza SG6.

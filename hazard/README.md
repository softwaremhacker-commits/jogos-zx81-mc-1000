# Hazard — ZX81 → CCE MC-1000

Sequência 122 do conjunto ZX 81 - MC 1000.
Preparado por Marcelo Coelho Silva.

## Troca declarada e confirmação da edição ZX81

O título pedido era **Euchre**, mas não se
confirmou edição ZX81: a Sinclair Library
(zx-spectrum-archive.uk) só lista Euchre
(1985, Copyright Control / Anne Menneer)
para **ZX Spectrum 48K**, e as buscas nas
listas ZX81/TS1000 (Timex/Sinclair
Computers, zx81stuff/NVG) não acharam
Euchre. O slug `euchre` não constava do
catálogo nem do repositório do conjunto.

Substituto clássico com edição ZX81
confirmada: **Hazard**, jogo de dados
listado para o ZX-81 na **Sinclair
Programs de maio de 1983, página 9**
(índice da edição, arquivo em
archive.org). Editora/ano comercial não
constam — é listagem de revista. O slug
`hazard` não constava do catálogo nem do
repositório e não colide com os conversores
paralelos da sequência (uno, spades,
canasta); a pasta foi renomeada de
`euchre/` para `hazard/`. Recriação
original das regras clássicas a partir de
descrições públicas, sem ROM, código ou
arte copiados.

## O jogo e as adaptações

Você é o caster contra a banca. Escolha o
**main** (5 a 9) e a aposta, e role dois
dados:

- Primeiro lance: sair o main é **nick**
  (vence); 2 ou 3 é **out** (perde); 11/12
  depende do main — main 7 vence com 11 e
  perde com 12; main 6 ou 8 vence com 12 e
  perde com 11; main 5 ou 9 perde com
  ambos. Qualquer outro total vira a
  **chance**.
- Com chance marcada, continue rolando:
  sair a chance vence, sair o main perde,
  o resto não decide.
- A aposta paga 1 para 1. A partida acaba
  ao bater a meta, ficar sem saldo ou
  perder três rodadas seguidas (os dados
  passam, como no clássico).

No título: **A** saldo inicial (100, 200
ou 500), **B** aposta inicial/passo (5, 10
ou 25), **2** meta (300, 500 ou 1000),
**H** ajuda.

Adaptações declaradas: você é sempre o
caster contra a banca (sem outros
jogadores nem apostas laterais), saldo,
meta e aposta configuráveis no título, e
três derrotas seguidas encerram a partida
em vez de passar os dados a outro jogador.

## Controles

- Teclado: **O/P** escolhe o main, **A/Z**
  sobe/desce a aposta, **M**, espaço ou
  ENTER rola os dados, **T** pausa (ENTER
  volta, T de novo sai).
- Joystick 1: esquerda/direita escolhe o
  main, cima/baixo ajusta a aposta, fogo
  rola. O baixo do joystick 1 é a linha do
  **Q**, que por isso não é usada no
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

- **CG6 colorida** (`hazard`,
  `hazard-basic`): mesa azul, dados
  amarelos com pontos vermelhos, main
  escolhido em vermelho.
- **RG6 fiel monocromática**
  (`hazard-mono`, `hazard-mono-basic`):
  desenho preto sobre fundo branco, como
  no ZX81 (conferido no preview).
- **SG6 em blocos** (`hazard-sg6`,
  `hazard-sg6-basic`): tela toda em blocos
  semigráficos, placar em letras de bloco,
  dados amarelos com pontos como furos.
  No MC-1000 o SG4/SG6 é global (porta
  $80), sem mistura de texto e blocos
  célula a célula.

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
BSS_END < $4000 em todos: CG6 $25EA /
basic $27C8; mono $2611 / basic $27EF;
SG6 $29CF / basic $2BAD.

Smoke test Z80 sem pokes (só leitura de
variáveis), mesmo roteiro nas três
versões — opções do título, ajuda, main e
aposta nos dois sentidos, Q inerte no
teclado, pausa, dezenas de lances
validados um a um pelas regras (dados de
1 a 6, soma, nick/out/chance no primeiro
lance incluindo 11/12 conforme o main,
chance vence e main perde depois, saldo
variando exatamente a aposta) até cobrir
as seis categorias de resultado, e
joystick 1 com Q = baixo ajustando a
aposta e fogo rolando: **41/41
verificações em cada versão** (CG6, RG6
e SG6), via `tests/smoke_z80.py`.

O que o smoke não prova: a carga de fita,
as cores exatas, o ritmo e o
teclado/joystick no MAME4droid e no
hardware são teste de Marcelo. A SG6 não
tem teste em hardware e o EMU1000 não
renderiza SG6.

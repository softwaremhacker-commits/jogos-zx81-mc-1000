# Boggle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 117 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada em listas públicas:
**"Boggle for ZX81"**, type-in da revista
*Big K* nº 5, de agosto de 1984; e a entrada
**"Boggle"** para ZX81 16K (editora não
registrada) na Sinclair Library
(zx-spectrum-archive.uk). Título e slug
`boggle` conferidos com `grep -i` contra o
`CATALOGO-ZX81.md` e contra o `repo/`:
ausentes dos dois. Recriação original a partir
das descrições públicas do jogo de dados de
letras, sem ROM, código ou arte copiados.
Adaptações declaradas: grade 4×4 (opção 5×5),
palavras em pt-BR sem acentos validadas contra
uma lista embutida de cerca de 190 palavras
(palavra fora da lista não vale, mesmo
existindo em português — a recusa aparece como
"NAO EXISTE"), grade gerada com palavras da
lista plantadas por caminhos de casas vizinhas
para sempre haver o que achar, rodada contra o
relógio de 30/60/120 segundos, mínimo de 3 ou
4 letras, pontos clássicos do Boggle e um
jogador. Textos em pt-BR.

## O jogo

A grade de **dados de letras** é sorteada e o
relógio começa a correr. Forme palavras ligando
casas **vizinhas, inclusive na diagonal**, sem
reusar a mesma casa na mesma palavra. Cada
palavra aceita vale pelos pontos clássicos:
**3–4 letras = 1, 5 = 2, 6 = 3, 7 = 5,
8 ou mais = 11**. Palavra curta demais,
repetida, fora da lista embutida ou sem caminho
na grade é recusada com o motivo no painel, sem
penalidade. Quando o tempo acaba, a tela final
mostra quantas palavras foram achadas, os pontos
e o recorde da sessão. No título escolhem-se as
opções: **A** tempo **30S/60S/120S**, **Z** grade
**4X4/5X5** e **2** mínimo **3/4** letras.

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: digite a **palavra**, **ENTER**
  confirma, **]** apaga a última letra,
  **espaço** limpa a palavra e **:** pausa
  (na pausa, **:** volta e **T** sai para o
  título). O caminho na grade é conferido pelo
  programa. Começa com **M**, espaço ou ENTER.
  O **Q** só entra como letra da palavra: ele é
  o baixo do joystick 1.
- **Joystick 1**: as **direções** movem o cursor
  na grade, o **fogo** seleciona a casa (só vale
  casa vizinha da última selecionada; as casas
  do caminho mudam de cor), **fogo na última
  casa selecionada confirma** a palavra e fogo
  numa casa já selecionada desfaz o caminho até
  ela. Começa com fogo ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `boggle.wav/.cas` | `boggle-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `boggle-mono.wav/.cas` | `boggle-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `boggle-sg6.wav/.cas` | `boggle-sg6-basic.wav/.cas` |

Na colorida, fundo azul, dados amarelos com
borda verde e letras azuis, e as casas do
caminho selecionado ficam vermelhas com letras
amarelas; na fiel mono, dados e letras pretas
sobre fundo branco, como no ZX81 (conferido no
`preview-mono.png`), com o caminho invertido
(branco sobre preto); na SG6 o fundo é preto, os
dados são pretos com borda azul e letras
amarelas em blocos, o caminho selecionado fica
amarelo com letras pretas e o placar vai em
letras de bloco — como a cor SG6 é por bloco
2×3, trechos da borda vizinha à letra assumem a
cor dela, o que é do modo, não defeito. Na SG6 o
A/S é global na porta `$80` (sem mistura de
texto com blocos) e o **EMU1000 não renderiza
SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado completa via AY com reg7
reescrito a cada varredura e desenho incremental —
só a casa e a linha que mudam são redesenhadas) e
confere **BSS < $4000** (limite de 16 KB) nos seis:
CG6 `$3ADE`/`$3CBC`, RG6 `$3AFB`/`$3CD9`, SG6
`$3C7D`/`$3E5B` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(só leitura de variáveis: opções A/Z/2, ajuda,
pausa, palavra curta/inexistente/repetida e
palavra da lista sem caminho na grade recusadas
com o motivo certo, apagar e limpar, a palavra
plantada lida das variáveis — grade e palavra —
digitada e aceita conferindo os pontos
clássicos, fim da rodada pelo tempo e o mesmo
pelo joystick 1, com cursor nas quatro direções,
seleção de casa não vizinha recusada, caminho da
palavra plantada selecionado casa a casa e
confirmado com fogo na última) e gera os
previews PNG: **48/48 verificações em cada uma
das três versões** (CG6, RG6 fiel e SG6), com
os 6 previews conferidos visualmente. Precisa
dos módulos Python `z80` e `pillow` (venv em
`~/workspace/.venvs/life-smoke`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste de Marcelo no MAME4droid ou em
hardware real, e a versão SG6 não teve teste em
hardware (e o EMU1000 não renderiza SG6). Também
não foram conferidos os detalhes finos do original
além das descrições públicas (type-in da *Big K*
de ago/1984 e a entrada da Sinclair Library);
lista de palavras, tempos, grade plantada e ritmo
aqui são adaptação declarada.

Preparado por Marcelo Coelho Silva.

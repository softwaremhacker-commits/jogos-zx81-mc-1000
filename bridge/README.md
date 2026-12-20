# Bridge — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 121 do conjunto **ZX 81 - MC 1000**.

## Confirmação

Edição ZX81 confirmada: **Bridge Master**
(Serin Software, 1983), pacote de ensino de
bridge com duas fitas de computador, fitas de
comentário e livro. O SpectrumComputing lista
"OTHER VERSIONS: ZX81" na ficha do pacote, e a
revista **ZX Computing** de outubro/novembro de
1983 resenhou o Bridge Master com preço de
£19,95 para o ZX81 (£24,95 no Spectrum). Slug
`bridge` conferido com `grep -i bridge` contra
o `CATALOGO-ZX81.md` e contra o `repo/`:
ausente dos dois (`bridgehead` e
`london-bridge` são outros jogos).

Recriação original a partir das regras públicas
do bridge de contrato, sem ROM, código ou arte
copiados. Textos em pt-BR sem acentos
(charset).

## Adaptações declaradas

Bridge completo com leilão não cabe bem numa
conversão deste porte, então o leilão foi
substituído por **contrato dado**:

- A cada mão, o programa embaralha as 52
  cartas (13 por jogador) e calcula os pontos
  de honra de Norte-Sul (A=4, K=3, Q=2, J=1) e
  o maior naipe combinado da dupla: com 8 ou
  mais cartas ele vira trunfo; senão o contrato
  é **sem trunfo** (ST).
- O nível sai da honra: `(honra - 16) / 3`,
  limitado a 1–5. Cumprir o contrato é fazer
  6 + nível vazas.
- Você é sempre o carteador (**Sul**) e joga
  também o morto (**Norte**, mão aberta na tela
  — linhas `NE/NC/NO/NP`); **Oeste** sai na
  primeira vaza. Leste e Oeste são do
  computador.
- Seguir o naipe da saída é obrigatório: carta
  ilegal é recusada com aviso. Trunfo corta;
  sem trunfo, ganha a maior carta do naipe
  saído. Quem ganha a vaza sai na seguinte.
- Pontuação simplificada: contrato cumprido
  vale nível × 30 (maiores E/C), nível × 20
  (menores O/P) ou nível × 30 + 10 (sem
  trunfo), mais 30 por vaza extra e bônus de
  300 (game: 3ST, 4E/4C ou 5O/5P) ou 50
  (parcial). Contrato caído dá 50 por vaza que
  faltou para Leste-Oeste. Primeiro lado a
  **1000 pontos** vence a partida.
- Naipes **E C O P** (espadas, copas, ouros,
  paus) e **X = 10** para caber a mão numa
  linha. A carta escolhida aparece destacada e
  sublinhada; o cursor já nasce na primeira
  carta legal da vez.
- Opções no título: **A** rival fácil/normal
  (fácil joga a menor carta legal; normal tenta
  ganhar a vaza com a menor carta possível,
  poupa quando o parceiro está ganhando e sai
  do naipe mais longo), **Z** velocidade das
  jogadas do computador, **2** som, **H** ajuda.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: **O/P** move o cursor entre as
  cartas da mão da vez, **M** (ou espaço/ENTER)
  joga a carta escolhida, **:** pausa (na
  pausa, **:** volta e **T** sai para o
  título). Começa com **M**, espaço ou ENTER.
- **Joystick 1**: **esquerda/direita** move o
  cursor de ±1, **cima/baixo** de ±4, **fogo**
  joga a carta e **esquerda+direita juntas**
  pausa/volta. Começa com fogo ou uma direção.
  O **Q** é o baixo do joystick 1.

No fim da mão, **M** distribui a próxima e
**T** volta ao título; no fim da partida, **M**
começa outra.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `bridge.wav/.cas` | `bridge-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `bridge-mono.wav/.cas` | `bridge-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `bridge-sg6.wav/.cas` | `bridge-sg6-basic.wav/.cas` |

Na colorida, feltro verde, copas e ouros em
vermelho, espadas e paus em amarelo e a carta
escolhida em azul sublinhada; na fiel mono,
tudo preto sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o
fundo é preto e mesa, mãos e placar vão em
letras de bloco, com a carta escolhida em azul.
Na SG6 o A/S é global na porta `$80` (tela toda
em blocos, sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou, nas
fitas `-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria sem
encadear a da ROM, matriz de teclado via AY
com reg7 reescrito a cada varredura e desenho
incremental — só a linha do naipe afetada é
redesenhada a cada jogada) e confere
**BSS < $4000** (limite de 16 KB) nos seis:
CG6 `$3B3D`/`$3D1B`, RG6 `$3B5D`/`$3D3B`, SG6
`$3D28`/`$3F06` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes (só leitura de variáveis):
opções A/Z/2, ajuda, pausa congelando as
jogadas, uma **mão completa de 13 vazas**
validando carta a carta o baralho de **52
cartas sem repetição**, **seguir o naipe**
quando obrigatório e o **vencedor de cada vaza
conforme o trunfo** (recalculado no teste),
cursor O/P, carta ilegal recusada,
contrato/pontos coerentes, próxima mão, volta
ao título e o mesmo pelo joystick 1 — Q=baixo
movendo o cursor +4, fogo jogando duas vazas e
esquerda+direita pausando: **35/35
verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews
conferidos visualmente. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/.venvs/life-smoke`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica para
o teste de Marcelo no MAME4droid ou em
hardware real, e a versão SG6 não teve teste
em hardware (e o EMU1000 não renderiza SG6).
Também não foram conferidos os detalhes finos
do Bridge Master original além das descrições
públicas; contrato dado sem leilão, pontuação,
opções e o modo joystick aqui são adaptação
declarada.

Preparado por Marcelo Coelho Silva.

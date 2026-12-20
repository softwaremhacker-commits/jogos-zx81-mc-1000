# Soccer ZX81 — CCE MC-1000

**Troca declarada.** O jogo pedido era *Kick
Off*, mas não se confirmou edição ZX81 dele nas
descrições públicas: *Kick Off* (Anco, de Dino
Dini, 1989) lista Amiga, Atari ST, ZX Spectrum,
Commodore 64, Amstrad CPC, MS-DOS, NES e
PlayStation, sem ZX81. No lugar entrou **Soccer**
(ZX81 16K, Meow Micros, 1983), confirmado como
jogo de futebol do ZX81 no catálogo público da
Sinclair Library. Não havia pasta `soccer` nem
`soccer-zx81` entre os 204 jogos já convertidos
(sequências 01–51) nem entre os outros pedidos
da sequência 52 (Match Day, Emlyn Hughes
International Soccer, Sensible Soccer),
conferido em `jogos-zx81-mc1000-github/repo/` e
na pasta da sequência 52 antes de codar — a
pasta `soccer-zx81` foi reservada de imediato
(na mesma sequência já havia `star-soccer`, de
outro pedido).

Conversão homebrew em implementação original.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado — o campo, os
jogadores e a bola são desenhados pelo próprio
programa.

Preparado por Marcelo Coelho Silva.

Sequência 52 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Partida de futebol vista de cima, **cinco contra
cinco** com goleiros: nós de azul atacando para
cima, a CPU de vermelho atacando para baixo,
bola solta com física própria (quica nas
laterais, perde velocidade, pode ser
interceptada). No título, **D** escolhe o nível
(1–3: partida de 2, 3 ou 4 minutos e CPU mais
rápida na pressão), **H** abre a ajuda,
**M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no
meio (o **Q** é o baixo do joystick 1).

Você controla o jogador mais perto da bola (ou o
portador, marcado em amarelo) com **5/6/7/8** ou
o joystick. Com a bola, **fogo com direção
chuta** rumo ao gol (a mira segue a direção
segurada), **fogo sem direção passa** e, no
teclado, **B**/**N** também passam para o
companheiro mais bem colocado, que corre para
receber. Sem a bola, o fogo **desarma** se você
estiver colado no portador adversário. Os
companheiros guardam posição acompanhando a
bola, o adversário mais perto pressiona e pode
roubar, a CPU conduz, passa sob pressão e chuta
perto da área, e os goleiros acompanham a bola,
defendem e repõem com passe; chute forte só é
defendido se o goleiro estiver em cima da bola.
Bola fora pela linha de fundo fora da trave é
tiro de meta. Gol tem comemoração e saída de
bola do time que sofreu. O relógio manda: ao
zerar, vence quem tiver mais gols (empate é
empate). Placar espelhado nas variáveis de
placar do modo de jogo. **P** pausa no teclado
(fogo+baixo no joystick), **A** abandona e **X**
volta ao título (só no teclado).

Adaptações declaradas desta conversão: as
descrições públicas confirmam o título, a
editora, o ano e a plataforma, mas não detalham
as regras do original; o formato cinco contra
cinco, a duração por nível, as velocidades, a
física da bola, o desarme, a pressão da CPU e
os demais valores numéricos são próprios desta
conversão.

## Versões e fitas

Três versões do mesmo fonte
(`src/soccer-zx81.c`, z88dk `+mc1000`, modo de
jogo, IRQ própria, matriz de teclado direta
pelo AY com o registrador 7 reescrito a cada
varredura, desenho incremental), cada uma com a
fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e
CAS gerados com `-Cz--fast` (para emulador; em
hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `soccer-zx81` — 14.662 bytes, BSS `$3A46` | `soccer-zx81-basic` — 14.415 bytes, BSS `$3C24` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `soccer-zx81-mono` — 14.694 bytes, BSS `$3A66` | `soccer-zx81-mono-basic` — 14.447 bytes, BSS `$3C44` |
| blocos | SG6 64×48 (`$80=$60`) | `soccer-zx81-sg6` — 15.493 bytes, BSS `$3D85` | `soccer-zx81-sg6-basic` — 15.246 bytes, BSS `$3F63` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o gramado é
verde, as linhas e a bola amarelas, nós azuis e
a CPU vermelha; na fiel tudo é preto sobre
branco, com a CPU de camisa vazada para
distinguir. Na versão SG6 o pino A/S é global —
não há mistura de texto com blocos, então os
textos vão em letras de bloco, o HUD é encurtado
e o campo vai preto com linhas amarelas (a cor
SG6 é por bloco de 2×3 elementos e tingiria os
vizinhos). O EMU1000 não renderiza SG6. Para
carregar: monte o WAV da versão escolhida,
rebobine, digite `TLOAD` (ou `LOAD` e depois
`RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com nível e relógio, ajuda, **D** girando
os níveis 1–3, início pelo teclado com a posse,
movimento nas quatro direções com a bola, passe
com **B** recebido pelo companheiro, chute com
direção entrando para gol nosso, comemoração e
saída da CPU, bola na rede para gol da CPU,
desarme com o fogo, pausa com **P** congelando e
retomando, relógio zerando em empate, **M**
jogando de novo, **A** encerrando, **X** para o
título e, em seguida, o modo joystick (fogo
começa, **Q**/cima/esquerda/direita movem, fogo
com direção chuta e faz gol, pausa com
fogo+baixo). Resultado: **35/35 verificações nas
três versões**, sem violação de direção do AY.
Os previews (`preview*.png`, título e jogo das
três versões) foram gerados pelo próprio smoke e
conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.

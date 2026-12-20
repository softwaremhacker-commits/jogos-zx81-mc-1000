# Booster — CCE MC-1000

**Troca declarada.** O jogo pedido era
*International Karate*, mas não se confirmou
edição ZX81 dele nas descrições públicas:
*International Karate* (System 3, 1985) lista ZX
Spectrum, Amstrad CPC, Apple II, Atari 8-bit/ST,
Commodore 64/16, MS-DOS, MSX e portáteis
posteriores, sem ZX81. No lugar entrou
**Booster** (ZX81 16K, Software Farm, 1985),
confirmado na lista pública de jogos do ZX81 e
no catálogo da Sinclair Library, um dos quatro
jogos hi-res da Software Farm para o ZX81
(Forty Niner, Booster, Rocket Man e
Z-Xtricator). Não havia pasta `booster` entre os
208 jogos já convertidos (sequências 01–52) nem
entre os outros pedidos da sequência 53 (The Way
of the Exploding Fist, Barbarian, IK+),
conferido em `jogos-zx81-mc1000-github/repo/` e
na pasta da sequência 53 antes de codar — a
pasta `booster` foi reservada de imediato.

Conversão homebrew em implementação original.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado — a caverna, as
plataformas, o astronauta e as minas são
desenhados pelo próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 53 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Caverna de plataformas com **mochila
propulsora**: a gravidade puxa sempre, o impulso
sobe gastando combustível e pousar numa
plataforma recarrega o tanque. Em cada fase,
pegue todas as **células de energia** (3 a 5) e
saia pelo **portão** no alto, que só abre com a
caverna limpa; **minas** em patrulha horizontal
e o relógio de 90 segundos tiram vida (são 3).
Seis fases, com mais células e mais minas;
célula vale 100 pontos e sair rende bônus de
500 mais combustível e tempo restantes. No
título, **D** escolhe o nível (1–3: minas mais
rápidas e impulso mais gastador), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e
o **fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no
meio (o **Q** é o baixo do joystick 1).

Controles: **5/8** (ou esquerda/direita) movem,
**7** ou **fogo** impulsiona, **6** (ou baixo)
acelera a queda. Placar espelhado nas variáveis
de placar do modo de jogo. **P** pausa no
teclado (fogo+baixo no joystick), **A** abandona
e **X** volta ao título (só no teclado).

Adaptações declaradas desta conversão: as
descrições públicas confirmam o título, a
editora, o ano, a plataforma e o caráter hi-res,
mas não detalham as regras do original; a
caverna com mochila propulsora, as seis fases, o
combustível, as células, as minas, o portão e os
demais valores numéricos são próprios desta
conversão.

## Versões e fitas

Três versões do mesmo fonte (`src/booster.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria,
matriz de teclado direta pelo AY com o
registrador 7 reescrito a cada varredura,
desenho incremental), cada uma com a fita
principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e
CAS gerados com `-Cz--fast` (para emulador; em
hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `booster` — 11.620 bytes, BSS `$2E64` | `booster-basic` — 11.373 bytes, BSS `$3042` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `booster-mono` — 11.659 bytes, BSS `$2E8B` | `booster-mono-basic` — 11.412 bytes, BSS `$3069` |
| blocos | SG6 64×48 (`$80=$60`) | `booster-sg6` — 12.025 bytes, BSS `$2FF9` | `booster-sg6-basic` — 11.778 bytes, BSS `$31D7` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida a caverna é azul,
as plataformas verdes com topo amarelo, o
astronauta vermelho e as minas vermelhas; na
fiel tudo é preto sobre branco. Na versão SG6 o
pino A/S é global — não há mistura de texto com
blocos, então os textos vão em letras de bloco,
o HUD é encurtado e a caverna vai preta com
plataformas amarelas (a cor SG6 é por bloco de
2×3 elementos e tingiria os vizinhos). O EMU1000
não renderiza SG6. Para carregar: monte o WAV
da versão escolhida, rebobine, digite `TLOAD`
(ou `LOAD` e depois `RUN`, na fita BASIC) e dê
play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com nível, vidas e células, ajuda, **D**
girando os níveis 1–3, início pelo teclado,
**5** para a esquerda, **7** impulsionando e
coletando a primeira célula, pouso com recarga
de combustível, **8** para a direita, **6**
descendo, mina tirando uma vida, portão aberto
levando à fase 2 com bônus, pausa com **P**
congelando e retomando, relógio zerando e
tirando vida, **A** encerrando, **M** jogando de
novo, **X** para o título e, em seguida, o modo
joystick (fogo começa e impulsiona, **Q** desce,
cima sobe, esquerda/direita movem, pausa com
fogo+baixo). Resultado: **33/33 verificações nas
três versões**, sem violação de direção do AY.
Os previews (`preview*.png`, título e jogo das
três versões) foram gerados pelo próprio smoke e
conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.

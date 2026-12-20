# Raider — CCE MC-1000

**Troca declarada.** O jogo pedido era *Rampage*,
mas não se confirmou edição ZX81 dele nas
descrições públicas: *Rampage* (Bally Midway,
1986) foi convertido para ZX Spectrum 48K
(Activision, 1987), Amstrad CPC, Commodore 64,
Atari 8-bit/ST/2600/7800, NES, Master System e
outros, sem ZX81. No lugar entrou **Raider**,
clássico com edição ZX81 confirmada (Artic
Computing, 1983, ZX81 16K), clone de *Scramble*
descrito na imprensa e nos catálogos da época.
Não havia pasta `raider` entre os 216 jogos já
convertidos (sequências 01–54) nem entre os
outros da sequência 55 no momento da reserva
(`pac-rabbit`), conferido em
`jogos-zx81-mc1000-github/repo/` e na pasta da
sequência 55 antes de codar — a pasta `raider`
foi reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado — a nave, o terreno
e os sons são desenhados pelo próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 55 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Você pilota a nave sobre a **superfície** de um
planeta e depois por uma **caverna**, como no
original: o terreno rola sem parar, com
**instalações**, **depósitos de mísseis** e
**depósitos de combustível** no solo. **M**
(ou espaço) dispara o **laser** para a frente e
**B** (ou **N**) solta **bombas** que caem em
arco — é bombardeando os depósitos de
combustível (amarelos) que o tanque se
reabastece, pois o **combustível cai com o voo**
e zerar custa uma vida. **Mísseis** sobem do
solo e **alienígenas** vêm ao encontro da nave;
ambos podem ser abatidos com laser ou bomba.
Bater em míssil, alienígena, instalação ou na
superfície (e no teto da caverna) custa uma das
**3 vidas**. Cada setor é superfície + caverna;
**limpar 3 setores vence**, e a cada setor os
alienígenas e mísseis vêm mais depressa. Pontos:
alienígena 100, míssil 50, instalação 100,
depósito de combustível 150, depósito de
mísseis 200.

Controles: **5/8** esquerda/direita, **7/6**
sobe/desce, **M** laser, **B** bomba, **P**
pausa, **A** abandona, **X** volta ao título. No
título, **D** escolhe o nível (1–3: geração e
velocidade dos mísseis), **H** abre a ajuda,
**M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no
meio (o **Q** é o baixo do joystick 1). No
joystick, o fogo é o laser e **cima+fogo** solta
a bomba; pausa com **fogo+baixo**. Placar
espelhado nas variáveis de placar do modo de
jogo.

Adaptações declaradas desta conversão: a meta
de vencer após 3 setores, os valores numéricos
(pontos, combustível, ritmos de geração) e o
perfil do terreno são próprios desta conversão;
no original o voo é contínuo, sem vitória
declarada nas descrições consultadas.

## Versões e fitas

Três versões do mesmo fonte (`src/raider.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria,
matriz de teclado direta pelo AY com o
registrador 7 reescrito a cada varredura,
desenho incremental), cada uma com a fita
principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV
e CAS gerados com `-Cz--fast` (para emulador;
em hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `raider` — 14.727 bytes, BSS `$3A87` | `raider-basic` — 14.480 bytes, BSS `$3C65` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `raider-mono` — 14.769 bytes, BSS `$3AB1` | `raider-mono-basic` — 14.522 bytes, BSS `$3C8F` |
| blocos | SG6 64×48 (`$80=$60`) | `raider-sg6` — 15.539 bytes, BSS `$3DB3` | `raider-sg6-basic` — 15.292 bytes, BSS `$3F91` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o céu é azul, o
solo verde com crista vermelha, a nave amarela
e os alienígenas vermelhos; na fiel tudo é
preto sobre branco, no espírito do ZX81. Na
versão SG6 o pino A/S é global — não há mistura
de texto com blocos, então os textos vão em
letras de bloco e o céu vai preto. O EMU1000
não renderiza SG6. Para carregar: monte o WAV
da versão escolhida, rebobine, digite `TLOAD`
(ou `LOAD` e depois `RUN`, na fita BASIC) e dê
play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com nível, vidas e combustível, ajuda,
**D** girando os níveis 1–3, início pelo
teclado, voo com **7/6/8/5**, laser com **M**,
bomba com **B**, laser abatendo alienígena e
pontuando, geração de alienígenas e mísseis,
bomba no depósito reabastecendo, entrada na
caverna, saída para o setor 2, colisão com a
superfície custando vida, sem combustível
custando vida, vitória ao limpar os 3 setores,
**M** jogando de novo, pausa com **P**
congelando e retomando, **A** encerrando, **X**
para o título e, em seguida, o modo joystick
(fogo começa, cima/baixo/esquerda/direita voam,
fogo dispara o laser, cima+fogo solta a bomba,
pausa com fogo+baixo). Resultado: **38/38
verificações nas três versões**, sem violação
de direção do AY. Os previews (`preview*.png`,
título e jogo das três versões) foram gerados
pelo próprio smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.

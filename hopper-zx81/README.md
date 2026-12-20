# Hopper — CCE MC-1000

**Troca declarada.** O jogo pedido era *Age of
Empires*, mas não se confirmou edição ZX81 dele
nas descrições públicas: *Age of Empires* é da
Ensemble Studios/Microsoft, lançado em 1997 para
Windows (depois Mac e portáteis), sem nenhuma
edição Sinclair. No lugar entrou **Hopper**,
clássico com edição ZX81 confirmada (Personal
Software Services — PSS, 1981/82, ZX81 de 16K):
o sapo que atravessa a rodovia e o rio até as
vitórias-régias, descrito pela editora com
tráfego em velocidades variadas, rodovia de 4
faixas, troncos, crocodilos, vitórias-régias e
bônus decrescente, tudo em código de máquina.
Não havia pasta `hopper-zx81` entre os 244 jogos
já convertidos (sequências 01–61) nem entre os
outros da sequência 62 no momento da reserva,
conferido em `jogos-zx81-mc1000-github/repo/` e
na pasta da sequência 62 antes de codar — a
pasta foi reservada de imediato.

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado.

Preparado por Marcelo Coelho Silva.

Sequência 62 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

Você é o sapo na margem de baixo. Atravesse a
**rodovia de 4 faixas** desviando dos carros
(cada faixa anda num sentido e numa velocidade),
descanse no canteiro e atravesse o **rio de 4
faixas** saltando sobre **troncos** — que
carregam o sapo junto — e sobre o **crocodilo**
(cuidado com a boca aberta na cabeça dele).
Chegar a uma das **5 vitórias-régias** da margem
oposta pontua **100 mais o bônus restante/5**; o
**bônus começa em 500 e cai com o tempo**, como
no original. Salto para uma fileira nova vale
**10**, encher as 5 vitórias-régias completa o
nível (**+500**, tráfego e rio mais rápidos) e
você tem **3 vidas**: carro atropela, água sem
tronco afoga, boca de crocodilo e cerca da
margem também matam. São **4 dificuldades**
(**D** no título; velocidade do tráfego e do
rio). Placar espelhado nas variáveis de placar
do modo de jogo.

Controles: **5/6/7/8** saltam
esquerda/baixo/cima/direita, **M**/espaço salta
para cima, **P** pausa, **H** ajuda no título,
**X** volta ao título. No título,
**M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no
meio (o **Q** é o baixo do joystick 1). No
joystick, direções saltam, **fogo** salta para
cima e **fogo+baixo** pausa.

Adaptações declaradas desta conversão: 5
vitórias-régias, 3 vidas, pontos (salto novo 10,
vitória-régia 100 mais bônus/5, nível completo
500), bônus inicial 500 caindo com o tempo, boca
do crocodilo abrindo e fechando (perigosa
aberta), velocidades e 4 dificuldades são
próprios; a rodovia de 4 faixas com tráfego em
velocidades variadas, o rio com troncos e
crocodilos, as vitórias-régias e o bônus
decrescente são do original descrito.

## Versões e fitas

Três versões do mesmo fonte
(`src/hopper-zx81.c`, z88dk `+mc1000`, modo de
jogo, IRQ própria, matriz de teclado direta pelo
AY com o registrador 7 reescrito a cada
varredura, desenho incremental — só os carros,
troncos, sapo e placar quando mudam), cada uma
com a fita principal de modo de jogo (**TLOAD**)
e a alternativa BASIC (**LOAD** + **RUN**), em
WAV e CAS gerados com `-Cz--fast` (para
emulador; em hardware real, regrave sem o
`--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `hopper-zx81` — 10.800 bytes, BSS `$2B30` | `hopper-zx81-basic` — 10.553 bytes, BSS `$2D0E` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `hopper-zx81-mono` — 10.836 bytes, BSS `$2B54` | `hopper-zx81-mono-basic` — 10.589 bytes, BSS `$2D32` |
| blocos | SG6 64×48 (`$80=$60`) | `hopper-zx81-sg6` — 9.987 bytes, BSS `$2803` | `hopper-zx81-sg6-basic` — 9.740 bytes, BSS `$29E1` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o rio é azul com
troncos amarelos e crocodilo vermelho, a
rodovia é vermelha com carros amarelos e as
margens são verdes; na fiel tudo é preto sobre
branco, no espírito do ZX81 (rio branco com
troncos pretos, rodovia preta com carros
brancos). Na versão SG6 o pino A/S é global —
não há mistura de texto com blocos, então os
textos vão em letras de bloco e a cena vai
azul/vermelha/amarela sobre preto, com objetos
sólidos. O EMU1000 não renderiza SG6. Para
carregar: monte o WAV da versão escolhida,
rebobine, digite `TLOAD` (ou `LOAD` e depois
`RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título animado com o sapo na margem, ajuda, **D**
girando as dificuldades 1–4, início pelo
teclado, bônus decrescendo, saltos **5/6/7/8** e
**M** pontuando, carro atropelando e tirando
vida, tronco carregando o sapo rio abaixo, água
sem tronco afogando, vitória-régia pontuando com
bônus, 5 vitórias-régias completando o nível,
**P** pausa/retoma, última vida encerrando o
jogo, volta ao título e, em seguida, o modo
joystick (fogo começa e salta, direções saltam,
fogo+baixo pausa/retoma). Resultado: **35/35
verificações nas três versões**, sem violação de
direção do AY. Os previews (`preview*.png`,
título e jogo das três versões) foram gerados
pelo próprio smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.

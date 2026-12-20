# Samurai Warrior — CCE MC-1000

**Troca declarada.** O jogo pedido era *Combat
School*, mas não se confirmou edição ZX81 dele nas
descrições públicas: *Combat School* (Konami,
1987) lista arcade e conversões da Ocean para ZX
Spectrum 48K/128K, Commodore 64, Amstrad CPC e
DOS, sem ZX81. No lugar entrou **Samurai Warrior**
(ZX81 e ZX Spectrum, M.C. Lothlorien, 1982/83),
descrito publicamente assim: um samurai do
período Kamakura (1185–1333) busca a **meta de
pontos** do menu de opções para o prêmio final,
vencendo outros samurais (**150 pontos**, bônus
de **800** por vencer todos os cinco), caçando
bandidos (**12** por bandido), ajudando aldeias
ou cometendo **seppuku (750)**, com os atributos
**ST** (status/honra; zero encerra), **RE**
(reputação/habilidade), **PH** (condição física)
e **HU** (fome/mantimentos; −4 encerra), em **7
níveis**, com aldeias pedindo ajuda, bandidos e
desafios interrompendo as ações. Não havia pasta
`samurai-warrior` entre os 200 jogos já
convertidos (sequências 01–50) nem entre os
outros pedidos da sequência 51 (Daley Thompson's
Decathlon, Track & Field, Hyper Sports),
conferido em `jogos-zx81-mc1000-github/repo/` e
na pasta da sequência 51 antes de codar — a pasta
`samurai-warrior` foi reservada de imediato (na
mesma sequência já havia `airline` e
`olympiade-zx81`, de outros pedidos).

Conversão homebrew em implementação original a
partir dessas descrições públicas. Nenhuma ROM
foi baixada e nenhum código ou desenho original
foi copiado — o pagode, as montanhas, a cerejeira
e os samurais são desenhados pelo próprio
programa.

Preparado por Marcelo Coelho Silva.

Sequência 51 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

No título, **D** escolhe o nível (1–7: meta de
700 a 1.600 pontos, zona do golpe mais estreita
e adversários mais fortes), **H** abre a ajuda,
**M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no
meio (o **Q** é o baixo do joystick 1). Nos
menus, cima/baixo (**7/6** no teclado) escolhem,
esquerda/direita (**5/8**) trocam o samurai a
desafiar e **M**/espaço (ou o fogo) confirma.

O menu tem as seis opções: **DESAFIAR** um dos
cinco samurais, **BANDIDOS** (caçar um bando),
**ALDEIA** (ajudar quem pede), **DESCANSAR**
(recupera PH), **SEPPUKU** e **STATUS** (o
relatório com ST/RE/PH/HU e os samurais vivos).
Cada ação consome mantimentos (HU −1; com HU
negativo o PH cai). Nos duelos e nas lutas com
bandidos, um marcador varre a barra do golpe:
aperte **M**/fogo com o marcador na **zona
vermelha** para acertar — errar é levar o golpe
de volta e perder PH. Vencer um samurai dá 150
pontos (800 de bônus ao vencer todos os cinco),
cada bandido abatido dá 12 e salvar a aldeia dá
30 mais comida e status; **recusar** ajuda ou
desafio derruba o ST. Aldeias, emboscadas e
desafios podem **interromper** a ação escolhida,
como no original. O seppuku dá 750 pontos se der
certo (a chance cresce com o ST); falhar é
morrer sem os pontos. Bater a meta vence e faz
do samurai **shogun**; ST zero, PH zero ou HU em
−4 encerram. Os pontos são espelhados nas
variáveis de placar do modo de jogo. **P** pausa
no teclado (fogo+baixo no joystick), **A**
abandona e **X** volta ao título (só no teclado).

Adaptações declaradas desta conversão: a luta
como golpe de timing na zona da barra, a meta de
700 + 150 por nível, os valores iniciais e
efeitos numéricos de ST/RE/PH/HU (descanso +5 de
PH, aldeia +30 e comida, recusas −3/−2 de ST,
dano dos golpes errados), o fôlego dos samurais,
o tamanho dos bandos, a frequência das
interrupções, a chance do seppuku conforme o ST
e a opção DESCANSAR no menu são valores próprios
desta conversão, pois as descrições públicas
fixam o cenário, o menu de seis opções com
status por último, os atributos e seus limites, a
pontuação 150/12/750/800 e os 7 níveis, mas não
as tabelas numéricas completas.

## Versões e fitas

Três versões do mesmo fonte
(`src/samurai-warrior.c`, z88dk `+mc1000`, modo
de jogo, IRQ própria, matriz de teclado direta
pelo AY com o registrador 7 reescrito a cada
varredura, desenho incremental), cada uma com a
fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e
CAS gerados com `-Cz--fast` (para emulador; em
hardware real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `samurai-warrior` — 13.662 bytes, BSS `$365E` | `samurai-warrior-basic` — 13.415 bytes, BSS `$383C` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `samurai-warrior-mono` — 13.721 bytes, BSS `$3699` | `samurai-warrior-mono-basic` — 13.474 bytes, BSS `$3877` |
| blocos | SG6 64×48 (`$80=$60`) | `samurai-warrior-sg6` — 14.047 bytes, BSS `$37DF` | `samurai-warrior-sg6-basic` — 13.800 bytes, BSS `$39BD` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o céu e o painel
são azuis, o campo verde, as montanhas, o pagode
e o adversário vermelhos, o jogador azul e os
textos amarelos; na fiel tudo é preto sobre
branco. Na versão SG6 o pino A/S é global — não
há mistura de texto com blocos, então os textos
vão em letras de bloco, o HUD e os menus são
encurtados e o menu vai em duas colunas; como a
cor SG6 é por bloco de 2×3 elementos, as figuras
podem tingir os elementos vizinhos do mesmo
bloco. O EMU1000 não renderiza SG6. Para
carregar: monte o WAV da versão escolhida,
rebobine, digite `TLOAD` (ou `LOAD` e depois
`RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com meta e atributos, ajuda, **D** girando
os níveis 1–7 e voltando, início pelo teclado no
menu, menu descendo/subindo e trocando o samurai
com esquerda/direita, STATUS abrindo e voltando,
duelo com o marcador se movendo e golpes na zona
vencendo por 150 pontos, bandidos abatidos a 12
cada, aldeia recusada derrubando o ST e aceita
dando comida e pontos, descanso recuperando PH,
as três interrupções (aldeia, emboscada e
desafio aceito valendo mais 150), pausa com **P**
congelando e retomando, seppuku honroso dando
750 e batendo a meta, **M** jogando de novo, **A**
encerrando, **X** para o título, HU em −4
encerrando por fome e, em seguida, o modo
joystick (fogo começa, **Q**/cima/esquerda/
direita navegam e escolhem o samurai, fogo caça
bandidos e golpeia na zona, pausa com
fogo+baixo). Resultado: **52/52 verificações nas
três versões**, sem violação de direção do AY.
Os previews (`preview*.png`, título e jogo das
três versões) foram gerados pelo próprio smoke e
conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.

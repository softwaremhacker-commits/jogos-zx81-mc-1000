# Admiral Graf Spee — CCE MC-1000

**Troca declarada.** O jogo pedido era *Green
Beret*, mas não se confirmou edição ZX81 dele
nas descrições públicas: *Green Beret* (Imagine,
1986, conversão do arcade da Konami) lista ZX
Spectrum 48K, Amstrad CPC, Atari 8-bit, BBC
Micro, Commodore 64/Plus4, MSX, NES e Thomson,
sem ZX81. No lugar entrou **Admiral Graf Spee**,
clássico com edição ZX81 confirmada (Temptation
Software; depois portado ao ZX Spectrum), do
pacote de três fitas da Temptation resenhado na
imprensa da época como programa ZX81 de 16K.
Não havia pasta `admiral-graf-spee` entre os 212
jogos já convertidos (sequências 01–53) nem
entre os outros da sequência 54
(`3d-tic-tac-toe`, `bears-in-the-wood`,
`zombies`), conferido em
`jogos-zx81-mc1000-github/repo/` e na pasta da
sequência 54 antes de codar — a pasta
`admiral-graf-spee` foi reservada de imediato
(a reserva inicial `green-beret` foi removida
ao confirmar a troca).

Conversão homebrew em implementação original a
partir das descrições públicas das regras.
Nenhuma ROM foi baixada e nenhum código ou
desenho original foi copiado — o mapa, os
navios e os sons são desenhados pelo próprio
programa.

Preparado por Marcelo Coelho Silva.

Sequência 54 do conjunto ZX 81 - MC 1000. Não
publicado no GitHub.

## O jogo

1940: você comanda o **Graf Spee** no
**Atlântico Sul** e deve afundar os navios
aliados. Como no original, são **duas telas**:

- **Mapa**: a América do Sul à esquerda, a
  África à direita e o mar no meio, com o Graf
  Spee (cruz vermelha), os **contatos aliados
  piscando** (amarelos; cruzador e couraçado com
  centro vermelho) e o **Altmark** (cruz
  amarela) no painel de instrumentos — pontos,
  dano, combustível, balas, torpedos e
  afundados. **5/8** viram o rumo em 8 direções,
  **7/6** ajustam a velocidade (0–3, gastando
  combustível) e o **fogo** perto de um contato
  abre a busca; perto do Altmark, ele
  **reabastece** combustível, balas e torpedos
  e repara parte do dano.
- **Vista do horizonte**: o navio aparece sobre
  a linha do horizonte e cresce ao aproximar.
  **5/8** viram para centrar o alvo na mira,
  **7/6** mudam a velocidade e assim a
  distância, o **fogo** dispara a salva dos
  canhões (6 balas por salva) e **B** (ou
  cima+fogo no joystick) lança um **torpedo**,
  que demora a chegar e faz grande estrago se
  a pontaria estiver certa. Navio armado
  **revida**: dano a 100% afunda o Graf Spee,
  combustível a zero encerra a campanha, e
  deixar o alvo sair da mira ou abrir distância
  demais faz ele **escapar** de volta ao mapa.

Cargueiro vale 500, cruzador 1000 e couraçado
2000; afundar **8 navios vence a campanha**, e
a cada três afundamentos os contatos de
reposição vêm mais fortes. No título, **D**
escolhe o nível (1–3: no 2 o revide dói mais,
no 3 até cargueiro atira), **H** abre a ajuda,
**M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick —
quem começa escolhe o controle, sem misturar no
meio (o **Q** é o baixo do joystick 1). Placar
espelhado nas variáveis de placar do modo de
jogo. **P** pausa no teclado (fogo+baixo no
joystick), **A** abandona e **X** volta ao
título (só no teclado).

Adaptações declaradas desta conversão: os
valores numéricos (estoques, dano, distâncias,
pontos), a meta de 8 afundamentos, o reparo
parcial no Altmark e os tipos de contato são
próprios desta conversão; o original é uma
simulação em BASIC de ritmo bem mais lento,
aqui refeita em tempo real.

## Versões e fitas

Três versões do mesmo fonte
(`src/admiral-graf-spee.c`, z88dk `+mc1000`,
modo de jogo, IRQ própria, matriz de teclado
direta pelo AY com o registrador 7 reescrito a
cada varredura, desenho incremental), cada uma
com a fita principal de modo de jogo (**TLOAD**)
e a alternativa BASIC (**LOAD** + **RUN**), em
WAV e CAS gerados com `-Cz--fast` (para
emulador; em hardware real, regrave sem o
`--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `admiral-graf-spee` — 14.600 bytes, BSS `$3A08` | `admiral-graf-spee-basic` — 14.353 bytes, BSS `$3BE6` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `admiral-graf-spee-mono` — 14.642 bytes, BSS `$3A32` | `admiral-graf-spee-mono-basic` — 14.395 bytes, BSS `$3C10` |
| blocos | SG6 64×48 (`$80=$60`) | `admiral-graf-spee-sg6` — 14.965 bytes, BSS `$3B75` | `admiral-graf-spee-sg6-basic` — 14.718 bytes, BSS `$3D53` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo
`build.sh`. Na versão colorida o mar é azul, os
continentes verdes, o Graf Spee e o alvo
vermelhos e os contatos amarelos; na fiel tudo
é preto sobre branco, no espírito do ZX81. Na
versão SG6 o pino A/S é global — não há mistura
de texto com blocos, então os textos vão em
letras de bloco, o HUD é encurtado e o mar vai
preto com continentes verdes. O EMU1000 não
renderiza SG6. Para carregar: monte o WAV da
versão escolhida, rebobine, digite `TLOAD` (ou
`LOAD` e depois `RUN`, na fita BASIC) e dê play
na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas
três versões, na matriz de teclado simulada:
título com nível e estoques, ajuda, **D**
girando os níveis 1–3, início pelo teclado,
**7** acelerando e navegando para o norte,
**8/5** virando o rumo, **6** reduzindo, fogo
no mapa abrindo a vista tática, canhões
atirando e acertando, **B** lançando o torpedo
que afunda o cargueiro e volta ao mapa,
Altmark reabastecendo e reparando, cruzador
armado revidando e causando dano, vitória no
oitavo afundamento, **M** jogando de novo, sem
combustível encerrando, pausa com **P**
congelando e retomando, **A** encerrando, **X**
para o título e, em seguida, o modo joystick
(fogo começa e busca o contato, cima/baixo
ajustam a velocidade, esquerda/direita viram o
rumo, cima+fogo lança torpedo, pausa com
fogo+baixo). Resultado: **38/38 verificações
nas três versões**, sem violação de direção do
AY. Os previews (`preview*.png`, título e jogo
das três versões) foram gerados pelo próprio
smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da
fita, cores exatas, ritmo e leitura do
teclado/joystick no MAME4droid ou no hardware —
isso só o teste no aparelho confirma.

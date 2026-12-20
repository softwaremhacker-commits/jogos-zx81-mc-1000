# Mothership — CCE MC-1000

**Troca declarada.** O jogo pedido era *Xevious*,
mas não se confirmou edição ZX81 dele nas descrições
públicas: as listas de plataformas do *Xevious*
(Namco, 1982/83) trazem arcade, NES, FM-7, PC-88,
Atari 7800, Amstrad CPC, Sharp MZ, ZX Spectrum,
Apple II, Commodore 64 e outras, sem ZX81; no ZX81
há apenas um homebrew recente tipo-*Xevious*
(*Zevious Seven*, 2026), que não é o *Xevious* nem
um clássico da época. No lugar entrou
**Mothership** (Softsync, ZX81 16K, 1983), clássico
premiado do ZX81/TS1000, também distribuído pela
Sinclair na Inglaterra. As regras recriadas vêm das
descrições públicas da época: o caçador voa pelo
corredor/trincheira Zarway sob as estrelas, a
nave-mãe cruza o topo lançando drones que vêm em
sua direção atirando ou em missão suicida; o drone
vale de 100 a 500 pontos conforme a altura no
corredor (mais alto, mais pontos e mais
velocidade); depois de derrubar dez drones sem
perder uma nave, o ataque de drones para e a
nave-mãe passa a atirar — três acertos a destroem,
valendo de 1000 a 5000 conforme a altura; três
níveis de dificuldade (1: drones não atiram e a
parede não mata; 2: drones atiram; 3: mais difícil
e bater na parede do corredor mata). Não havia
pasta `mothership` entre os 164 jogos já convertidos
(sequências 01–41) nem entre os outros da sequência
42 (Time Pilot, Gyruss e 1942), conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código ou desenho original foi copiado — o
corredor, os drones e a nave-mãe são desenhados pelo
próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 42 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** escolhe o nível (1–3), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick — quem
começa escolhe o controle, sem misturar no meio (o
**Q** é o baixo do joystick 1).

Você voa pelo **corredor Zarway**: as paredes
convergem para a boca do corredor sob a nave-mãe,
que cruza o topo entre as estrelas, e os degraus do
chão passam cada vez mais rápido conforme você sobe.
**Setas 5/8/7/6** (ou direções do joystick) voam para
os lados, para cima e para baixo dentro do corredor
— em cima o corredor é estreito, embaixo é largo — e
o **fogo** (espaço/M no teclado, botão no joystick)
atira para a frente. Os **drones** saem da nave-mãe
e vêm crescendo em sua direção: derrube-os ou desvie,
porque o que chega em cima de você é suicida e custa
uma nave; o que passa não dá crédito. Cada drone
vale **100 × altura** (x1 embaixo até x5 no alto,
mostrado no placar como ALT). Ao derrubar **dez
drones sem perder uma nave**, o ataque para e a
**nave-mãe passa a atirar**: acerte-a **três vezes**
para destruí-la por **1000 × altura** e passar à
próxima onda, com drones mais rápidos. Perder uma
nave zera a contagem dos dez e volta à fase dos
drones. No **nível 1** os drones não atiram e a
parede só limita; no **nível 2** os drones atiram;
no **nível 3** eles atiram mais e **bater na parede
mata** — cuidado ao subir encostado na lateral. São
**três naves**; os pontos são espelhados nas
variáveis de placar do modo de jogo. **P** pausa no
teclado, **fogo+baixo** pausa no joystick, **A**
encerra e **X** volta ao título (só no teclado).

Adaptações declaradas desta conversão: um jogador só
(o original tinha opção de dois jogadores alternados);
três naves e ondas com velocidade crescente são
valores próprios desta conversão, pois as descrições
públicas não fixam o número de naves nem o que vem
depois da nave-mãe; a altura vira um multiplicador
x1–x5 em degraus; a nave-mãe só pode ser acertada na
fase dela, depois dos dez drones.

## Versões e fitas

Três versões do mesmo fonte (`src/mothership.c`,
z88dk `+mc1000`, modo de jogo, IRQ própria, matriz de
teclado direta pelo AY com o registrador 7 reescrito a
cada varredura, desenho incremental), cada uma com a
fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `mothership` — 13.485 bytes, BSS `$35AD` | `mothership-basic` — 13.238 bytes, BSS `$378B` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `mothership-mono` — 13.522 bytes, BSS `$35D2` | `mothership-mono-basic` — 13.275 bytes, BSS `$37B0` |
| blocos | SG6 64×48 (`$80=$60`) | `mothership-sg6` — 13.966 bytes, BSS `$378E` | `mothership-sg6-basic` — 13.719 bytes, BSS `$396C` |

Limite duro de 16 KB respeitado: BSS abaixo de `$4000`
nos seis builds, conferido pelo `build.sh`. Na versão
colorida o espaço é azul, a nave-mãe verde, os drones
vermelhos e o caçador amarelo; na fiel tudo é preto
sobre branco. Na versão SG6 o pino A/S é global — não
há mistura de texto com blocos, então os textos vão em
letras de bloco e o placar é encurtado; como a cor SG6
é por bloco de 2×3 elementos, um drone pode tingir os
elementos vizinhos do mesmo bloco. O EMU1000 não
renderiza SG6. Para carregar: monte o WAV da versão
escolhida, rebobine, digite `TLOAD` (ou `LOAD` e
depois `RUN`, na fita BASIC) e dê play na fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com o
corredor e a nave-mãe, ajuda, **D** mudando e voltando
o nível, início pelo teclado, voo nas quatro direções,
drone valendo 100 embaixo e 500 no alto, drone
suicida custando nave e zerando a contagem, drone que
passa sem crédito, décimo drone abrindo a fase da
nave-mãe, nave-mãe atirando, acerto tirando um dos
três, terceiro acerto destruindo a mãe por 1000 e
subindo a onda, drone do nível 2 atirando, parede
matando no nível 3 e só limitando no nível 1, perder
a última nave encerrando e **M** jogando de novo,
pausa com **P** congelando e retomando, **A**
encerrando, **X** para o título e, em seguida, o modo
joystick (fogo começa, fogo+baixo pausa e retoma, voo
com Y/1/I/Q e fogo derrubando drone). Resultado:
**39/39 verificações nas três versões**, sem violação
de direção do AY. Os previews (`preview*.png`, título
e jogo das três versões) foram gerados pelo próprio
smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no aparelho
confirma.

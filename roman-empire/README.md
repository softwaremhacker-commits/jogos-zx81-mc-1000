# ROMAN EMPIRE — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 53 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: IK+ → Roman Empire

O pedido era **IK+** (International Karate +), mas as descrições
públicas consultadas **não confirmam edição ZX81** dele: é o jogo
de luta da System 3 de 1987 (Archer Maclean), com plataformas
confirmadas Commodore 64, Amstrad CPC, ZX Spectrum, Atari ST,
Amiga e portáteis posteriores — sem ZX81. Por isso houve **troca**
para um clássico ZX81 confirmado ainda não convertido:
**Roman Empire** (M.C. Lothlorien, estratégia dos primeiros anos
da casa, ao lado de Tyrant of Athens e Samurai Warrior; na versão
ZX81 são 10 países a conquistar). O slug `roman-empire` estava
livre nos slugs do repositório e na pasta da sequência 53, sem
repetir International Karate, The Way of the Exploding Fist e
Barbarian.

Nas descrições públicas, o núcleo é alocar **16 legiões** em
exércitos para conquistar os territórios, escolhendo um
**general** (abaixo de Decius não compensa; comandar
pessoalmente rende mais, mas arrisca ser deposto), com
estatísticas **L** (habilidade do líder), **R** (eficiência de
combate; Roma tem R=6) e **M** (moral) sorteadas a cada partida.
Os territórios estrangeiros **crescem a cada turno**, romano
morto **não volta** (salvo capturar as defesas ao esmagar o
inimigo), a **energia** de cada exército cai a cada turno de
luta e exige descanso, e é preciso manter ao menos **1 legião de
reserva** contra os bárbaros. É esse núcleo que esta conversão
recria.

## O jogo

- **General:** Decius (L6), Albinus (L8), Marcus (L5) ou **você
  mesmo** (L9 — mas sem reserva os bárbaros o depõem e a partida
  acaba).
- **Alocação:** distribua as legiões pelas 10 províncias
  (Gália, Hispânia, Britânia, Germânia, Dácia, Grécia, Ásia,
  Egito, Numídia e Pérsia), cada uma com força e L/R/M próprios
  sorteados, e confirme em **FIM DO TURNO**. A alocação se mantém
  de um turno para o outro; província conquistada libera as
  legiões dela.
- **Combate:** cada exército ataca a província onde está; o dano
  cresce com legiões, energia e o L do general. As baixas romanas
  são permanentes (pontos de legião; 10 pontos = 1 legião) e só
  voltam em parte ao **capturar as defesas** numa conquista por
  esmagamento (+5 pontos).
- **Energia:** lutar custa 20 de energia (mínimo 40, e o dano cai
  junto); um turno sem lutar naquela província recupera 25.
- **Crescimento:** província não atacada cresce mais rápido que a
  atacada — deixar o inimigo em paz sai caro.
- **Bárbaros:** terminar o turno **sem reserva** provoca ataque
  bárbaro: uma província conquistada se revolta (ou, sem nenhuma,
  perdem-se legiões); comandando pessoalmente, é deposição.
- **Fim:** conquistar as **10 províncias** vence; ficar sem
  legiões, ser deposto ou passar de **25 turnos** encerra a
  campanha. O **nível é ajustável no título** (tecla `A`, 1 a 3;
  nível maior = inimigo cresce mais rápido).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `O`/`K` movem o cursor (general e províncias),
  `A`/`L` tiram/põem legiões (segurar repete), `M` confirma — no
  general, começa a campanha; numa província, desce para a
  próxima; em **FIM DO TURNO**, resolve o turno; no relatório,
  continua.
- **Joystick 1:** direções movem/alocam, fogo confirma.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `roman-empire.wav/.cas`, `roman-empire-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `roman-empire-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `roman-empire-sg6*.wav/.cas` |

Na versão CG6 o fundo é azul, o templo e o texto são amarelos, a
colina é verde e a águia e os legionários são vermelhos. Na
versão SG6 a tela é toda de blocos (o pino A/S é global na porta
$80, sem misturar texto com blocos): placar, painel e menu são
desenhados em letras de bloco, com nomes de província abreviados
e o detalhe L/R/M/energia da província do cursor no rodapé.
**O EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `roman-empire.bin` | 12172 | $308C |
| `roman-empire-basic.bin` | 11925 | $326A |
| `roman-empire-mono.bin` | 12220 | $30BC |
| `roman-empire-mono-basic.bin` | 11973 | $329A |
| `roman-empire-sg6.bin` | 12344 | $3138 |
| `roman-empire-sg6-basic.bin` | 12097 | $3316 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca IK+ → Roman Empire está declarada acima e no cabeçalho
  do fonte: IK+ não teve edição ZX81 confirmada nas descrições
  públicas.
- Valores próprios desta conversão: força inicial das províncias
  (350–699) e L/R/M de 3 a 7 sorteados, nomes das 10 províncias,
  o general Marcus (L5) ao lado de Decius, Albinus e você,
  fórmulas de dano e baixas, pontos de legião (160 no início,
  teto 170 com capturas), energia 100 com −20 por luta (mínimo
  40) e +25 de descanso, crescimento de 35/turno sem luta e
  15/turno lutando no nível 1 (mais nos níveis 2 e 3, teto de
  força 1200), revolta de uma província conquistada no ataque
  bárbaro sem reserva e o limite de 25 turnos. Mantidos das
  descrições públicas: 10 territórios no ZX81, 16 legiões,
  escolha de general com risco ao comandar pessoalmente, L/R/M
  sorteados com Roma R=6, crescimento estrangeiro, baixas
  permanentes salvo captura das defesas, energia que cai lutando
  e exige descanso e a reserva mínima de 1 legião.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (linhas das províncias, cursor e painel só
  redesenham quando mudam).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, escolha do general Albinus, **campanha
completa em 3 frentes com reserva mantida** até conquistar as 10
províncias (conferindo crescimento do inimigo sem luta e queda
de energia lutando), em máquinas frescas o **ataque bárbaro sem
reserva**, a **deposição comandando pessoalmente sem reserva**,
**25 turnos de negligência** encerrando a campanha, volta ao
título e, em outra máquina fresca, início pelo fogo do joystick,
cursor com Q/I, alocação com a direita, fechamento do turno e
alocação mantida no turno 2 — **27/27 verificações em cada
versão** (CG6, RG6 e SG6), com previews de título e de jogo
gerados do próprio teste e conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.

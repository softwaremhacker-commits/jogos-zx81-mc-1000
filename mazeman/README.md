# MAZEMAN — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 62 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Unreal → Mazeman

O pedido era **Unreal**, mas as descrições públicas consultadas
**não confirmam edição ZX81** dele: *Unreal* é jogo de PC/Amiga
e *UnrealSpeccy* é emulador de ZX Spectrum. Por isso houve
**troca** para um clássico ZX81 confirmado ainda não convertido:
**Mazeman** (Abersoft, ZX81 de 16K, 1982), confirmado em resenha
da época na *Sinclair User* de setembro de 1982, que descreve o
labirinto de 30×20, os controles de cursor, o movimento contínuo
até bater na parede, os fantasmas ao acaso, a cápsula de energia
nos cantos que torna os fantasmas vulneráveis (com aviso quando
estão prestes a voltar ao normal), a vida extra aos 10.000 pontos
e o preço de £4,45. O slug `mazeman` estava livre nos slugs do
repositório e na pasta da sequência 62.

## O jogo

- **Labirinto:** coma todos os pontos (142 nesta conversão);
  limpar o labirinto vale +500 e repõe os pontos no nível
  seguinte.
- **Movimento contínuo:** uma vez andando, o Mazeman continua
  até bater numa parede ou você mudar a direção, como no
  original.
- **Fantasmas:** quatro, saem do centro um após o outro e
  rondam o labirinto; o toque custa uma vida (3 vidas).
- **Cápsula de energia:** nos quatro cantos; comê-la vale 50 e
  torna os fantasmas vulneráveis por alguns segundos — comer um
  fantasma vale 200, dobrando a cada um na mesma cápsula.
- **Pontos:** ponto 10, cápsula 50, fantasma 200–1600;
  **vida extra aos 10.000 pontos**, como no original.
- **Nível:** 1–3, tecla `A` no título (fantasmas mais rápidos).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `A`/`O` esquerda, `L`/`P` direita, `K` sobe,
  `S` desce, `M` fogo (acelera por instantes).
- **Joystick 1:** direções mudam o rumo, fogo acelera.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast` (12 fitas):

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `mazeman.wav/.cas`, `mazeman-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `mazeman-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `mazeman-sg6*.wav/.cas` |

Na versão CG6 o fundo é azul, as paredes são verdes, o Mazeman
e os pontos são amarelos e fantasmas e cápsulas são vermelhos
(fantasmas vulneráveis ficam verdes). Na versão SG6 a tela é
toda de blocos (o pino A/S é global na porta $80, sem misturar
texto com blocos): placar, painel e mensagens são desenhados em
letras de bloco. **O EMU1000 não renderiza SG6**; essa versão
foi conferida no harness próprio do smoke test, pelo datasheet
do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `mazeman.bin` | 11197 | $2CBD |
| `mazeman-basic.bin` | 10950 | $2E9B |
| `mazeman-mono.bin` | 11236 | $2CE4 |
| `mazeman-mono-basic.bin` | 10989 | $2EC2 |
| `mazeman-sg6.bin` | 11115 | $2C6B |
| `mazeman-sg6-basic.bin` | 10868 | $2E49 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Unreal → Mazeman está declarada acima e no cabeçalho
  do fonte: Unreal não teve edição ZX81 confirmada nas
  descrições públicas.
- Valores próprios desta conversão: labirinto 16×18 (o original
  era 30×20), 142 pontos, ponto 10/cápsula 50/fantasma
  200–1600, limpar o labirinto +500, 3 vidas, nível 1–3,
  fogo acelerando por instantes (o original não tinha fogo) e
  fantasmas com leve perseguição além da componente ao acaso
  descrita na resenha. Mantido das descrições públicas:
  movimento contínuo até a parede, cápsula nos cantos com
  fantasmas vulneráveis e vida extra aos 10.000 pontos.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (só as casas dos atores redesenham).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, **labirinto com pontos e 3 vidas**, **A
movendo e comendo pontos**, **movimento contínuo até a parede**,
**cápsula do canto tornando os fantasmas vulneráveis**, **fogo
acelerando**, **K subindo e L movendo**, **fantasma pegando e
custando uma vida**, em máquina fresca **as 3 vidas perdidas
encerrando o jogo** e volta ao título e, em outra máquina fresca,
início pelo fogo do joystick, movimento comendo pontos, fogo
acelerando, descida (Q) até a cápsula e subida (I) — **23/23
verificações em cada versão** (CG6, RG6 e SG6), com previews de
título e de jogo gerados do próprio teste e conferidos
visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.

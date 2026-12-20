# BANK ROBBER — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 35 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas do jogo. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado.

## Troca declarada: Escape from Colditz não é ZX81

O título pedido para esta vaga, *Escape from Colditz*, **não
teve edição ZX81 confirmada** nas descrições públicas: as
edições encontradas são de **ZX Spectrum e Dragon 32**
(Scorpion Software, 1983/1984, castelo futurista com robôs e
lasers), **TRS-80** (Stuart Wilkinson, 1981, aventura baseada no
jogo de tabuleiro) e **Sharp MZ-80K/80A** (Sharpsoft, 1981).
Existe um *Colditz Castle* holandês para ZX81, mas é outro jogo
(tabuleiro de estratégia para 2 a 5 jogadores), não o título
pedido. Por isso foi substituído, conforme a regra do conjunto,
por outro clássico ZX81 confirmado e ainda não convertido:
**Bank Robber**.

## Edição ZX81 confirmada

*Bank Robber* teve edição ZX81 confirmada em descrições
públicas: **Romik Software, 1983, ZX81 16K, 1 jogador** (lista
de jogos ZX81 e catálogo Sinclair Library, com resenhas da
época). Regras das descrições públicas: levar o máximo de
**dinheiro do banco, à esquerda, para a casa, à direita**,
correndo pela rua sob **chuva de meteoritos** — acerto tira uma
vida. **Tijolos** que caem, apanhados, **reconstroem um dos
três prédios de proteção** (escudos como os do Space Invaders,
que os meteoritos destroem); **pílulas** dão **vida extra**.
Banco e casa **só se entra com a porta aberta**, e as portas
fecham de vez em quando. São **20 níveis**, a **densidade dos
meteoritos é selecionável de 1 a 3** e, no fim, há uma
**classificação conforme o dinheiro levado**.

## O jogo

Você começa em casa, à direita. Corra até o banco (porta aberta
= escura; fechada = clara), pegue o saco de dinheiro e volte
para casa: cada entrega vale **100 pontos**. A cada duas
entregas sobe um nível, até o **nível 20**, com chuva mais
densa e meteoritos mais rápidos. Os **três prédios de proteção**
seguram meteoritos perdendo altura a cada impacto — embaixo
deles você está a salvo, mas eles vão sendo destruídos.
Apanhar um **tijolo** repara o prédio mais danificado; apanhar
uma **pílula** dá vida extra (máximo 5). São **3 vidas**;
meteorito na cabeça larga o dinheiro e recomeça de casa. No fim
de jogo, a classificação vai de **NOVATO** a **LENDA DO CRIME**
conforme as entregas. O recorde guarda a melhor pontuação da
sessão.

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o
baixo do joystick 1**):

- **Título:** `1`/`2`/`3` escolhem a **densidade** dos
  meteoritos; `M`, espaço ou ENTER começa pelo **teclado**; o
  **fogo do joystick** começa pelo joystick; `H` ajuda.
- **Teclado:** `O`/`P` corre para esquerda/direita (também
  `5`/`8`).
- **Joystick 1:** esquerda/direita corre do mesmo jeito.
- **ENTER** pausa/retoma, **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `bank-robber.wav/.cas`, `bank-robber-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `bank-robber-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `bank-robber-sg6*.wav/.cas` |

Na versão SG6 a tela é toda de blocos (o pino A/S é global na
porta $80, sem misturar texto com blocos): o placar é desenhado
em letras de bloco. **O EMU1000 não renderiza SG6**; essa
versão foi conferida no harness próprio do smoke test, pelo
datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `bank-robber.bin` | 10518 | $2A16 |
| `bank-robber-basic.bin` | 10271 | $2BF4 |
| `bank-robber-mono.bin` | 10553 | $2A39 |
| `bank-robber-mono-basic.bin` | 10306 | $2C17 |
| `bank-robber-sg6.bin` | 10344 | $2968 |
| `bank-robber-sg6-basic.bin` | 10097 | $2B46 |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- Os valores e ritmos onde as descrições públicas são omissas
  são a interpretação desta conversão: entrega vale 100, nível
  a cada duas entregas (até 20), 3 vidas (pílula até 5),
  escudos com 3 alturas, portas abertas por cerca de 8–10 s e
  fechadas por 3 s, proporções da chuva (meteoritos, tijolos e
  pílulas) e os nomes da classificação final. O que as
  descrições afirmam — banco à esquerda, casa à direita,
  meteoritos que matam, tijolo que reconstrói proteção, pílula
  de vida extra, portas que abrem e fecham, 20 níveis,
  densidade 1–3 e classificação pelo dinheiro — foi seguido.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de
  variáveis reinicializada, placar espelhado nas variáveis do
  modo, IRQ da ROM não encadeada e tick próprio de 368 Hz;
  matriz do teclado lida direto pelo AY-3-8910, com o
  registrador 7 reescrito a cada varredura; desenho
  incremental (só jogador, objetos e portas que mudam são
  redesenhados).
- As fitas usam `-Cz--fast`, pensado para emulador; em
  hardware real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a
matriz de teclado simulada, o mesmo roteiro nas três versões,
correndo pela rua e digitando de verdade: título, densidade
1–3, ajuda, início pelo teclado, corrida nos dois sentidos,
pausa, travessia banco→casa duas vezes com subida de nível,
porta fechada bloqueando e abrindo, tijolo reparando escudo,
pílula de vida extra, meteorito danificando escudo, meteorito
tirando vida, fim de jogo, nova partida e, em máquina fresca,
início e direções pelo joystick —
**31/31 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente. Nas travessias a chuva é limpa por poke
a cada passo para o roteiro ser determinístico, e
tijolo/pílula/meteoritos são forçados por poke apenas para
encurtar a queda; os objetos são testados separadamente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico
e a renderização SG6 fora do harness (o EMU1000 não renderiza
SG6). Isso só o teste na máquina/emulador do usuário confirma.

# Peek and Poke — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 395 da frente ZX 81 - MC 1000. As três caixas
de fósforos do livro, nos endereços **16514, 16515 e
16516** (o `REM AAA`), viram partida: o segredo **D**
(de 3 a 59) fica escondido na caixa 16514, o jogador faz
**POKE** do palpite na caixa 16515, o contador da caixa
16516 sobe a cada palpite e o **PEEK** devolve a pista —
baixo ou alto — apertando a faixa até achar o segredo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Jeweller and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Peek and Poke**, de **Tim Hartnell**, no livro
  **Getting Acquainted With Your ZX81** (Creative
  Computing Press, **1982**), páginas **89–90**;
- o corpo da edição confere a mecânica: a memória é
  explicada como uma mala de caixas de fósforos numeradas
  (os endereços) — **PEEK** olha dentro da caixa, **POKE**
  põe um número nela; o primeiro programa usa o `REM AAA`
  nos endereços 16514, 16515 e 16516, pokando **D**,
  **D−1** e **D+1** (com D maior que 2 e menor que 60) e
  mostrando a linha alterada com `LIST`; o segundo é o
  programa de adivinhar em que o segredo fica no endereço
  16514, o palpite é pokado em 16515, o número de
  palpites fica em 16516, as pistas são “too low”/“too
  high” e há limite de palpites.

Anti-duplicado: slug `peek-and-poke`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen, com espaço e tudo junto — livres
(`poker` é outro jogo, já convertido; o livro *Peek,
Poke, Byte and RAM*, citado como fonte de *Sink the
Bismarck*, é obra distinta). Candidatos descartados na
conferência, pelo corpo das edições: *Ol'Faithful*
(Sinclair Programs, julho/agosto de 1982, p. 41) é
programa de ZX80 no corpo, e *Strings and Ladders* foi
reivindicado por uma irmã da mesma sequência 395. As
irmãs da 395 reivindicaram `a-chancy-business`,
`change-speed-stop-and-pause` e `strings-and-ladders`,
sem colisão com este título. A pasta reservada
`cogitado-jeweller-rat/` foi renomeada para
`peek-and-poke/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 segredos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra as três caixas: `16514 ? D` (o segredo),
  `16515 POKE n` (o palpite atual, que começa em 31) e
  `16516 CONTA t/max` (palpites usados), além da pista do
  PEEK, da faixa ainda possível (`FAIXA 3-59`) e de uma
  régua com a posição do palpite.
- **O/P** ajusta o palpite de 1 em 1, **A/Z** de 10 em 10
  (ou as direções do joystick 1: esquerda/direita ±1,
  cima/baixo ±10); **M** (ou fogo) faz o **POKE** do
  palpite em 16515. Se o palpite é o segredo, acerto; se
  não, o PEEK responde **BAIXO!** ou **ALTO!** e a faixa
  aperta. Esgotar os palpites ou o tempo custa uma vida
  e mostra qual era o segredo.
- **Nível:** fácil dá 8 palpites e 30 s por rodada,
  normal 6 palpites e 25 s, difícil 5 palpites e 20 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e
  10 por acerto da sequência. **Cota:** 6 segredos
  (padrão) ou 10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T27 SEQ1`).

## Adaptações declaradas

- Os dois programas do capítulo (o `REM AAA` com D, D−1 e
  D+1 e o de adivinhar com segredo/palpite/contador nos
  endereços 16514–16516) foram fundidos numa partida solo
  curta: segredo sorteado de 3 a 59 por rodada, ajuste do
  palpite por teclas/joystick, POKE com M/fogo, pista
  baixo/alto, faixa que aperta, régua de posição, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm as caixas/endereços
  16514, 16515 e 16516, o `REM AAA`, a faixa de D (maior
  que 2, menor que 60), o contador de palpites e as
  pistas baixo/alto.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/peek-and-poke.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `peek-and-poke.wav` / `peek-and-poke.cas` | `peek-and-poke-basic.wav` / `peek-and-poke-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `peek-and-poke-mono.wav` / `peek-and-poke-mono.cas` | `peek-and-poke-mono-basic.wav` / `peek-and-poke-mono-basic.cas` |
| SG6 em blocos | `peek-and-poke-sg6.wav` / `peek-and-poke-sg6.cas` | `peek-and-poke-sg6-basic.wav` / `peek-and-poke-sg6-basic.cas` |

Na CG6, fundo azul, caixas e textos amarelos, destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (caixas,
  pista, faixa, régua e placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `peek-and-poke` | `$2B56` |
| `peek-and-poke-basic` | `$2D34` |
| `peek-and-poke-mono` | `$2B79` |
| `peek-and-poke-mono-basic` | `$2D57` |
| `peek-and-poke-sg6` | `$2C80` |
| `peek-and-poke-sg6-basic` | `$2E5E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  ajusta o palpite (±1/±10) até o segredo e faz POKE com
  M/fogo — fecha a cota de 6 pelo teclado, acerta pelo
  joystick 1 e perde as 3 vidas esgotando os palpites com
  um valor errado, além de Q inerte, pausa, cota 10 e
  níveis:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

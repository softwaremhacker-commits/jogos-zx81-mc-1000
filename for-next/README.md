# For/Next — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 393 da frente ZX 81 - MC 1000. Os laços
aninhados do livro viram partida de tempo: **J** corre de
1 a 6 por fora, **K** corre 2, 4, 6 por dentro, e o
jogador para o laço exatamente no par **J/K** pedido.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hatter and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **For/Next**, de **Tim Hartnell**, no livro **Making
  the Most of Your ZX81** (Reston, **1981**), páginas
  **16–17**;
- o corpo da edição confere a mecânica: o contador
  `FOR J = 1 TO 10` com `PRINT "J = ";J` e `NEXT J`, o
  laço aninhado `FOR K = 2 TO 6 STEP 2` (K vale 2, 4, 6)
  e o laço duplo com `FOR J = 1 TO 6` por fora.

Anti-duplicado: slug `for-next`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`fornext`, `for next` e com barra — livres. O primeiro
substituto cogitado, *Simple Decision Makers* (mesmo
livro, pp. 7–8), foi **abandonado por colisão**: uma irmã
da mesma sequência 393 reivindicou o mesmo substituto em
paralelo e passou a escrever na mesma pasta; a pasta dela
não foi tocada depois disso, e esta conversão seguiu em
`for-next/`. As demais irmãs da 393 reivindicaram
`random-numbers`, `russian-roulette`,
`building-a-library` e `simple-decision-makers`, sem
colisão com este título. Candidatos descartados na
conferência: *Strings and Ladders* (a seção contém
*Snakes and Ladders* e *Roadrace*, já convertidos),
*Slot/Fruit Machines* (colide com `slot-machine` e
`fruit-machine`), *Decision Maker — Mark II* (variante do
`decision-maker` já convertido) e *Back-Stabbers* /
*Incredible Disappearing Man* (grafias vizinhas de
`back-stabber` e `incredible-disappearing-ram`).

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra `FOR J = 1 TO 6`, `FOR K = 2 TO 6`,
  `STEP 2`, o par atual (`>> J3 K4 <<`), a escala de J com
  marcador e o alvo (`PARE EM J2 K2`). O estado corre pelos
  **18 pares** dos laços aninhados, sem parar.
- **M** (ou fogo do joystick 1) para o laço: acerta se o
  par atual é o alvo. Erro ou tempo esgotado custa uma
  vida e mostra onde parou (ou qual era o alvo).
- **Nível:** fácil roda mais devagar com 20 s por rodada,
  normal com 15 s, difícil mais rápido com 10 s; o laço
  acelera um pouco a cada acerto.
- Acerto vale 100 pontos, mais 5 por segundo restante e
  10 por acerto da sequência. **Cota:** 6 acertos (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`LACO2 T19 SEQ1`).

## Adaptações declaradas

- O contador e os laços aninhados do livro viraram partida
  solo curta: alvo J/K sorteado por rodada, parada no
  instante certo com M/fogo, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente. Do
  original vêm o `FOR J = 1 TO 6` externo, o
  `FOR K = 2 TO 6 STEP 2` interno com K valendo 2, 4, 6 e
  a ideia do contador que avança a cada `NEXT`.
- Controles do MC-1000 (M ou joystick 1 para parar o laço).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/for-next.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `for-next.wav` / `for-next.cas` | `for-next-basic.wav` / `for-next-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `for-next-mono.wav` / `for-next-mono.cas` | `for-next-mono-basic.wav` / `for-next-mono-basic.cas` |
| SG6 em blocos | `for-next-sg6.wav` / `for-next-sg6.cas` | `for-next-sg6-basic.wav` / `for-next-sg6-basic.cas` |

Na CG6, fundo azul, laço e textos amarelos, destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só o par atual, o marcador e as
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `for-next` | `$29A4` |
| `for-next-basic` | `$2B82` |
| `for-next-mono` | `$29CA` |
| `for-next-mono-basic` | `$2BA8` |
| `for-next-sg6` | `$2AD0` |
| `for-next-sg6-basic` | `$2CAE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  espera o laço entrar no estado alvo (ou fora dele, para
  a derrota) e segura M/fogo até o resultado mudar —
  fecha a cota de 6 pelo teclado, acerta pelo joystick 1
  e perde as 3 vidas parando fora do alvo, além de Q
  inerte, pausa, cota 10 e níveis:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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

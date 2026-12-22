# Home Run — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 369 da frente ZX 81 - MC 1000. Você é o
rebatedor: acerte a faixa e o taco de cada bola para
fazer home runs, sem rebater na faixa do defensor.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crab and
the Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Home Run**, de **Andrew Tierney**, type-in **ZX81**
  em BASIC;
- revista ***ZX Computing***, edição de
  **fevereiro/março de 1983**, página **107**;
- o índice de type-ins da revista registra o programa
  como `[G/1/B]` (jogo, ZX81, BASIC) — ou seja, há
  edição ZX81 confirmada, não é coluna de Spectrum.

Anti-duplicado: slug `home-run`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes `home run`/`home-run`/`homerun` — livres
(*Batsman Game* é outro jogo, já convertido).
Candidatos descartados: Knots (reivindicado por outro
conversor desta mesma sequência), Biorhythm Calculator
e Cheque Book Balancer (vizinhos de já convertidos) e
Circle, Conversion e Fireman (colidem com títulos já
convertidos). A pasta reservada `cogitado-crab-rat/`
foi renomeada para `home-run/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 rodadas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A bola vem numa de **6 faixas**: **lenta** nas faixas
  ímpares (1, 3, 5) e **rápida** nas pares (2, 4, 6),
  como mostra a linha de informação (ex.: `BOLAS8 F3
  LENTA`). **O/P** escolhe a faixa do taco, **A/Z**
  escolhe o taco — **CURTO** para bola lenta, **LONGO**
  para rápida, ou **ESPERA** para deixar passar — e
  **M** (ou fogo) rebate. No joystick 1, as direções e
  o fogo fazem o mesmo. A linha de mensagem mostra
  faixa e taco (ex.: `FAIXA 3 CURTO`).
- Faixa errada é **strike** e taco errado é **falta**:
  a bola passa e o turno conta. Acertar faixa e taco é
  **home run**, valendo os pontos da faixa (50 a 150).
- O **defensor** fica numa faixa e muda de faixa a cada
  arremesso — um passo para o lado, ou para qualquer
  faixa no nível difícil. Rebater certo na faixa dele é
  **pega no ar** e custa uma vida: nesse caso, use
  **ESPERA** para ele sair do caminho.
- **Meta:** fazer os home runs da meta antes de acabar
  o prazo em bolas. Fácil: 3 home runs em 12 bolas;
  normal: 4 em 10; difícil: 5 em 9. Estourar o prazo
  custa uma vida. Fechar a rodada vale 500 mais 10 por
  bola restante.
- **Cota:** 2 rodadas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, rodadas/cota e vidas; as
  linhas de informação mostram home runs/meta
  (`HOME RUNS 2/3`) e bolas/faixa/velocidade
  (`BOLAS8 F3 LENTA`).

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte; a
  mecânica detalhada do type-in não consta das
  descrições públicas consultadas, então a rebatida foi
  recriada do título: 6 faixas, bola lenta/rápida por
  faixa, taco curto/longo/espera, strike, falta,
  defensor que muda de faixa a cada arremesso, meta de
  home runs com prazo em bolas, cota de 2/3 rodadas,
  níveis, vidas, pontos e bônus — acréscimos do padrão
  da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/home-run.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `home-run.wav` / `home-run.cas` | `home-run-basic.wav` / `home-run-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `home-run-mono.wav` / `home-run-mono.cas` | `home-run-mono-basic.wav` / `home-run-mono-basic.cas` |
| SG6 em blocos | `home-run-sg6.wav` / `home-run-sg6.cas` | `home-run-sg6-basic.wav` / `home-run-sg6-basic.cas` |

Na CG6, céu azul, cerca e grama verdes, bola, rebatedor
e textos amarelos, defensor vermelho. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `home-run` | `$3495` |
| `home-run-basic` | `$3673` |
| `home-run-mono` | `$3438` |
| `home-run-mono-basic` | `$3616` |
| `home-run-sg6` | `$3424` |
| `home-run-sg6-basic` | `$3602` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  rebatedor que lê a faixa da bola e a do defensor,
  rebate com o taco certo e espera quando a bola vem
  na faixa do defensor — fecha a cota de 2 rodadas pelo
  teclado e uma rodada pelo joystick 1, além de espera,
  home run, pausa, cota 3 e derrota por strikes até o
  prazo das bolas acabar:
  - CG6: **98/98**;
  - RG6: **99/99** (checagem extra preto sobre branco);
  - SG6: **98/98**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

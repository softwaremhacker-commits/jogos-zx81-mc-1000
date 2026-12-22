# Lucky Dice — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 368 da frente ZX 81 - MC 1000. Dois dados
rolam na mesa: pare cada um na hora certa para a soma
bater exatamente a meta, apostando fichas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bee and the
Rat”** (fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Lucky Dice**, de **Colin James**, type-in **ZX81**
  em BASIC, na seção **The 1K Corral**;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1983**, página **26**;
- a lista de type-ins ZX80/81 da revista marca o programa
  como COMP 81 (ZX81), gênero jogo, linguagem BASIC.

Anti-duplicado: slug `lucky-dice`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes `luckydice` e `lucky die` — livres. Candidatos
descartados: Calculating VAT e Cheque Book Balancer
(colidem com VAT e Checkbook Balance já convertidos),
Eform (no corpo da edição é Spectrum, com conversão
possível ao ZX81) e Aqua Attack (já convertido como
Aqua-Attack). A pasta reservada `cogitado-bee-rat/` foi
renomeada para `lucky-dice/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 somas exatas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A cada rodada uma **meta** de soma aparece e os dois
  dados rolam na mesa. **M** (ou fogo) para o dado da vez:
  primeiro o da esquerda, depois o da direita. O marcador
  sob o dado mostra qual está rolando.
- **O/P** ajusta a **aposta** de 1 a 3 fichas antes de
  parar os dados. Começa-se com 10 fichas.
- **Soma exata:** 100 pontos por ficha apostada, mais 2
  por segundo restante, e as fichas apostadas voltam em
  dobro. **Par** (dados iguais) na soma exata dá bônus de
  50. **Quase** (a um da meta) vale 25 pontos. **Erro**
  perde as fichas apostadas.
- O **tempo** da rodada corre na mesa; se esgotar sem
  parar os dois dados, perde-se uma vida. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **Nível:** fácil — meta 5–9, 20 segundos, dados lentos;
  normal — meta 4–10, 16 segundos; difícil — meta 3–11,
  12 segundos, dados rápidos.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, somas exatas/cota e vidas; as
  linhas de informação mostram meta/aposta e
  dados/tempo.

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte; a
  mecânica detalhada do type-in não consta das
  descrições públicas consultadas, então o jogo foi
  recriado do título: parar os dois dados rolando para
  somar a meta exata, aposta de 1 a 3 fichas, bônus de
  par, pontos por quase, tempo por rodada, cota de 6/10
  somas exatas, níveis, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/lucky-dice.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `lucky-dice.wav` / `lucky-dice.cas` | `lucky-dice-basic.wav` / `lucky-dice-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `lucky-dice-mono.wav` / `lucky-dice-mono.cas` | `lucky-dice-mono-basic.wav` / `lucky-dice-mono-basic.cas` |
| SG6 em blocos | `lucky-dice-sg6.wav` / `lucky-dice-sg6.cas` | `lucky-dice-sg6-basic.wav` / `lucky-dice-sg6-basic.cas` |

Na CG6, mesa azul, dados vermelhos com pontos amarelos,
feltro verde e textos amarelos/vermelhos. Na RG6, dados
pretos com pontos brancos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas, e a cena só é reconstruída
  quando dados, aposta ou marcador mudam.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `lucky-dice` | `$36CD` |
| `lucky-dice-basic` | `$38AB` |
| `lucky-dice-mono` | `$369C` |
| `lucky-dice-mono-basic` | `$387A` |
| `lucky-dice-sg6` | `$3726` |
| `lucky-dice-sg6-basic` | `$3904` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  para os dados na soma exata (compensando o valor real
  do primeiro dado no segundo) — fecha a cota de 6 pelo
  teclado e uma soma exata pelo joystick 1, além de
  quase, aposta, pausa, cota 10 e derrota por tempo
  esgotado:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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

# Jump Sort — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 609 da frente ZX 81 - MC 1000, fila A. Ordene a
lista de palavras prevendo as trocas da ordenação por
saltos: o par destacado está a um salto de distância, e
você decide se ele já está em ordem ou se precisa trocar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Crestedbuttemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um programa ZX81/TS1000 confirmado ainda não
convertido:

- **Jump Sort**, programa da revista ***Synchro-Sette***,
  **vol. 2, n. 1, janeiro de 1983**, página **14** (revista de
  assinatura para Sinclair ZX-81 / TS-1000; no sumário,
  “Jump Sort — visual sort program”);
- o corpo da edição confere a mecânica: programa em BASIC
  do ZX81 (FAST/SLOW, `DIM A$(20,11)`, `PRINT AT`) que
  ordena 20 palavras mostrando as trocas na tela, com o
  salto caindo pela metade (`M=20`, depois `M=INT(M/2)`) e a
  comparação `A$(I)>A$(J)` decidindo a troca das variáveis.
  Não é Spectrum nem ZX80.

Anti-duplicado: slug `jump-sort`, título, variantes com e
sem hífen e fonte revista+edição+página foram conferidos nos
três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as pastas já reservadas nas
sequências 609 e 610 do lote, reconferidas logo após
renomear a pasta reservada para `jump-sort/` e antes de
finalizar — livres.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 listas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada lista tem **8 palavras** embaralhadas (ABELHA, BALEIA,
  CAVALO, ELEFANTE, FOCA, GATO, JACARE, ZEBRA), com uma barra
  proporcional ao posto alfabético. O par marcado com `>`
  está a um **salto** de distância: o salto começa em **4**,
  depois cai para **2** e para **1**, como no original.
- Preveja a troca: **O** (ou esquerda no joystick 1) mantém
  o par, se já estiver em ordem alfabética; **P** (ou
  direita) troca, se estiver fora de ordem. Acerto vale
  **+20**. Erro — ou o tempo da decisão acabar — conta erro
  e o programa faz a troca certa; **3 erros** na lista
  custam uma vida.
- Lista ordenada vale **+50**. O tempo por decisão é de
  5/4/3 segundos conforme o nível (A) fácil/normal/difícil.
- **Cota:** 6 listas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, listas/cota e vidas; a linha de
  informação mostra lista, salto e tempo (`L1 SALTO 4 T5`).

## Adaptações declaradas

- Do original vêm a ordenação visual de palavras, o salto
  que cai pela metade e a comparação que decide a troca.
  Para virar partida jogável, a lista cai de 20 para 8
  palavras em português e o jogador prevê manter ou trocar
  cada par antes de o programa executar a troca; tempo por
  decisão, erros, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/jump-sort.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `jump-sort.wav` / `jump-sort.cas` | `jump-sort-basic.wav` / `jump-sort-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `jump-sort-mono.wav` / `jump-sort-mono.cas` | `jump-sort-mono-basic.wav` / `jump-sort-mono-basic.cas` |
| SG6 em blocos | `jump-sort-sg6.wav` / `jump-sort-sg6.cas` | `jump-sort-sg6-basic.wav` / `jump-sort-sg6-basic.cas` |

Na CG6, fundo azul, palavras em amarelo, par destacado e
informações em vermelho. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas do par anterior e do par
  novo e as linhas alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `jump-sort` | `$29B4` |
| `jump-sort-basic` | `$2B92` |
| `jump-sort-mono` | `$29D4` |
| `jump-sort-mono-basic` | `$2BB2` |
| `jump-sort-sg6` | `$2ACE` |
| `jump-sort-sg6-basic` | `$2CAC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  postos da lista e decide manter/trocar cada par — fecha a
  cota de 6 listas pelo teclado e uma lista pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota pelos 3 erros
  repetidos (tempo esgotado):
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

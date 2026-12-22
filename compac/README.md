# Compac — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 351 da frente ZX 81 - MC 1000. Labirinto
azul cheio de pontos amarelos: coma todos fugindo dos
dois guardiões vermelhos que perseguem você pelos
corredores — e vire o caçador com a pílula dos cantos.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Stag and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Compac**, type-in **ZX81** de **Colin Hogg** e
  **J. Dave Rogers**;
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1984**, página **100**;
- o corpo da edição confere: o sumário anuncia
  “Compac 100 — Colin Hogg and J Dave Rogers have not
  only produced an excellent maze game for us, but they
  have gone out of their way to describe exactly how
  such games tick”.

Anti-duplicado: slug `compac`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-stag-dog/` foi renomeada para
`compac/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública (jogo de labirinto), com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 labirintos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move para esquerda/direita e **A/Z** para
  cima/baixo (ou direções do joystick 1) pelo labirinto
  20×10. Coma os **87 pontos** (10 pontos cada) para
  vencer o labirinto: 150 pontos mais o tempo que
  sobrou.
- Dois **guardiões** perseguem você pelo caminho mais
  curto, com um tanto de acaso. Encostar num guardião
  custa uma vida; tempo esgotado também.
- As quatro **pílulas** dos cantos valem 50 pontos e
  invertem a caça por alguns segundos: os guardiões
  fogem, andam mais devagar e, se comidos, valem 200
  pontos e saem de cena até o poder acabar, voltando
  então ao centro.
- Depois de 25 pontos comidos surge uma **fruta bônus**
  perto da partida: vale 300 pontos.
- **M** (ou fogo) é o **impulso**: avança duas casas na
  direção atual, com recarga de cerca de 3 segundos —
  bom para escapar de um corredor apertado.
- **Nível:** no fácil os guardiões andam devagar, a
  pílula dura 15 s e o prazo é de 120 s; no normal,
  pílula de 12 s e 100 s; no difícil, guardiões
  rápidos, pílula de 9 s e 80 s.
- **Cota:** 3 labirintos (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, labirintos/cota e vidas; as
  linhas de informação mostram pontos comidos
  (`PONTO 9/87`) e poder e tempo (`PODER 0 T 119`).

## Adaptações declaradas

- Labirinto em grade com pontos, pílulas nos cantos,
  dois guardiões perseguidores, fruta bônus, impulso
  em **M**/fogo, cota de 3/5 labirintos, níveis, vidas,
  pontos e prazo por rodada — recriação a partir do
  título e da descrição pública (“excellent maze
  game”), no padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/compac.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `compac.wav` / `compac.cas` | `compac-basic.wav` / `compac-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `compac-mono.wav` / `compac-mono.cas` | `compac-mono-basic.wav` / `compac-mono-basic.cas` |
| SG6 em blocos | `compac-sg6.wav` / `compac-sg6.cas` | `compac-sg6-basic.wav` / `compac-sg6-basic.cas` |

Na CG6, fundo azul, paredes verdes, pontos, pílulas,
jogador e textos amarelos, guardiões vermelhos (verdes
quando assustados). Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `compac` | `$3749` |
| `compac-basic` | `$3927` |
| `compac-mono` | `$370B` |
| `compac-mono-basic` | `$38E9` |
| `compac-sg6` | `$3757` |
| `compac-sg6-basic` | `$3935` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê jogador, guardiões, poder e a grade do labirinto,
  busca os pontos desviando das paredes, fugindo dos
  guardiões e caçando-os sob o efeito da pílula —
  vence a cota de 3 labirintos pelo teclado e um pelo
  joystick 1, além de impulso, metade com vida extra,
  pausa, cota 5 e derrota indo até os guardiões:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

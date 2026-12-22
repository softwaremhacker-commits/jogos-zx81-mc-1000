# Formula 1 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 353 da frente ZX 81 - MC 1000 (conversões de jogos
do Sinclair ZX81 para o CCE MC-1000).

## Origem e troca declarada

O cogitado desta sequência era **"The Frog and the Snake"**
(fábula de Esopo). A busca não encontrou edição ZX81/TS1000
confirmada desse título — só o Frogger, já convertido no
conjunto. Pela regra de troca, foi convertido um type-in
ZX81 confirmado ainda não convertido:

**Formula 1**, de **P. Crighton**, publicado na revista
**ZX Computing, edição de junho/julho de 1985, páginas
114–115**, na seção "ZX81 GAME" do corpo da edição
(conferido no exemplar digitalizado). Na descrição da
revista: a estrada rola pela tela, o carro do jogador é um
"H" dirigido com as teclas de cursor 5/8, desviando das
bordas pretas e dos outros carros ("H" invertidos), que
ficam mais numerosos conforme o placar sobe; há rastro de
pneus atrás do carro, e bater mostra o placar e entra a
rotina de recordes com iniciais.

Nenhuma ROM, código, arte ou listagem do original foi
copiada: a mecânica foi recriada a partir do título e da
descrição pública da revista, com as adaptações declaradas
abaixo.

### Anti-duplicado

Título e slug `formula-1` conferidos livres no catálogo do
conjunto, em `repo/` e em todas as `sequencia-*/`, incluindo
variantes de grafia (`formula-one`, `f1`) e a fonte
revista+edição+página. Grand Prix (PSS), 3D Grand Prix
(DK'Tronics) e Grand Prix Driver (ZX Computing, out/nov
1983, p. 13) são outros jogos, de outras fontes, já
convertidos. Candidatos descartados na conferência do corpo
das edições: Paintpad, Clearance e Generate são Spectrum
(Sinclair Programs, set/out 1982); Alphabet Sort já estava
convertido como Alphabetical Sorting; Cheque Book Balancer
tinha risco de ser o mesmo programa de Checkbook Balance,
do mesmo autor.

## Como jogar

A estrada rola de cima para baixo e faz curvas; seu carro
(o "H" amarelo) fica na penúltima fileira. Desvie das
zebras das bordas e dos carros rivais (o "H" vermelho),
que descem pela pista em número crescente, e ultrapasse
até cumprir a cota.

- **O/P** (ou joystick 1: esquerda/direita) dirige.
- **A/Z** (joystick: cima/baixo) troca a marcha, de 1 a 3:
  marcha maior rola a estrada mais rápido e dá mais pontos
  por distância, mas sobra menos tempo para desviar.
- **M** (ou fogo do joystick) dispara o turbo: 3 por vida,
  acelera a rolagem por alguns segundos e dobra os pontos
  de distância enquanto dura.
- Cada ultrapassagem vale **50 pontos**; cada fileira de
  estrada vale pontos iguais à marcha (dobrados no turbo);
  a estrela que aparece de vez em quando vale **100**.
- Bater na borda ou num rival custa uma vida. São **3
  vidas**; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- No título, **A** escolhe o nível (fácil/normal/difícil —
  muda largura da pista, velocidade e tráfego), **B** a
  cota (**8 ou 12 ultrapassagens**), **H** abre a ajuda.
  Quem começa escolhe o controle: **ENTER/M/espaço** joga
  no teclado, **9/Y/1/I/Q** no joystick 1, sem misturar.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, ultrapassagens/cota e vidas; as
  linhas de informação mostram marcha/distância
  (`MARCHA3 DIST57`) e turbos/largura da pista
  (`TURBO2 PISTA11`).

## Adaptações declaradas

- Do original vêm a estrada rolando, o carro "H" dirigido
  pelas teclas de cursor, as bordas, os rivais "H" cada vez
  mais numerosos e o rastro de pneus. A rotina de recordes
  com iniciais virou o recorde de pontos da sessão, no
  padrão da frente.
- Marchas 1–3, turbo, estrela de bônus, curvas com zebras,
  placas na grama, níveis, vidas, cota de ultrapassagens,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/formula-1.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `formula-1.wav` / `formula-1.cas` | `formula-1-basic.wav` / `formula-1-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `formula-1-mono.wav` / `formula-1-mono.cas` | `formula-1-mono-basic.wav` / `formula-1-mono-basic.cas` |
| SG6 em blocos | `formula-1-sg6.wav` / `formula-1-sg6.cas` | `formula-1-sg6-basic.wav` / `formula-1-sg6-basic.cas` |

Na CG6, grama verde, asfalto azul, zebras e rivais
vermelhos, carro, faixa central, placas e textos amarelos.
Na RG6, desenhos pretos sobre fundo branco, com o asfalto
pontilhado. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas, e só nos quadros em que algo muda
  (rolagem, direção, batida).
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `formula-1` | `$3918` |
| `formula-1-basic` | `$3AF6` |
| `formula-1-mono` | `$38D6` |
| `formula-1-mono-basic` | `$3AB4` |
| `formula-1-sg6` | `$3923` |
| `formula-1-sg6-basic` | `$3B01` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição do carro, bordas da pista e rivais na grade, mira
  o centro da pista desviando das colunas com rival, sobe
  para a marcha 3 e fecha a cota de 8 ultrapassagens pelo
  teclado, além de direção, marchas, turbo, Q inerte,
  metade com vida extra, pausa/R/T, cota 12, joystick 1
  (incluindo o "baixo" e 2 ultrapassagens) e derrota
  batendo na borda até zerar as vidas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

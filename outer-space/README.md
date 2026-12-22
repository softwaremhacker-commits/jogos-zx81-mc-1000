# Outer Space — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 390 da frente ZX 81 - MC 1000. A nave **“A”**
voa numa arena de estrelas recolhendo **cristais** que
caem, desviando de **asteroides** e disparando pulso na
coluna. Seis cristais fecham o setor.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Carver and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Outer Space**, de **Ian Rogers**, type-in ZX81 na
  coluna **The 1K Corral** da revista **ZX Computing**,
  **junho/julho de 1984**, página **39**;
- o sumário da edição confere o programa como ZX81
  (código G/1/B na lista de type-ins da revista: jogo,
  ZX81, BASIC), não Spectrum nem ZX80.

Anti-duplicado: slug `outer-space`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `outer space`, `outerspace` e `outer-space`
(sem ocorrência). Também foram descartados candidatos
que colidem com variantes já convertidas:
3-Dimensional Cubes (`three-dimensional-cubes`, mesma
fonte), Calculating VAT (`vat`), House Name File
(`house-names`), Lissajous Sketchpad (`auto-lissajous`,
mesma página), Four in a Row (`connect-four`), Moon
Lander (`moonlander`) e Number Guess
(`guess-the-number`). A pasta reservada
`cogitado-carver-rat/` foi renomeada para `outer-space/`
só após confirmar que o destino não existia; as irmãs da
sequência 390 reivindicaram `sine-curves`, `pesky-piksy`
e `space-age-graphics`, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 setores), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A arena tem 16 colunas e 8 fileiras de estrelas.
  **O/P** e **A/Z** (ou o joystick 1) **movem a nave**
  nas quatro direções; **M** (ou fogo) dispara o
  **pulso**, que destrói o asteroide mais próximo na
  mesma coluna, acima da nave.
- **Cristais “+”** caem devagar e valem **50 pontos**;
  recolher **6** fecha o setor, que vale **100 pontos**
  mais 2 por segundo restante. Pulso certeiro vale
  **20** e asteroide que sai por baixo vale **5**.
  **Bater num asteroide** ou o **tempo acabar** custa
  **uma vida**; a nave volta ao centro de baixo, com
  breve invulnerabilidade, e o tempo do setor recomeça
  (os cristais já recolhidos ficam).
- **Nível (A):** 3/4/5 asteroides, queda mais rápida e
  tempo por setor de 50/45/40 segundos
  (fácil/normal/difícil).
- **Cota:** 3 setores (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, setores/cota e vidas; a linha
  de informação mostra o setor, o tempo e os cristais.

## Adaptações declaradas

- Do original vêm o título e o tema espacial de programa
  de 1K. A arena de 16×8 com estrelas, a nave “A”, os
  cristais que caem, os asteroides com deriva lateral, o
  pulso na coluna, os 6 cristais por setor, o tempo por
  setor, as vidas, a cota de 3/5 setores, os níveis, os
  pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta.
- Na SG6 a tela vai em blocos, com arena, nave e placar
  também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/outer-space.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `outer-space.wav` / `outer-space.cas` | `outer-space-basic.wav` / `outer-space-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `outer-space-mono.wav` / `outer-space-mono.cas` | `outer-space-mono-basic.wav` / `outer-space-mono-basic.cas` |
| SG6 em blocos | `outer-space-sg6.wav` / `outer-space-sg6.cas` | `outer-space-sg6-basic.wav` / `outer-space-sg6-basic.cas` |

Na CG6, fundo azul do espaço com texto amarelo e
destaques em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as fileiras da arena que
  mudaram (cache por fileira), a informação e o placar
  são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `outer-space` | `$3651` |
| `outer-space-basic` | `$382F` |
| `outer-space-mono` | `$3674` |
| `outer-space-mono-basic` | `$3852` |
| `outer-space-sg6` | `$377D` |
| `outer-space-sg6-basic` | `$395B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê nave, cristais e asteroides da memória, recolhe os
  cristais desviando e atirando — movimentos nas quatro
  direções, Q inerte no teclado, cota de 3 setores pelo
  teclado com vida extra na metade, pausa, cota 5, setor
  pelo joystick 1 e derrota buscando asteroides:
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

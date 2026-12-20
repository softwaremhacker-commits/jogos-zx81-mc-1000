# Starblasters — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 276 da frente ZX 81 - MC 1000. Defenda um setor do
espaço dos alienígenas invasores com o raio de íons: eles vêm
da direita, atiram de volta e podem invadir o setor.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolf and the
Kid”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Starblasters** (também grafado *Star Blasters*), de
  **Dan Tandberg**, type-in **ZX81/TS1000**;
- revista ***SYNC***, **v3 n1**, **janeiro/fevereiro de
  1983**, página **99**;
- a descrição pública confirma: defender um setor do espaço
  das naves alienígenas invasoras com um poderoso raio de
  íons; os alienígenas atiram de volta, podem destruir a nave
  ou invadir o setor; o combate é um contra um, em ondas de
  dificuldade crescente.

Anti-duplicado: slug `starblasters`, variante
`star-blasters`, título, autor e fonte revista+edição+página
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados: Carol (Sinclair Programs,
dezembro de 1983, p. 82) e Banana Leap (setembro de 1983,
p. 53), por o corpo da edição provar que são de Spectrum,
não ZX81; e Applejack (abril de 1984, p. 50), por já ser o
Apple Jack convertido da mesma página. A pasta reservada
`the-wolf-and-the-kid/` foi renomeada para `starblasters/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 abates), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- **O/P** move a nave para esquerda/direita, **A/Z** para
  cima/baixo e **M** (ou fogo) dispara o raio de íons. No
  joystick 1, as direções e o fogo fazem o mesmo.
- O setor é uma arena 20×10 com estrelas. O **alienígena**
  (vermelho) vem da direita derivando na vertical; alinhar a
  nave na fileira dele e disparar o raio abate por **+100** e
  conta para a cota. Cada abate abre uma onda nova, com outro
  alienígena.
- As **cargas** do raio são limitadas (começa com 8, cada
  abate repõe +2): errar a fileira gasta a carga.
- O alienígena **atira de volta** de tempos em tempos: o tiro
  na fileira da nave tira **escudo** (4 mais 2 por nível, de
  um total de 20); escudo zerado custa uma vida (a vida nova
  repõe o escudo e dá +4 cargas).
- Se o alienígena **chegar à nave**, ele invade o setor e
  custa uma vida na hora.
- Níveis: fácil tem alienígena lento que atira pouco, normal
  é o meio-termo e difícil acelera o avanço e a cadência do
  tiro dele.
- **Cota:** 6 abates (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, abates/cota, vidas e escudo (com a
  barra), além de onda e quantos faltam (`ONDA n FALTAM m`).

## Adaptações declaradas

- A arena 20×10 com estrelas, a deriva vertical célula a
  célula, as cargas limitadas do raio, os valores de
  escudo/dano, níveis, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente; do original vêm a defesa do
  setor um contra um, o raio de íons, o tiro de volta e a
  invasão do setor.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/starblasters.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `starblasters.wav` / `starblasters.cas` | `starblasters-basic.wav` / `starblasters-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `starblasters-mono.wav` / `starblasters-mono.cas` | `starblasters-mono-basic.wav` / `starblasters-mono-basic.cas` |
| SG6 em blocos | `starblasters-sg6.wav` / `starblasters-sg6.cas` | `starblasters-sg6-basic.wav` / `starblasters-sg6-basic.cas` |

Na CG6, espaço azul, nave e raio amarelos, alienígena e tiro
dele vermelhos e estrelas verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, nave/raio amarelos, alienígena e
tiro vermelhos e estrelas verdes em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `starblasters` | `$30BE` |
| `starblasters-basic` | `$329C` |
| `starblasters-mono` | `$3097` |
| `starblasters-mono-basic` | `$3275` |
| `starblasters-sg6` | `$30AD` |
| `starblasters-sg6-basic` | `$328B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que alinha
  a nave na fileira do alienígena e dispara o raio, espera o
  tiro de volta dele, abate a cota de 6 pelo teclado e um pelo
  joystick 1, além de invasão até perder vida, pausa, cota 10
  e derrota:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.

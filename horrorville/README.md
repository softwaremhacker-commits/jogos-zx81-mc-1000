# Horrorville — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 323 da frente ZX 81 - MC 1000. Na vila
assombrada, pegue as 3 chaves de cada noite e saia pela
porta antes que o tempo acabe, fugindo dos fantasmas que
perseguem você pelos becos.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and the
Pig”** (fábula de Esopo, Perry 526). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Horrorville**, de **N. Alexander**, type-in **ZX81
  16K**;
- revista ***ZX Computing***, edição de **verão de 1982**
  (nº 1), páginas **96–98**;
- o sumário da edição confere: aventura 16K para donos
  corajosos de ZX81. Tourist Trap, da mesma edição
  (pp. 38–41), é ZX80 4K no corpo da edição e foi
  descartado.

Anti-duplicado: slug `horrorville` (e a variante
`horror-ville`), título e fonte revista+edição+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/` — livres. A pasta reservada
`cogitado-ass-pig/` foi renomeada para `horrorville/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 noites), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem o herói pela grade 16×8 da vila
  (no joystick 1, as quatro direções). **M** (ou fogo)
  acende a vela.
- Cada noite tem **3 chaves** escondidas nos becos. Pegar
  uma chave vale **50 pontos**. Com as 3, a **porta** no
  canto inferior direito se abre: sair vale **100 mais o
  tempo restante**. Tentar a porta sem as chaves só avisa
  que faltam chaves.
- Os **fantasmas** perseguem o herói (com um passo
  aleatório de vez em quando). Ser pego custa uma vida e
  volta ao começo da noite, mantendo as chaves. Se o
  **tempo esgotar**, custa uma vida e a noite recomeça.
- A **vela** (6 por noite) paralisa os fantasmas por
  alguns segundos e bane para longe os que estiverem
  perto, valendo **30 pontos** por fantasma banido.
- O **nível** muda o número e a velocidade dos fantasmas
  e o tempo de cada noite: fácil **2 fantasmas/90 s**,
  normal **3/75 s**, difícil **4/60 s**.
- **Cota:** 3 noites (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, noites/cota e vidas; as linhas
  de informação mostram chaves, tempo, velas e fantasmas.

## Adaptações declaradas

- A aventura do original vira uma grade 16×8 de becos com
  3 mapas que se alternam a cada noite, chaves em lugares
  sorteados, porta de saída e fantasmas perseguidores —
  partida solo curta no padrão da frente.
- Vela que paralisa e bane, tempo por noite, cota de 3/5
  noites, níveis com fantasmas e tempo, vidas, pontos e
  bônus são acréscimos do padrão da frente. Do original
  vêm o título, o clima de aventura de terror no ZX81 16K
  e a vila assombrada.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/horrorville.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `horrorville.wav` / `horrorville.cas` | `horrorville-basic.wav` / `horrorville-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `horrorville-mono.wav` / `horrorville-mono.cas` | `horrorville-mono-basic.wav` / `horrorville-mono-basic.cas` |
| SG6 em blocos | `horrorville-sg6.wav` / `horrorville-sg6.cas` | `horrorville-sg6-basic.wav` / `horrorville-sg6-basic.cas` |

Na CG6, fundo azul, muros verdes, herói vermelho, chaves e
fantasmas amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade e
  as linhas de painel alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `horrorville` | `$3620` |
| `horrorville-basic` | `$37FE` |
| `horrorville-mono` | `$3641` |
| `horrorville-mono-basic` | `$381F` |
| `horrorville-sg6` | `$35F1` |
| `horrorville-sg6-basic` | `$37CF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade, busca as chaves e a porta fugindo dos fantasmas
  e acendendo a vela — fecha a cota de 3 noites pelo
  teclado e uma noite pelo joystick 1, além de vela,
  vida extra na metade da cota, pausa, cota 5 e derrota
  esperando os fantasmas pegarem:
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

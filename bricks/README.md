# Bricks — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 581 da frente ZX 81 - MC 1000. Uma parede de
84 tijolos na base da tela, uma nave pelo topo e bombas:
destrua os tijolos antes que a parede, que sobe conforme
diminui, tome conta da arena.

## Origem e troca declarada

O cogitado reservado da sequência era **“Neskowinmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Bricks**, type-in para **ZX81 16K**, seção
  **Open Forum**;
- revista ***Popular Computing Weekly***, vol. 1, nº **23**,
  **23 de setembro de 1982**, primeira página do Open Forum;
- o corpo da edição confere: o cabeçalho diz “on ZX81”,
  84 tijolos colocados na base da tela para serem removidos
  a bomba por uma nave que vai e volta pelo topo, com a
  velocidade da nave escolhida pelo jogador, as fileiras de
  tijolos avançando para o topo conforme o número diminui e
  a missão de destruir todos antes de chegarem ao topo — é
  material do ZX81, não de Spectrum nem de ZX80. (Armadilha
  conferida: o Rocket Blaster da edição de 17/06/1982 é
  VIC-20, e o Digger da mesma edição já foi convertido de
  outra fonte.)

Anti-duplicado: slug `bricks`, título e fonte
revista+edição+seção foram conferidos nos três catálogos
(principal, faixa B e faixa C), em `repo/` e em todas as
pastas `sequencia-*/` — livres (23 Bricks, Brick Catcher,
Brick Buster e Brick-Stop, já convertidos, são outros
jogos). A pasta reservada
`cogitado-neskowinmen-apprentice-rat/` foi renomeada para
`bricks/` logo ao decidir o substituto, e as pastas de
`sequencia-581/` e `sequencia-582/` foram reconferidas
antes de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (42 ou 84 tijolos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A nave anda com **O/P** (esquerda/direita) e **A/Z**
  (sobe/desce) — ou com as direções do joystick 1. **M**
  (ou fogo) solta a bomba, uma por vez.
- A parede tem **14 colunas × 6 fileiras = 84 tijolos**.
  A bomba destrói o tijolo do topo da coluna em que cai:
  tijolo vale **10 pontos** e limpar uma coluna dá **+20**.
- A cada **14 tijolos** destruídos a parede sobe um degrau
  em direção ao topo, como no original.
- Bomba que cai no chão, por uma coluna já limpa, custa
  **1 das 3 vidas**.
- **Cota:** 42 tijolos (padrão) ou os 84 da parede inteira.
  Na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante. O nível
  muda a velocidade da nave — no original, era o jogador
  quem escolhia a velocidade da nave.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tijolos/cota e vidas; a linha de
  informação mostra quantos tijolos restam na parede e
  quantos degraus ela já subiu (`PAREDE 74 SOBE 0`) e a
  barra verde marca o avanço na cota.

## Adaptações declaradas

- No original a nave vai e volta sozinha pelo topo e o
  jogador escolhe a velocidade dela e o momento da bomba;
  aqui a nave é comandada com O/P/A/Z (ou joystick 1) e a
  escolha de velocidade virou o nível **A** do título.
- Parede em grade 14×6, uma bomba por vez, pontos por
  tijolo e por coluna limpa, subida em degraus a cada 14
  tijolos, vidas, cota 42/84, vida extra na metade e bônus
  final são acréscimos do padrão da frente para partida
  solo curta. Do original vêm o título, os 84 tijolos na
  base, o bombardeio a partir da nave no topo, a parede
  que avança para o topo e a missão de destruir todos.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/bricks.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bricks.wav` / `bricks.cas` | `bricks-basic.wav` / `bricks-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bricks-mono.wav` / `bricks-mono.cas` | `bricks-mono-basic.wav` / `bricks-mono-basic.cas` |
| SG6 em blocos | `bricks-sg6.wav` / `bricks-sg6.cas` | `bricks-sg6-basic.wav` / `bricks-sg6-basic.cas` |

Na CG6, céu azul, parede de fileiras vermelhas e amarelas,
nave vermelha, bomba e textos amarelos, chão verde. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto (parede de uma cor
só, pois a cor da SG6 é por célula), com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só nave e bomba são apagadas e
  redesenhadas quando se movem, o tijolo atingido é apagado
  sozinho, a parede inteira só é redesenhada quando sobe um
  degrau, e as linhas de texto só são reescritas quando
  mudam.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bricks` | `$2E7B` |
| `bricks-basic` | `$3059` |
| `bricks-mono` | `$2E73` |
| `bricks-mono-basic` | `$3051` |
| `bricks-sg6` | `$2FBF` |
| `bricks-sg6-basic` | `$319D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  bombardeiro que lê a altura das colunas, leva a nave ao
  centro da primeira coluna com tijolos e solta a bomba —
  cumpre a cota de 42 pelo teclado, destrói tijolo pelo
  joystick 1 e perde soltando bombas sobre uma coluna já
  limpa, além de nave nas quatro direções nos dois
  controles, Q inerte, pausa, cota 84 e vida extra na
  metade:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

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

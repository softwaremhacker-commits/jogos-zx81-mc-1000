# Minotaur — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 490 da frente ZX 81 - MC 1000. Você está preso no
labirinto com o minotauro: pegue os três tesouros para abrir
a porta, saia — e não deixe o monstro encurralar você.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Signalboxmen
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas e listas
consultadas. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Minotaur**, de **Kevin Tutte**, type-in para **ZX81**
  publicado na ***Sinclair User*** de **março de 1983**,
  **p. 72**;
- o índice The Type Fantastic registra o programa na lista
  ZX80/81 da revista com código de computador **81**, tipo
  **jogo** e linguagem **BASIC**;
- carta do próprio autor, publicada depois na seção de
  cartas da revista, confirma o corpo do jogo: ele corrige
  duas linhas da listagem de março porque, sem os espaços
  inversos, as bordas verticais do labirinto não se formavam
  e o minotauro saía andando pela borda da tela, travando o
  programa. Ou seja: labirinto com bordas e um minotauro que
  anda por ele.

Anti-duplicado: slug `minotaur`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia e de slug com
e sem hífen — livres (não há outro Minotaur/Minotauro como
título convertido; a palavra só aparece como monstro dentro
de outros jogos). A pasta reservada
`cogitado-signalboxmen-apprentice-rat/` foi renomeada para
`minotaur/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 tesouros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem você pelo labirinto (no joystick 1,
  as direções fazem o mesmo). Cada labirinto tem **3
  tesouros**; pegando os três, a **porta** no canto abre e
  sair por ela leva ao labirinto seguinte, valendo **100 +
  segundos restantes**.
- O **minotauro** persegue você pelo caminho mais curto. Se
  ele alcançar você, ou se o tempo acabar, custa uma vida e
  você recomeça o mesmo labirinto (os tesouros já pegos
  continuam pegos).
- Você deixa um **fio** por onde passa: o minotauro anda mais
  devagar sobre o fio. **M** (ou fogo) atira uma **pedra** na
  direção que você está olhando — são 3 por tentativa; se
  acertar o minotauro, ele fica atordoado por alguns
  segundos e você ganha 20 pontos.
- Tesouro vale **50 + 25 por nível**. **Nível fácil:** 30 s
  por labirinto e minotauro lento. **Normal:** 26 s.
  **Difícil:** 22 s e minotauro rápido. Os labirintos
  alternam dois desenhos próprios, espelhados a cada volta.
- **Cota:** 6 tesouros (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, tesouros/cota e vidas, o número do
  labirinto e `TEMPO` com as pedras restantes.

## Adaptações declaradas

- Do original vêm o labirinto com bordas e o minotauro que
  anda por ele perseguindo o jogador. Os desenhos dos
  labirintos são próprios (dois traçados 20×10, espelhados
  nas voltas seguintes).
- Tesouros que abrem a porta, o fio que atrasa o monstro,
  as pedras que atordoam, o relógio por labirinto, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/minotaur.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `minotaur.wav` / `minotaur.cas` | `minotaur-basic.wav` / `minotaur-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `minotaur-mono.wav` / `minotaur-mono.cas` | `minotaur-mono-basic.wav` / `minotaur-mono-basic.cas` |
| SG6 em blocos | `minotaur-sg6.wav` / `minotaur-sg6.cas` | `minotaur-sg6-basic.wav` / `minotaur-sg6-basic.cas` |

Na CG6, labirinto azul, paredes e herói amarelos, minotauro
e porta fechada vermelhos, tesouros, fio e porta aberta
verdes. Na RG6, desenhos pretos sobre fundo branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas do labirinto
  20×10 são redesenhadas; a perseguição do minotauro usa
  busca em largura (caminho mais curto) a cada passo dele.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `minotaur` | `$3C68` |
| `minotaur-basic` | `$3E46` |
| `minotaur-mono` | `$3C2F` |
| `minotaur-mono-basic` | `$3E0D` |
| `minotaur-sg6` | `$3B4B` |
| `minotaur-sg6-basic` | `$3D29` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que navega
  pelo labirinto lendo a grade, atira pedra, coleta os 3
  tesouros, sai pela porta, fecha a cota de 6 pelo teclado,
  deixa o tempo esgotar, além de pausa, cota 10, nível
  difícil e derrota pelo joystick 1:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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

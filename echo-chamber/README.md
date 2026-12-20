# Echo Chamber — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 293 da frente ZX 81 - MC 1000. Um número decimal
aparece na caverna do eco, some, e você precisa lembrar
dele entre quatro cartões — enquanto o morcego voa e a
gota cruza o teto para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Old Woman and
the Physician”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Echo Chamber**, listagem ZX81 de **Tim Hartnell** em
  ***Making the Most of Your ZX81*** (Reston, **1981**),
  seção “Doing it in Your Head”, **pp. 66–67**;
- o corpo da seção confere a mecânica: o programa põe na
  tela um número decimal entre 0 e 1, o jogador o memoriza,
  espera um tempo que **cresce a cada tentativa** e então
  digita o número de volta; há apelidos conforme o
  desempenho (kiddo, smart one, genius, computer freak) e
  um número de tentativas sorteado a cada partida.

Anti-duplicado: slug `echo-chamber`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen —
livres. Um primeiro substituto cogitado, Toying with the
Muse (do mesmo livro, p. 36), foi abandonado porque outro
conversor da mesma sequência criou essa pasta antes. A
pasta reservada `the-old-woman-and-the-physician/` foi
renomeada para `echo-chamber/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 números), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra **“LEMBRE 0.xxx”** por alguns segundos
  na caverna, com os anéis do eco no centro e o morcego
  voando. Depois o número some (“QUAL O NUMERO?”) e surgem
  **quatro cartões**: o certo e três vizinhos que mudam a
  primeira, a segunda ou a última casa. **O/P** e **A/Z**
  movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Nível fácil:** 3 casas decimais, 30 s para responder.
  **Normal:** 4 casas, 25 s. **Difícil:** 5 casas (até
  0.29999, limite do inteiro de 16 bits), 20 s, com o
  centro do eco piscando. A **vista encolhe a cada rodada**
  (de cerca de 6 s até 2,5 s) — é a espera crescente do
  original, invertida para caber no ritmo da frente.
- O apelido sobe com os acertos — **NOVATO, ESPERTO,
  GENIO, CEREBRO** — como os apelidos do original.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  número certo (“ERA …”).
- A **gota** cruza o teto de tempos em tempos (aviso “GOTA
  VEM!”); se atravessar a caverna antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 números (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o número a
  lembrar ou a pergunta, e apelido, tempo e ecos
  (`NOVATO T25 ECO 2`).

## Adaptações declaradas

- Do original vêm lembrar um decimal entre 0 e 1, a espera
  que aperta a cada tentativa, os apelidos de desempenho e
  o clima de teste de memória. Aqui o número tem 3/4/5
  casas por nível (o original usava o decimal cheio do
  RND), a espera virou vista que encolhe, a resposta é por
  cartões em vez de digitada, e os apelidos sobem com os
  acertos em vez de sorteados.
- A caverna do eco com estalactites, anéis, morcego e a
  gota que rouba tempo, o relógio por rodada, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
  Desenhos próprios.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/echo-chamber.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `echo-chamber.wav` / `echo-chamber.cas` | `echo-chamber-basic.wav` / `echo-chamber-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `echo-chamber-mono.wav` / `echo-chamber-mono.cas` | `echo-chamber-mono-basic.wav` / `echo-chamber-mono-basic.cas` |
| SG6 em blocos | `echo-chamber-sg6.wav` / `echo-chamber-sg6.cas` | `echo-chamber-sg6-basic.wav` / `echo-chamber-sg6-basic.cas` |

Na CG6, caverna azul, estalactites, anéis e cartões
amarelos, musgo e chão verdes, gota e cursor vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos e os cartões em fonte de blocos
3×5.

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
| `echo-chamber` | `$3534` |
| `echo-chamber-basic` | `$3712` |
| `echo-chamber-mono` | `$34C3` |
| `echo-chamber-mono-basic` | `$36A1` |
| `echo-chamber-sg6` | `$34C7` |
| `echo-chamber-sg6-basic` | `$36A5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a vista do número e a gota
  cruzar e roubar tempo, acerta e erra de propósito, fecha
  a cota de 6 números pelo teclado, deixa o tempo esgotar,
  além de pausa, cota 10, nível difícil e derrota pelo
  joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

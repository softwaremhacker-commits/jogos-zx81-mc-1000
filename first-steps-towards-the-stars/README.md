# First Steps Towards the Stars — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 294 da frente ZX 81 - MC 1000. Sua nave está
presa num timewarp atrás de um tesouro: a cada turno um
dos dois inimigos da expedição surge como perigo, e você
precisa acertar a ação que é a fraqueza dele antes que o
escudo acabe ou o timewarp feche.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pomegranate,
the Apple and the Bramble”** (fábula de Esopo). Não foi
localizada edição ZX81/TS1000 confirmada desse título —
só a fábula. Pela regra de troca da frente, ele foi
substituído por um clássico ZX81 confirmado ainda não
convertido:

- **First Steps Towards the Stars**, listagem ZX81 de
  **Tim Hartnell** em ***Making the Most of Your ZX81***
  (Reston, **1981**), **p. 62**;
- o corpo da página confere a mecânica: é o núcleo de um
  jogo de guerra espacial para o ZX81 básico — o jogador
  nomeia o tesouro e dois inimigos, e a tela mostra
  escudo, tempo do timewarp (16 unidades) e o perigo da
  vez; a cada turno, ou o inimigo acerta e o escudo cai,
  ou o inimigo cai, o escudo sobe e a nave fica mais
  perto do tesouro, até resgatá-lo, o escudo acabar ou o
  timewarp implodir.

Anti-duplicado: slug `first-steps-towards-the-stars`,
título e fonte foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres. A pasta reservada
`the-pomegranate-the-apple-and-the-bramble/` foi renomeada
para `first-steps-towards-the-stars/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 tesouros), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada expedição sorteia um tesouro (OURO, CRISTAL, MAPA
  ou COROA) e um par de inimigos que se alternam no
  perigo. A tela mostra **“PERIGO …”**, a nave inimiga no
  centro, sua nave à esquerda, o portão do timewarp e o
  tesouro à direita, e a linha `ESC 5 T16 R0/3` (escudo,
  unidades do timewarp e rumo). Surgem **quatro cartões
  de ação** embaralhados — **TIRO, PULSO, DESVIO, ESCUDO**
  — e a certa é a fraqueza do inimigo: **PIRATA: TIRO,
  ROBO: PULSO, COMETA: DESVIO, GUARDIAO: ESCUDO** (a
  ajuda lista a tabela). **O/P** e **A/Z** movem o cursor
  e **M** (ou fogo) confirma. No joystick 1, as direções
  e o fogo fazem o mesmo.
- **Acerto:** o inimigo cai, escudo +1 (teto 8) e rumo
  +1; com 3 vitórias (4 no difícil) o tesouro é seu.
  **Erro:** escudo −1. Cada turno gasta 1 das **16
  unidades** do timewarp; escudo ou tempo zerados custam
  uma vida e a expedição recomeça.
- **Nível fácil:** escudo inicial 5, 45 s por expedição e
  a fraqueza é mostrada na tela. **Normal:** escudo 4,
  35 s, sem mostrar a fraqueza. **Difícil:** escudo 3,
  25 s, rumo de 4 vitórias e o centro da nave inimiga
  piscando.
- A patente sobe com os tesouros — **CADETE, PILOTO,
  CAPITAO, ALMIRANTE**. Derrubar um inimigo vale
  **50 + 25 por nível + unidades restantes**; resgatar o
  tesouro dá mais 100.
- O **meteoro** cruza o topo de tempos em tempos (aviso
  “METEORO VEM!”); se atravessar a cena antes do fim da
  expedição, rouba **5 s** do relógio.
- **Cota:** 2 tesouros (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, tesouros/cota e vidas, o perigo
  ou a fraqueza, e escudo, tempo e rumo.

## Adaptações declaradas

- Do original vêm o tesouro atrás do timewarp, os dois
  inimigos se alternando, escudo e tempo de 16 unidades
  na tela, escudo que sobe ao derrubar e cai ao ser
  atingido, e a implosão do timewarp. Aqui o tesouro e o
  par de inimigos são sorteados em vez de digitados, o
  cara-ou-coroa de cada turno virou escolher a ação da
  fraqueza entre quatro cartões, e o resgate é garantido
  ao completar o rumo de 3/4 vitórias em vez da chance de
  20% a cada vitória do original.
- A cena espacial com estrelas, planeta, portão e naves,
  o meteoro que rouba tempo, o relógio por expedição,
  patentes, pontos, vidas, cota e bônus são acréscimos
  do padrão da frente. Desenhos próprios.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/first-steps-towards-the-stars.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `first-steps-towards-the-stars.wav` / `first-steps-towards-the-stars.cas` | `first-steps-towards-the-stars-basic.wav` / `first-steps-towards-the-stars-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `first-steps-towards-the-stars-mono.wav` / `first-steps-towards-the-stars-mono.cas` | `first-steps-towards-the-stars-mono-basic.wav` / `first-steps-towards-the-stars-mono-basic.cas` |
| SG6 em blocos | `first-steps-towards-the-stars-sg6.wav` / `first-steps-towards-the-stars-sg6.cas` | `first-steps-towards-the-stars-sg6-basic.wav` / `first-steps-towards-the-stars-sg6-basic.cas` |

Na CG6, espaço azul, estrelas e cartões amarelos, perigo
e cursor vermelhos, nave e planeta verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos e os cartões em fonte de blocos 3×5.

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
| `first-steps-towards-the-stars` | `$367E` |
| `first-steps-towards-the-stars-basic` | `$385C` |
| `first-steps-towards-the-stars-mono` | `$360D` |
| `first-steps-towards-the-stars-mono-basic` | `$37EB` |
| `first-steps-towards-the-stars-sg6` | `$3611` |
| `first-steps-towards-the-stars-sg6-basic` | `$37EF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o meteoro cruzar e roubar
  tempo, acerta e erra de propósito (erro baixa o
  escudo), fecha a cota de 2 tesouros pelo teclado, deixa
  o tempo esgotar, além de pausa, cota 3, nível difícil e
  derrota pelo joystick 1:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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

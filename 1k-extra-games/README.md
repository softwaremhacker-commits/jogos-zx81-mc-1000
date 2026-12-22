# 1K Extra Games — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 469 da frente ZX 81 - MC 1000.
A seção de jogos extras de 1K do livro vira
quiz: diante de uma pergunta sobre a
seção, escolhe-se, entre quatro cartões,
a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Lighthousekeepers Apprentice and the Rat"**
(grafia sem apóstrofo). Não foi localizada
edição ZX81/TS1000 confirmada desse título
nas buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **1K Extra Games**, seção marcada na
  **p. 107** do sumário (corpo nas
  **pp. 106–109**) de **Getting Acquainted
  With Your ZX81**, de **Tim Hartnell**
  (Creative Computing Press, **1982**;
  copyright UK 1981): o corpo apresenta
  jogos de 1K de **Alastair Gourlay** —
  **Towers of Hanoi** (transferir os cinco
  anéis da torre um para a três), **Blockout**
  (teclas 5 a 8 para desviar dos blocos e
  alcançar o alvo à direita), **Salvador**
  (desenhar e apagar com a tecla O),
  **Bandit** (começa com 50 dólares, cada
  jogada custa 5) e **Dodge City** (teclas
  1 e 4 para desviar dos blocos que sobem);
- o sumário e o corpo da edição conferem:
  a seção 1K Extra Games vem depois de
  Draughts e antes de Converting Programs
  (p. 110). É material do ZX81, não de
  Spectrum nem de ZX80.

Anti-duplicado: slug `1k-extra-games`,
título, variantes `extra-games` e
`one-k-extra-games` e fonte
livro+ano+seção+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as pastas criadas
em paralelo na sequência 469 — livres.
Substitutos abandonados por colisão nesta
tarefa: **Echochamber** (é o Echo Chamber
já convertido), **Moon Lander** (colide com
Moonlander/Lunar Lander já convertidos) e
**Zombie** (colide com Zombies já
convertido). A pasta reservada
`cogitado-lighthousekeepers-apprentice-rat/`
foi renomeada para `1k-extra-games/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com as
  7 perguntas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, tiradas da seção: **TORRES?**
  (cinco anéis mudam de torre),
  **BLOCKOUT?** (desvia-se com as teclas
  5 a 8), **SALVADOR?** (desenha e apaga
  com a tecla O), **BANDIT?** (começa com
  50 dólares), **DODGE?** (desvia-se com as
  teclas 1 e 4), **AUTOR?** (Alastair
  Gourlay) e **PAGINA?** (o sumário marca
  a p. 107).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (3/4/6, 1 A 4/6 A 9/
  Z E M, P/M/Z, 20/100/5, 5 E 8/Z E M/2 E 3,
  Vickers/Logan/Toms, 101/110/98); **M**
  (ou fogo) confirma. Erro ou tempo esgotado
  custa uma vida, e a mensagem mostra o
  valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de BANDIT e DODGE.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência com
  listagens de jogos de 1K; virou partida
  solo curta: quiz de 4 cartões sobre as
  7 perguntas da seção, com distratores
  vizinhos, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Da
  seção vêm o tema, o título e os fatos
  (cinco anéis, teclas 5 a 8, tecla O,
  50 dólares, teclas 1 e 4, Gourlay, p. 107).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/1k-extra-games.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `1k-extra-games.wav` / `.cas` | `1k-extra-games-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `1k-extra-games-mono.wav` / `.cas` | `1k-extra-games-mono-basic.wav` / `.cas` |
| SG6 em blocos | `1k-extra-games-sg6.wav` / `.cas` | `1k-extra-games-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `1k-extra-games` | `$35BF` |
| `1k-extra-games-basic` | `$379D` |
| `1k-extra-games-mono` | `$35E2` |
| `1k-extra-games-mono-basic` | `$37C0` |
| `1k-extra-games-sg6` | `$3763` |
| `1k-extra-games-sg6-basic` | `$3941` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa da seção,
  cartões distintos e resposta única, move
  o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além
  de Q inerte, pausa, cota 10 e derrota por
  erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

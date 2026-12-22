# Hangperson — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 375 da frente ZX 81 - MC 1000. Forca reversa
na noite azul: a forca à esquerda, a lua, a coruja e a
árvore à direita. Quem adivinha é o computador — você
escolhe a palavra e marca onde fica cada letra que ele
chuta. Se ele errar letras demais, o boneco se completa
e a palavra é sua; se ele completar a palavra, a forca
vence.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Old Man and
the Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Hangperson**, type-in ZX81 em *49 Explosive Games
  for the ZX81* (Tim Hartnell, ed., Interface, **1981**),
  **p. 39**;
- o corpo do livro confere: a descrição pública diz, em
  substância, que é a forca ao contrário — você pensa
  uma palavra e o computador tenta adivinhá-la, chutando
  letras; você responde em que posição da palavra a
  letra está (ou zero, se não estiver), e o computador
  tem 10 erros para acertar.

Anti-duplicado: slug `hangperson`, título e variantes
(`hang-person`, `hang person`) e a fonte livro+ano+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/` — livres. É distinto do Hangman e
do Spectral Hangman já convertidos, nos quais quem
adivinha a palavra é o jogador. Candidato descartado na
conferência: Magic Square, da mesma obra (p. 36), já
está dentro de Magical Mischief. A pasta reservada
`cogitado-oldman-rat/` foi renomeada para `hangperson/`
só após confirmar que o destino não existia e que nenhum
outro conversor da sequência reivindicava o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 palavras), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra **quatro cartões de palavra**: uma
  de letras raras (ZUMBI, QUIBE, JIBOIA, XICARA…) e três
  armadilhas de letras comuns (TARDE, ESCOLA, ROTINA…).
  **O/P** e **A/Z** movem o cursor e **M** (ou fogo)
  escolhe a palavra secreta. No joystick 1, as direções
  e o fogo fazem o mesmo.
- O computador chuta letras na **ordem de frequência do
  português** (A, E, O, S, R, I, N, D, M, U, T, C, L, P,
  V, G, H, Q, B, F, Z, J, X, K, Y, W). Para cada chute,
  marque com **M** todas as casas em que a letra aparece
  — ou nenhuma, se ela não estiver na palavra —, leve o
  cursor ao **OK** (O/P, ou A para pular ao OK) e
  confirme com **M**. A marcação é conferida: marca
  errada custa **5 s** e o chute se repete.
- Cada letra que o computador erra desenha uma parte do
  boneco. **Nível fácil:** palavras de 5 letras, ele pode
  errar **8** letras, 60 s por rodada. **Normal:** 6
  letras, **10** erros (o limite do original), 50 s.
  **Difícil:** 6 letras, **12** erros, 45 s. Palavra de
  letras comuns ele completa antes do limite — e aí
  você perde uma vida; tempo esgotado também custa vida.
- Cada marcação certa vale **5**; derrotar o computador
  vale **50 + 25 por nível + segundos restantes**.
- **Cota:** 6 palavras (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, palavras/cota e vidas, a letra
  chutada com os erros dele (`LETRA E ERRO 1/8`) e o
  tempo (`TEMPO 58 PAL 0`).

## Adaptações declaradas

- No original, a palavra é só pensada e o jogador
  responde as posições de cabeça, na confiança. Aqui a
  palavra é **escolhida entre quatro cartões** (palavras
  pt-BR próprias, sem acentos), para a marcação ser
  conferida pelo jogo e a escolha da palavra virar a
  estratégia: letras raras derrotam a ordem de
  frequência, letras comuns entregam a palavra. Do
  original vêm a forca reversa, o chute letra a letra, a
  resposta por posições e o limite de 10 erros (no nível
  normal; 8 no fácil e 12 no difícil).
- Relógio por rodada, marca errada custando 5 s, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
  Forca, boneco, lua, coruja, árvore e desenhos são
  próprios, em pt-BR sem acentos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/hangperson.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hangperson.wav` / `hangperson.cas` | `hangperson-basic.wav` / `hangperson-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hangperson-mono.wav` / `hangperson-mono.cas` | `hangperson-mono-basic.wav` / `hangperson-mono-basic.cas` |
| SG6 em blocos | `hangperson-sg6.wav` / `hangperson-sg6.cas` | `hangperson-sg6-basic.wav` / `hangperson-sg6-basic.cas` |

Na CG6, noite azul, forca e letras amarelas, cabeça e
corda vermelhas, árvore e chão verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos e as casas em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `hangperson` | `$3A3A` |
| `hangperson-basic` | `$3C18` |
| `hangperson-mono` | `$39C9` |
| `hangperson-mono-basic` | `$3BA7` |
| `hangperson-sg6` | `$3909` |
| `hangperson-sg6-basic` | `$3AE7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  escolhe a palavra rara e marca as casas de cada chute,
  erra uma marcação de propósito, cai numa armadilha,
  fecha a cota de 6 palavras pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 10, nível difícil e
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
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

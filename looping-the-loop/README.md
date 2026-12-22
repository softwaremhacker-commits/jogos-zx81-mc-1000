# Looping the Loop — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 601 da frente ZX 81 - MC 1000.
Laços em código de máquina do Z80: `JP` que
pula longe, `JR` que volta poucos bytes, `CP`
que testa a flag e para o laço. O jogador
escolhe a resposta certa entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Jacksonmen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da
frente, ele foi substituído por um título ZX81
confirmado ainda não convertido:

- **Looping the Loop**, artigo/type-in ZX81,
  revista **SYNC**, vol. **3**, n. **2**,
  março/abril de **1983**, pp. **54, 56 e 58**
  (autor não localizado);
- o corpo é ZX81/TS1000 — não Spectrum nem
  ZX80: laços em código de máquina do Z80, `JP`
  e `JR`, `CP` e flags, soma de 1 a 10,
  multiplicação por somas repetidas e
  otimização com `INC`/`DEC`.

Anti-duplicado: slug `looping-the-loop`, título
e variantes com e sem hífen, e fonte
revista+edição+página foram conferidos nos três
catálogos, em `repo/` e em todas as pastas
`sequencia-*/` — livres (`looping` e
`the-looping-chapter-section` são o capítulo 12
do manual do ZX81, outra fonte e outra página).

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40), no estilo de
  listagem: soma de 1 até N com `CP`; produto
  por somas repetidas com `DEC A`; byte baixo
  do endereço do `JP`; alcance máximo do `JR`
  (127 bytes); valor de A em que o `CP` para o
  laço; bytes do `DEC A` (1, contra 2 do
  `SUB A,1`); e bytes que a otimização encurta
  (3: tira o `CP 0` e troca `SUB` por `DEC`).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (resposta ±1 e +2); **M**
  (ou fogo) confirma. Erro ou tempo esgotado
  custa uma vida.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do alcance do `JR` e da
  otimização. **Cota:** 6 acertos (padrão) ou
  10. São 3 vidas; na metade da cota ganha-se
  uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O artigo original ensina os laços em código
  de máquina; virou partida solo curta: quiz de
  4 cartões sobre soma, produto, byte baixo do
  `JP`, alcance do `JR`, parada do `CP`, bytes
  do `DEC` e otimização, com valores sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Do artigo
  vêm o tema e a sintaxe `JP`/`JR`/`CP`/`DEC`.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/looping-the-loop.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `looping-the-loop.wav` / `.cas` | `looping-the-loop-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `looping-the-loop-mono.wav` / `.cas` | `looping-the-loop-mono-basic.wav` / `.cas` |
| SG6 em blocos | `looping-the-loop-sg6.wav` / `.cas` | `looping-the-loop-sg6-basic.wav` / `.cas` |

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
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `looping-the-loop` | `$3357` |
| `looping-the-loop-basic` | `$3535` |
| `looping-the-loop-mono` | `$337A` |
| `looping-the-loop-mono-basic` | `$3558` |
| `looping-the-loop-sg6` | `$34FB` |
| `looping-the-loop-sg6-basic` | `$36D9` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores, recalcula
  a resposta certa do laço, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar
  a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10
  e derrota por erros:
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

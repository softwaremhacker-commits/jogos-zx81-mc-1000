# Mandalas — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 434 da frente ZX 81 - MC 1000.
A mandala vira partida de simetria: pontos dos
4 quadrantes, diâmetro, voltas, grade, novelos
e área. O jogador escolhe a resposta certa
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Ninjas Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas — é conto/fábula clássica.
Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado ainda
não convertido:

- **Mandalas**, type-in ZX81/TS1000 da coluna
  *Just for Fun* da revista **SYNC**, **vol. 3,
  nº 4**, **junho/julho de 1983**; a coluna sai
  nas páginas **85 e 116–118** da edição, com
  Horizontal Bar Graph, Isosceles Triangle,
  Mandalas e Name Program;
- o índice da edição (Timex/Sinclair Computers)
  lista a coluna e os autores Michael Schultz,
  Randy Adams e Jody Koenig, sem separar autor
  e página de cada programa — por isso a fonte
  é citada pela coluna e suas páginas, sem
  atribuir autor específico ao Mandalas.

Anti-duplicado: slug `mandalas`, título e fonte
revista+edição+páginas da coluna foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen, com espaço e tudo junto —
livres. *Mandala Checkers* (70 Games for the
Timex/Sinclair 1000 and 1500, 1983, p. 99) é
outro programa e não foi reusado. A pasta
reservada `cogitado-ninjas-apprentice-rat/` foi
renomeada para `mandalas/` só após confirmar
que o destino não existia.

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
  no quadro (linhas 10–40): o total de pontos da
  mandala de 4 quadrantes com A pontos cada
  (4× A); o diâmetro de raio A (2× A); os pontos
  das voltas, a 12 por volta; as células da
  grade quadrada de lado N (N×N); os pontos por
  quadrante do total dado (total/4); os novelos
  de 20 fios do total de fios dado; e a área do
  fator D (D×D).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do quadrante e da área.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um programa curto de desenho de
  mandalas da coluna *Just for Fun*; virou
  partida solo curta: quiz de 4 cartões sobre a
  simetria da mandala (4 quadrantes, diâmetro,
  voltas, grade, novelos e área), 7 perguntas
  girando com valores sorteados, distratores,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original
  vêm o título e o tema do desenho simétrico.
- As regras de cada conta (total 4× quadrante,
  diâmetro 2× raio, 12 pontos por volta, grade
  N×N, total/4 por quadrante, novelos de 20
  fios, área D×D) são valores redondos de
  exercício, declarados no enunciado de cada
  pergunta e na ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/mandalas.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mandalas.wav` / `.cas` | `mandalas-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mandalas-mono.wav` / `.cas` | `mandalas-mono-basic.wav` / `.cas` |
| SG6 em blocos | `mandalas-sg6.wav` / `.cas` | `mandalas-sg6-basic.wav` / `.cas` |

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
| `mandalas` | `$3365` |
| `mandalas-basic` | `$3543` |
| `mandalas-mono` | `$3388` |
| `mandalas-mono-basic` | `$3566` |
| `mandalas-sg6` | `$3509` |
| `mandalas-sg6-basic` | `$36E7` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, recalcula
  a resposta certa da forma e do valor
  perguntado, confere distratores distintos e
  na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota
  por erros:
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

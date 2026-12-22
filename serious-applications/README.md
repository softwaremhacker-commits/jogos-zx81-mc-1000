# Serious Applications — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 433 da frente ZX 81 - MC 1000.
Os programas sérios do ZX81: oval, espiral,
seno, quadrado, média, juros e variância. O
jogador escolhe a resposta certa entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Ronins Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da frente,
ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **Serious Applications**, seção de programas
  ZX81 em **Getting Acquainted With Your ZX81**,
  de **Tim Hartnell** (Creative Computing Press,
  **1982**), página **6**;
- o sumário do livro foi conferido: a seção abre
  a parte séria do livro (oval pesado, espirais,
  curvas senoidais e afins), seguida, na mesma
  parte, de quadrados, média aritmética, juros
  e variância — os temas das perguntas.

Anti-duplicado: slug `serious-applications`,
título e fonte livro+ano+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres.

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
  no quadro (linhas 10–40): a largura do oval de
  semi-eixo A (2× A); o raio final da espiral que
  cresce 2 por volta; os pontos do seno, a 12
  por ciclo; o quadrado do número (N×N); a média
  de 4 da soma dada; os juros de 1 ano a 5% do
  capital dado; e a variância da diferença dada
  (D×D).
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
  extras nas perguntas da média e da variância.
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

- O original é uma seção de programas sérios do
  ZX81; virou partida solo curta: quiz de
  4 cartões sobre oval, espiral, seno, quadrado,
  média, juros e variância, 7 perguntas girando
  com valores sorteados, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original
  vêm o tema e os programas da seção.
- As regras de cada conta (largura 2× A, raio
  +2 por volta, seno a 12 pontos por ciclo,
  média de 4, juros de 5% ao ano, variância D×D)
  são valores redondos de exercício, declarados
  no enunciado de cada pergunta e na ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/serious-applications.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `serious-applications.wav` / `.cas` | `serious-applications-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `serious-applications-mono.wav` / `.cas` | `serious-applications-mono-basic.wav` / `.cas` |
| SG6 em blocos | `serious-applications-sg6.wav` / `.cas` | `serious-applications-sg6-basic.wav` / `.cas` |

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
| `serious-applications` | `$338A` |
| `serious-applications-basic` | `$3568` |
| `serious-applications-mono` | `$33AD` |
| `serious-applications-mono-basic` | `$358B` |
| `serious-applications-sg6` | `$352E` |
| `serious-applications-sg6-basic` | `$370C` |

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

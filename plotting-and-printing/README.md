# Plotting and Printing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 468 da frente ZX 81 - MC 1000.
A seção de desenho do ZX81 vira quiz:
diante de uma pergunta sobre a seção,
escolhe-se, entre quatro cartões, a
resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Milkmen Apprentice and the Rat"** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — só conto/fábula clássica e
resultados sem relação com o ZX81. Pela
regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Plotting and Printing**, seção
  **p. 22**, de **Getting Acquainted With
  Your ZX81**, de **Tim Hartnell** (Creative
  Computing Press, **1982**): a seção das
  facilidades de PLOT/UNPLOT e PRINT AT do
  ZX81 (e do ZX80 de ROM nova), com quatro
  programas — Pattern-Master, Capriccio
  (grade fina 62×40 com PLOT e UNPLOT),
  Butterfly (mais simples, cabe em 1K) e
  Star-Map (galáxia de astros sobre fundo
  preto); sem as linhas de PAUSE, o
  Pattern-Master roda em modo SLOW;
- o sumário e o corpo da edição conferem:
  a seção abre na p. 22 e os programas
  seguem nas pp. 22–24. É material do
  ZX81, não de Spectrum nem de ZX80.

Anti-duplicado: slug `plotting-and-printing`,
título e fonte livro+ano+seção+página
foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 468 —
livres. Distinto dos programas da seção já
convertidos um a um (Pattern-Master,
Capriccio, Butterfly e Star-Map, de outras
páginas/entradas). Substitutos abandonados
por colisão nesta tarefa: **Pinning the Tail
on a Donkey** (The ZX81 Pocket Book, 1981,
p. 9 — já convertido como Pin the Tail, da
mesma fonte/página) e **Jumping Jack Rabbit**
(Getting Acquainted With Your ZX81, 1982,
pp. 20–21 — já convertido como Jumping
Jackrabbit, da mesma fonte/páginas). A pasta
reservada `cogitado-milkmen-apprentice-rat/`
foi renomeada para `plotting-and-printing/`
só após confirmar que o destino não existia.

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
  em ciclo, tiradas da seção: **PAGINA** (a
  seção começa na p. 22), **QUANTOS** (quatro
  programas seguem), **GRADE** (Capriccio
  desenha em 62×40), **RAM** (Butterfly cabe
  em 1K), **CEU** (Star-Map cria astros),
  **FUNCAO** (Capriccio usa PLOT e UNPLOT) e
  **MODO** (sem PAUSE, Pattern-Master roda
  em SLOW).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (17/25/26, 3/5/2,
  32×24/64×48/20×10, 2K/16K/8K); **M** (ou
  fogo) confirma. Erro ou tempo esgotado
  custa uma vida, e a mensagem mostra o
  valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de RAM e CEU.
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

- A seção original é texto com quatro
  listagens de desenho; virou partida solo
  curta: quiz de 4 cartões sobre as
  7 perguntas da seção, com distratores
  vizinhos, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Da
  seção vêm o tema, o título e os fatos
  (p. 22, quatro programas, grade 62×40,
  Butterfly em 1K, astros do Star-Map,
  PLOT/UNPLOT e modo SLOW).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/plotting-and-printing.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `plotting-and-printing.wav` / `.cas` | `plotting-and-printing-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `plotting-and-printing-mono.wav` / `.cas` | `plotting-and-printing-mono-basic.wav` / `.cas` |
| SG6 em blocos | `plotting-and-printing-sg6.wav` / `.cas` | `plotting-and-printing-sg6-basic.wav` / `.cas` |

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
| `plotting-and-printing` | `$358F` |
| `plotting-and-printing-basic` | `$376D` |
| `plotting-and-printing-mono` | `$35B2` |
| `plotting-and-printing-mono-basic` | `$3790` |
| `plotting-and-printing-sg6` | `$3733` |
| `plotting-and-printing-sg6-basic` | `$3911` |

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

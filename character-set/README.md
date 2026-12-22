# Character Set — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 410 da frente ZX 81 - MC 1000. Leia a pista da
tabela de códigos do ZX81 e escolha, entre quatro cartões,
o código certo do caractere.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Plasterers
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi substituído por
uma seção ZX81 confirmada ainda não convertida:

- **Character Set**, seção de **Tim Hartnell** em **Getting
  Acquainted With Your ZX81** (Creative Computing Press,
  **1982**), páginas **116-119**;
- o sumário confere título e página, e o corpo da edição
  traz a tabela código/caractere/hexadecimal, os inversos
  (139-191) e os tokens — é a tabela de caracteres do ZX81.

Anti-duplicado: slug `character-set`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres, e distinto de
**User Character Set**, **Large Characters** e **Eyeball
Characters**, já convertidos de outras fontes. Candidatos
descartados: **Pinning the Tail on a Donkey** (já convertido
como Pin the Tail), **Jumping Jack Rabbit** (já Jumping
Jackrabbit), **Rock Scissors Paper** (já Scissors Paper
Rock) e **Moon Lander** (já Moonlander). As irmãs da
sequência 410 reivindicaram `arrows-game`, `lunar-landing` e
`missile-launcher`, sem colisão com este. A pasta reservada
`cogitado-plasterers-apprentice-rat/` foi renomeada para
`character-set/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 códigos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada código mostra a pista numerada (10, 20, 30) e **quatro
  cartões** com números: um é o código certo e três são
  distratores. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- São **7 perguntas** em ciclo, da tabela do ZX81: letra A
  (38, depois dos dígitos 28-37), dígito 0 (28), inverso de A
  (38 + 128 = 166), letra Z (63), espaço (0, o primeiro da
  tabela), letra M (50) e inverso do espaço (128). A ajuda
  resume a tabela: espaço 0, dígitos 28-37, letras 38-63,
  inverso soma 128.
- **Nível fácil:** 20 s por código e distratores longe.
  **Normal:** 15 s. **Difícil:** 10 s e distratores perto.
- Acertar vale **100 + 5 por segundo restante + 10 da
  sequência** (espaço e inverso do espaço dão 50 a mais);
  errar ou deixar o tempo acabar custa uma vida e mostra o
  código certo (“ERA …”).
- **Cota:** 6 códigos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, códigos/cota e vidas, o número do
  código, o tempo e a sequência (`COD2 T19 SEQ1`).

## Adaptações declaradas

- As sete perguntas e as pistas são próprias, em pt-BR sem
  acentos; da seção original vêm a tabela de códigos do ZX81
  e o espírito de conferir o caractere contra a tabela.
- Cartões de código, relógio por pergunta, pontos, vidas,
  cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/character-set.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `character-set.wav` / `.cas` | `character-set-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `character-set-mono.wav` / `.cas` | `character-set-mono-basic.wav` / `.cas` |
| SG6 em blocos | `character-set-sg6.wav` / `.cas` | `character-set-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, pista e cartões vermelhos, placar e
mensagens amarelos. Na RG6, tudo preto sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (placar, tempo,
  cartões) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `character-set` | `$324E` |
| `character-set-basic` | `$342C` |
| `character-set-mono` | `$3271` |
| `character-set-mono-basic` | `$344F` |
| `character-set-sg6` | `$33F2` |
| `character-set-sg6-basic` | `$35D0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a coerência da tabela de
  códigos de cada pergunta, acerta até a cota de 6 pelo
  teclado, pausa/recomeça/título, cota 10, nível normal e
  derrota pelo joystick 1:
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

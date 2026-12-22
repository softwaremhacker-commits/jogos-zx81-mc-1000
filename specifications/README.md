# Specifications — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 411 da frente ZX 81 - MC 1000. Leia a pista das
especificações do ZX81 e escolha, entre quatro cartões, o
número certo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Thatchers
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só o
conto. Pela regra de troca da frente, ele foi substituído por
uma seção ZX81 confirmada ainda não convertida:

- **Specifications**, seção de **Tim Hartnell** em **Getting
  Acquainted With Your ZX81** (Creative Computing Press,
  **1982**), páginas **113-115**;
- o sumário confere título e página, e o corpo da edição
  traz variáveis, strings, funções, comandos e conversões
  de variáveis de sistema — é a seção de especificações do
  ZX81, entre Converting Programs (p. 110) e Character Set
  (p. 116).

Anti-duplicado: slug `specifications`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. O candidato
**Converting Programs** (pp. 110-112) foi abandonado porque
uma irmã da sequência 411 reivindicou esse slug em paralelo;
as irmãs reivindicaram `converting-programs`,
`electronic-games` e `unequal-probabilities`, sem colisão com
este. A pasta reservada `cogitado-thatchers-apprentice-rat/`
foi renomeada para `specifications/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada especificação mostra a pista numerada (10, 20, 30) e
  **quatro cartões** com números: um é o número certo e três
  são distratores. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- São **7 perguntas** em ciclo, das especificações do ZX81:
  tela com 22 linhas, 32 colunas, 2 zonas de 16, PAUSE com
  50 quadros por segundo, PI = 3.1415927 (inteiro 3), SGN
  positivo = 1 e LEN de texto vazio = 0. A ajuda resume as
  especificações.
- **Nível fácil:** 20 s por pergunta e distratores longe.
  **Normal:** 15 s. **Difícil:** 10 s e distratores perto.
- Acertar vale **100 + 5 por segundo restante + 10 da
  sequência** (linhas e colunas da tela dão 50 a mais);
  errar ou deixar o tempo acabar custa uma vida e mostra o
  número certo (“ERA …”).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o número da
  especificação, o tempo e a sequência (`ESP2 T19 SEQ1`).

## Adaptações declaradas

- As sete perguntas e as pistas são próprias, em pt-BR sem
  acentos; da seção original vêm as especificações do ZX81
  e o espírito de conferir o número contra a tabela.
- Cartões de número, relógio por pergunta, pontos, vidas,
  cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/specifications.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `specifications.wav` / `.cas` | `specifications-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `specifications-mono.wav` / `.cas` | `specifications-mono-basic.wav` / `.cas` |
| SG6 em blocos | `specifications-sg6.wav` / `.cas` | `specifications-sg6-basic.wav` / `.cas` |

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
| `specifications` | `$3265` |
| `specifications-basic` | `$3443` |
| `specifications-mono` | `$3288` |
| `specifications-mono-basic` | `$3466` |
| `specifications-sg6` | `$3409` |
| `specifications-sg6-basic` | `$35E7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a coerência das especificações
  de cada pergunta, acerta até a cota de 6 pelo teclado,
  pausa/recomeça/título, cota 10, nível normal e derrota pelo
  joystick 1:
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

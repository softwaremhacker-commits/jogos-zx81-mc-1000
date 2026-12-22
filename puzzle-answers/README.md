# Puzzle Answers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 408 da frente ZX 81 - MC 1000. No quadro,
um enigma curto: qual é a resposta? O jogador escolhe
a resposta certa entre quatro cartões, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Pedlars Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por uma seção
ZX81 confirmada ainda não convertida:

- **Puzzle Answers**, seção final de **Computer
  Spacegames**, de **Daniel Isaaman e Jenny Tyler**
  (Usborne, **1982**), página **47**;
- o sumário da edição confere título e página; o
  livro traz as listagens principais para o ZX81
  (muitas cabendo em 1K) e a seção traz as respostas
  dos enigmas (“puzzle corner”) dos programas.

Anti-duplicado: slug `puzzle-answers`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto (`puzzleanswers` livre; outros títulos
com “puzzle” são jogos distintos) — livres. As
irmãs da 408 (cogitados The Bankers Apprentice, The
Merchants Apprentice e The Beggars Apprentice and
the Rat) reivindicam em paralelo, sem colisão com
este substituto (uma reivindicou `summary-of-basic`).
A pasta reservada `cogitado-pedlars-apprentice-rat/`
foi renomeada para `puzzle-answers/` só após
confirmar que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 enigmas**, em
  ciclo, com o enigma curto no quadro (linhas
  10–40): **sequência** (2 4 6 → 8), **soma**
  (7 + 5 → 12), **dobro** (de 9 → 18), **metade**
  (de 26 → 13), **quadrado** (3 × 3 → 9), **letras**
  (A C E → G) e **regressiva** (9 8 7 → 6).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas e distratores vizinhos;
  **M** (ou fogo) confirma. Erro ou tempo esgotado
  custa uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos enigmas quadrado e regressiva. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é a seção com as respostas dos enigmas
  dos programas do livro; virou partida solo curta:
  quiz de 4 cartões sobre a resposta certa de cada
  enigma, 7 enigmas girando, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente. Do original vêm o tema — as
  respostas dos enigmas — e o espírito de quadro de
  aula.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/puzzle-answers.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `puzzle-answers.wav` / `.cas` | `puzzle-answers-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `puzzle-answers-mono.wav` / `.cas` | `puzzle-answers-mono-basic.wav` / `.cas` |
| SG6 em blocos | `puzzle-answers-sg6.wav` / `.cas` | `puzzle-answers-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (enigma, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `puzzle-answers` | `$2FAC` |
| `puzzle-answers-basic` | `$318A` |
| `puzzle-answers-mono` | `$2FCF` |
| `puzzle-answers-mono-basic` | `$31AD` |
| `puzzle-answers-sg6` | `$3150` |
| `puzzle-answers-sg6-basic` | `$332E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê enigma e cartões, confere que o cartão
  certo é a resposta do enigma, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de
  Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

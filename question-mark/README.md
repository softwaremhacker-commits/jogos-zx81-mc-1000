# ? (Question Mark) — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 457 da frente ZX 81 - MC 1000.
A seção do sinal de interrogação do livro do
TS1000/ZX81: diante de um programinha com a
incógnita `?`, o jogador prevê o valor que
fecha a conta e escolhe o cartão certo entre
quatro, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Stackers Apprentice and the Rat"** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Stacker's". Pela
regra de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda não
convertido:

- **? (Question Mark)**, seção da página
  **182**, de **Mastering Your Timex Sinclair
  1000 Personal Computer**, de **Tim Hartnell**
  e **Dilwyn Jones** (Bantam Books, **1983**);
- é a seção do sinal de interrogação no fim
  do capítulo de converter outros BASICs para
  o TS1000/ZX81 — não type-in só de Spectrum
  nem de ZX80. Um primeiro substituto, "Saving
  Programs", do mesmo livro, colidiu com a
  pasta de outro conversor da sequência e foi
  abandonado, conforme a regra da frente.

Anti-duplicado: slug `question-mark`, título e
fonte livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen — livres.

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
- Cada rodada gira por uma das **7 situações**,
  em ciclo, com o programinha no quadro (linhas
  10–40): soma `5+?=12` (7); menos `?-3=9`
  (12); vezes `?*4=20` (5); divide `18/?=3`
  (6); dobro `?+?=10`, dois iguais (5); falta
  para cem `100-?=75` (25); e metade `?/2=9`
  (18).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os números embaralhados e
  distratores plausíveis; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas situações do dobro e da metade. **Cota:** 6 acertos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original trata do sinal `?` ao
  converter outros BASICs; virou partida solo
  curta: quiz de 4 cartões sobre sete contas
  com a incógnita `?`, com distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  do padrão da frente. Da seção vêm o tema e
  o sinal de interrogação como incógnita.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/question-mark.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `question-mark.wav` / `.cas` | `question-mark-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `question-mark-mono.wav` / `.cas` | `question-mark-mono-basic.wav` / `.cas` |
| SG6 em blocos | `question-mark-sg6.wav` / `.cas` | `question-mark-sg6-basic.wav` / `.cas` |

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
| `question-mark` | `$310D` |
| `question-mark-basic` | `$32EB` |
| `question-mark-mono` | `$3130` |
| `question-mark-mono-basic` | `$330E` |
| `question-mark-sg6` | `$32B1` |
| `question-mark-sg6-basic` | `$348F` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a situação, recalcula o valor
  certo, confere distratores distintos e na
  faixa, move o cursor 2×2 nos quatro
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

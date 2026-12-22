# Using Machine Code — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 419 da frente ZX 81 - MC 1000. No quadro,
a pergunta de código de máquina: de que é feito o
código, quantos bits tem um byte, onde ele mora no
ZX81 e como se chama e se volta de uma rotina? O
jogador escolhe a resposta certa entre quatro
cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Pixies Apprentice and the Rat”**. Não foi localizada
edição ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra de
troca da frente, ele foi substituído por um
capítulo confirmado ainda não convertido:

- **Using Machine Code**, capítulo 7 de **The ZX81
  Pocket Book**, de **Trevor Toms** (Phipps
  Associates, **1981**), página **74**;
- o sumário da edição confere título e página.

Anti-duplicado: slug `using-machine-code`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen — livres.
`Machine Code Tutor` (ZX Computing, 1983) e
`Machine Code Plotter` (ZX Computing, 1984) são
outros títulos, de outras fontes. Nota: um primeiro
substituto cogitado por este conversor,
`playing-games-with-a-microcomputer` (Usborne
Guide, p. 24), surgiu como pasta de outro conversor
da mesma sequência 419 e foi abandonado, conforme a
regra. A pasta reservada
`cogitado-pixies-apprentice-rat/` foi renomeada
para `using-machine-code/` só após confirmar que o
destino estava livre.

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
- Cada rodada gira por uma das **7 perguntas**, em
  ciclo, com o enunciado no quadro (linhas 10–40):
  o código de máquina é feito de `BITS`; um byte
  tem `8` bits; no ZX81 o código mora na linha
  `REM`; chamar a rotina do BASIC usa `USR`; voltar
  da rotina usa `RET`; hexadecimal é base `16`; e
  contra o BASIC o código é mais `VELOZ`.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida e
  mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas perguntas do RET e do VELOZ.
  **Cota:** 6 acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é o capítulo que ensina a usar código
  de máquina no ZX81; virou partida solo curta:
  quiz de 4 cartões sobre o tema, 7 perguntas
  girando, distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Do original vêm o tema — código de
  máquina no ZX81 — e o espírito de quadro de aula.
- As perguntas foram abreviadas para caber no
  quadro e nos cartões (`BITS`, `8`, `REM`, `USR`,
  `RET`, `16`, `VELOZ`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/using-machine-code.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `using-machine-code.wav` / `using-machine-code.cas` | `using-machine-code-basic.wav` / `using-machine-code-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `using-machine-code-mono.wav` / `using-machine-code-mono.cas` | `using-machine-code-mono-basic.wav` / `using-machine-code-mono-basic.cas` |
| SG6 em blocos | `using-machine-code-sg6.wav` / `using-machine-code-sg6.cas` | `using-machine-code-sg6-basic.wav` / `using-machine-code-sg6-basic.cas` |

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
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `using-machine-code` | `$2FBF` |
| `using-machine-code-basic` | `$319D` |
| `using-machine-code-mono` | `$2FE2` |
| `using-machine-code-mono-basic` | `$31C0` |
| `using-machine-code-sg6` | `$3163` |
| `using-machine-code-sg6-basic` | `$3341` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê pergunta e cartões, confere que o cartão
  certo é a resposta do tema, move o cursor 2×2
  nos quatro sentidos, confirma o certo até fechar
  a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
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

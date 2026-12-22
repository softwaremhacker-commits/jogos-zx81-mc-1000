# Adding to the Programs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 407 da frente ZX 81 - MC 1000. No quadro,
uma listagem curta e o recurso que falta nela: som,
cor, placar, vidas, pausa, fase ou recorde? O jogador
escolhe o acréscimo certo entre quatro cartões, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Grocers Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por uma seção
ZX81 confirmada ainda não convertida:

- **Adding to the Programs**, seção de **Computer
  Spacegames**, de **Daniel Isaaman e Jenny Tyler**
  (Usborne, **1982**), página **36**;
- o sumário da edição confere título e página; o
  livro traz as listagens principais para o ZX81
  (muitas cabendo em 1K) e a seção ensina a
  acrescentar recursos aos programas, como efeitos
  sonoros. Candidatos conferidos e descartados por
  colisão: *Balancing Act* (Home Computing Weekly
  nº 3, pp. 22–24) é o mesmo programa já convertido
  como *Domestic Accounts Program*, e *Caverns of
  Marz* (nº 27) já foi convertido.

Anti-duplicado: slug `adding-to-the-programs`,
título e fonte livro+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres (outros
programas do mesmo livro já convertidos são
programas distintos, de outras páginas). As irmãs
da 407 (cogitados The Policemans Apprentice, The
Librarians Apprentice e The Janitors Apprentice
and the Rat) reivindicam em paralelo, sem colisão
com este substituto. A pasta reservada
`cogitado-grocers-apprentice-rat/` foi renomeada
para `adding-to-the-programs/` só após confirmar
que o destino estava livre.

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
- Cada rodada gira por um dos **7 acréscimos**, em
  ciclo, com a listagem curta no quadro (linhas
  10–40) e o recurso que falta: **som** (`BEEP`),
  **cor** (`INK`), **placar** (`PONTO`), **vidas**
  (`VIDA`), **pausa** (`PAUSA`), **nível** (`FASE`)
  e **recorde** (`MAX`).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os acréscimos embaralhados e distratores comuns
  (`GOTO`, `REM`, `CLS`, `PRINT`); **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida e
  mostra o acréscimo certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos acréscimos pausa e recorde. **Cota:** 6 acertos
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

- O original é uma seção explicativa sobre
  acrescentar recursos aos programas do livro; virou
  partida solo curta: quiz de 4 cartões sobre o
  acréscimo certo para cada recurso que falta, 7
  acréscimos girando, distratores, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o tema —
  melhorar os programas — e o espírito de quadro de
  aula.
- Os acréscimos foram abreviados para caber nos
  cartões (`BEEP`, `INK`, `PONTO`, `MAX`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/adding-to-the-programs.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `adding-to-the-programs.wav` / `.cas` | `adding-to-the-programs-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `adding-to-the-programs-mono.wav` / `.cas` | `adding-to-the-programs-mono-basic.wav` / `.cas` |
| SG6 em blocos | `adding-to-the-programs-sg6.wav` / `.cas` | `adding-to-the-programs-sg6-basic.wav` / `.cas` |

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
  (listagem, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `adding-to-the-programs` | `$2FA9` |
| `adding-to-the-programs-basic` | `$3187` |
| `adding-to-the-programs-mono` | `$2FCC` |
| `adding-to-the-programs-mono-basic` | `$31AA` |
| `adding-to-the-programs-sg6` | `$314D` |
| `adding-to-the-programs-sg6-basic` | `$332B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê acréscimo e cartões, confere que o cartão
  certo é o recurso que falta, move o cursor 2×2 nos quatro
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

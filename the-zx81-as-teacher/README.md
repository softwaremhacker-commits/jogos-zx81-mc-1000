# The ZX81 as Teacher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 405 da frente ZX 81 - MC 1000. Aula no
quadro: o ZX81 faz o papel de professor, escreve a
lição nas linhas 10–40 e o jogador escolhe a
resposta certa entre quatro cartões, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Postmans Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **The ZX81 as Teacher**, capítulo de **Tim
  Hartnell** em **Making the Most of Your ZX81**
  (**Reston, 1981**), página **87**;
- sumário e corpo do livro conferidos: o capítulo
  abre na p. 87 e o seguinte (A Degree of
  Conversion, já convertido) começa na p. 88.

Anti-duplicado: slug `the-zx81-as-teacher`, título e
fonte livro+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto — livres. As irmãs da 405 (cogitados The
Cooks Apprentice, The Waiters Apprentice e The
Barbers Apprentice and the Rat) reivindicam em
paralelo, sem colisão com este substituto. A pasta
reservada `cogitado-postmans-apprentice-rat/` foi
renomeada para `the-zx81-as-teacher/` só após
confirmar que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 lições),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 lições**, em
  ciclo, com a pergunta e a dica no quadro (linhas
  10–40): **tabuada** (A × B), **soma** (A + B),
  **subtração** (A − B), **dobro** de A,
  **sequência** (A, A+B, A+2B, ?), **troco** da
  nota de 20 ou 50 e **dúzias** (A dúzias = ?).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  os valores embaralhados e distratores de erro
  comum (resposta ±1, somar em vez de tirar, dúzia
  como dezena); **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida e mostra a
  resposta certa.
- **Nível:** fácil dá 20 s por rodada e números
  pequenos, normal 15 s e difícil 10 s com números
  maiores.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas lições de sequência e dúzias. **Cota:** 6
  lições (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, lições/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um capítulo sobre usar o ZX81 como
  professor; virou partida solo curta: responder à
  lição entre 4 cartões, 7 lições girando, dicas,
  distratores, níveis, tempo, vidas, cota, pontos e
  bônus são acréscimos do padrão da frente. Do
  original vêm o tema — o computador ensinando no
  quadro — e o espírito de aula.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/the-zx81-as-teacher.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-zx81-as-teacher.wav` / `the-zx81-as-teacher.cas` | `the-zx81-as-teacher-basic.wav` / `the-zx81-as-teacher-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-zx81-as-teacher-mono.wav` / `the-zx81-as-teacher-mono.cas` | `the-zx81-as-teacher-mono-basic.wav` / `the-zx81-as-teacher-mono-basic.cas` |
| SG6 em blocos | `the-zx81-as-teacher-sg6.wav` / `the-zx81-as-teacher-sg6.cas` | `the-zx81-as-teacher-sg6-basic.wav` / `the-zx81-as-teacher-sg6-basic.cas` |

Na CG6, quadro verde, giz amarelo e destaques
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
  (lição, dica, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-zx81-as-teacher` | `$3587` |
| `the-zx81-as-teacher-basic` | `$3765` |
| `the-zx81-as-teacher-mono` | `$35AA` |
| `the-zx81-as-teacher-mono-basic` | `$3788` |
| `the-zx81-as-teacher-sg6` | `$372B` |
| `the-zx81-as-teacher-sg6-basic` | `$3909` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê a lição e os parâmetros, confere que o
  cartão certo satisfaz a conta da lição, move o
  cursor 2×2 nos quatro sentidos, confirma a
  resposta certa até fechar a cota de 6 pelo teclado
  e um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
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

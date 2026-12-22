# Storing Information in Strings — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 421 da frente ZX 81 - MC 1000. Guardar
dados em texto no ZX81: sem READ, falta qual par?
A informação é lida pelo quê do caractere? E
`CHR$ 11` entra porque é o quê? O jogador escolhe
a resposta certa entre quatro cartões, antes que
o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Werewolves Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **Storing Information in Strings**, seção de
  **Getting Acquainted With Your ZX81**, de
  **Tim Hartnell**, **Creative Computing Press**,
  **1982**, página **85**;
- o sumário e o corpo da seção foram conferidos:
  o ZX81 não tem `READ/DATA` (o recurso foi
  cortado para dar lugar ao firmware da
  impressora), strings são o substituto mais
  flexível que os `REM`, a informação é acessada
  pela posição do caractere na string,
  `CODE M$(A)` devolve o valor numérico usado em
  `PRINT AT` ou `PLOT`, `CHR$ 11` entra porque o
  caractere 11 são as aspas, que não podem ser
  digitadas direto na string, e no Baker's Dozen
  seguinte `A$` guarda a relação entre as
  posições e `B$`/`C$` guardam a informação de
  impressão do tabuleiro.

Anti-duplicado: slug
`storing-information-in-strings`, título e fonte
livro+ano+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço
e tudo junto — livres. O Baker's Dozen da mesma
seção não foi reusado como título; ele só entra
na pergunta sobre `B$`/`C$`.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com o enunciado no quadro (linhas
  10–40): sem `READ` falta `DATA`, guardar info
  em variável de `TEXTO`, a info é lida pelo
  `LOCAL` do caractere, `CODE` devolve `VALOR`,
  `CHR$ 11` são as `ASPAS`, `B$` e `C$` guardam
  a `TELA` e trocar por `PLOT` marca `PONTO`.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores do próprio tema; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do `CHR$ 11` e do `PLOT`.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é uma seção de programação no ZX81;
  virou partida solo curta: quiz de 4 cartões
  sobre a seção, 7 perguntas girando,
  distratores, níveis, tempo, vidas, cota, pontos
  e bônus são acréscimos do padrão da frente. Do
  original vêm o tema e as regras perguntadas
  (sem `READ/DATA`, strings como substituto,
  leitura pela posição, `CODE`, `CHR$ 11` aspas,
  `B$`/`C$` e `PLOT`).
- As respostas foram abreviadas para caber no
  quadro e nos cartões (`DATA`, `TEXTO`, `LOCAL`,
  `VALOR`, `ASPAS`, `TELA`, `PONTO`); na tela o
  `$` de `CHR$`/`B$`/`C$` sai omitido (`CHR 11`,
  `B E C`), pois a fonte do jogo não tem esse
  glifo.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/storing-information-in-strings.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `storing-information-in-strings.wav` / `.cas` | `storing-information-in-strings-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `storing-information-in-strings-mono.wav` / `.cas` | `storing-information-in-strings-mono-basic.wav` / `.cas` |
| SG6 em blocos | `storing-information-in-strings-sg6.wav` / `.cas` | `storing-information-in-strings-sg6-basic.wav` / `.cas` |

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
| `storing-information-in-strings` | `$2FC0` |
| `storing-information-in-strings-basic` | `$319E` |
| `storing-information-in-strings-mono` | `$2FE3` |
| `storing-information-in-strings-mono-basic` | `$31C1` |
| `storing-information-in-strings-sg6` | `$3164` |
| `storing-information-in-strings-sg6-basic` | `$3342` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, confere
  que o cartão certo é a resposta da seção,
  move o cursor 2×2 nos quatro sentidos, confirma
  o certo até fechar a cota de 6 pelo teclado e um
  acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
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

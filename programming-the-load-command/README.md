# Programming the Load Command — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 568 da frente ZX 81 - MC 1000. Uma pergunta
sobre o artigo do LOAD programável do ZX81 aparece
com 4 cartões: acerte a resposta antes de o tempo
acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Hainesmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Programming the Load Command**, type-in ZX81,
  revista SYNC, vol. 3 n. 1, janeiro/fevereiro de
  1983, p. 50;
- o corpo/índice da edição foi conferido: é ZX81
  (programas de máquina guardados em fita que
  exigem POKE em RAMTOP antes do LOAD, e programas
  BASIC escritos em volta de uma rotina de POKE
  favorita; saber programar o comando LOAD é a
  conveniência prometida), não Spectrum nem ZX80.
  A correção da Figura 1 (RAMTOP Change) saiu na
  seção Glitchoidz Report da SYNC vol. 3 n. 2,
  citando o artigo como 3:1, p. 50.

Anti-duplicado: slug `programming-the-load-command`,
título, variantes com e sem hífen e fonte+edição+
página foram conferidos nos três catálogos, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo as paralelas da sequência 568 (Halfwaymen,
Northpowdermen e Richlandmen Apprentice Rat) —
livres. *The Load Command Routine*, já convertido,
é outro título, de outra fonte (livro da ROM). A
pasta reservada `cogitado-hainesmen-apprentice-rat/`
foi renomeada para `programming-the-load-command/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública do artigo, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo por rodada), **B**
  alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda com um exemplo, e **ENTER** começa no
  teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra uma pergunta e **4 cartões**;
  um só é a resposta certa. São 7 perguntas do
  artigo: a variável que recebe POKE antes do LOAD
  (RAMTOP), de onde o LOAD lê o programa (fita), o
  comando da rotina em volta da qual se escreve o
  BASIC (POKE), a revista (SYNC), a edição (v3 n1),
  a página (p. 50) e o ano (1983). Mova o cursor
  com **O/P/A/Z** (ou as direções do joystick 1) e
  confirme com **M** (ou fogo). Acerto vale 100
  pontos mais bônus de tempo e de sequência; erro
  ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência.

## Adaptações declaradas

- O artigo virou quiz de 4 cartões sobre o LOAD
  programável, com níveis, cota 6/10, vidas, pontos
  e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm os fatos
  perguntados (RAMTOP, fita, POKE, SYNC, v3 n1,
  p. 50 e 1983).
- Perguntas e cartões são novos, em português e sem
  acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/programming-the-load-command.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `programming-the-load-command.wav` / `programming-the-load-command.cas` | `programming-the-load-command-basic.wav` / `programming-the-load-command-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `programming-the-load-command-mono.wav` / `programming-the-load-command-mono.cas` | `programming-the-load-command-mono-basic.wav` / `programming-the-load-command-mono-basic.cas` |
| SG6 em blocos | `programming-the-load-command-sg6.wav` / `programming-the-load-command-sg6.cas` | `programming-the-load-command-sg6-basic.wav` / `programming-the-load-command-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `programming-the-load-command` | `$315B` |
| `programming-the-load-command-basic` | `$3339` |
| `programming-the-load-command-mono` | `$317E` |
| `programming-the-load-command-mono-basic` | `$335C` |
| `programming-the-load-command-sg6` | `$32FF` |
| `programming-the-load-command-sg6-basic` | `$34DD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere
  as 7 perguntas, os 4 cartões e a resposta certa de
  cada uma, joga pelo teclado até cumprir a cota de
  6 (com vida extra na metade), testa pausa/R/T,
  cota 10, Q inerte, e pelo joystick 1 acerta e
  depois erra até perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos.
  O EMU1000 não renderiza SG6; para essa versão, use
  o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

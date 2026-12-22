# The 'Change All Pointers' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 478 da frente ZX 81 - MC 1000.
A seção da rotina que ajusta os ponteiros
da memória vira quiz: diante de uma
pergunta sobre a rotina, escolhe-se, entre
quatro cartões, a resposta certa, antes que
o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"The Knifemen Apprentice and the Rat"**.
Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é
conto/fábula clássica, sem jogo ZX81
localizado com esse título. Pela regra de
troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **The 'Change All Pointers' Subroutine**,
  seção da **Parte A (0000H–0F54H)** de **The
  Complete Timex TS1000/Sinclair ZX81 ROM
  Disassembly**, de **Ian Logan** e **Frank
  O'Hara** (Melbourne House, **1982**): a
  rotina começa em **09AD** (POINTERS), é
  chamada com a quantia da mudança em **BC**
  e **HL** decidindo quais ponteiros mudam;
  ponteiro abaixo de HL não muda; são **9**
  ponteiros a partir de **D-FILE**; vem após
  **MAKE-ROOM** (099E) e antes de
  **LINE-ADDR** (09D8);
- o sumário e o corpo da edição conferem:
  a Parte A lista THE 'CHANGE ALL POINTERS'
  SUBROUTINE depois de THE 'MAKE-ROOM'
  SUBROUTINE e antes de THE 'LINE-ADDR'
  SUBROUTINE, com os endereços acima. É
  material do ZX81/TS1000, não de Spectrum
  nem de ZX80.

Anti-duplicado: slug
`the-change-all-pointers-subroutine`, título
e fonte livro+ano+parte+seção foram
conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 478 —
livres. Distinto das rotinas já convertidas,
inclusive MAKE-ROOM, já convertida na
sequência 477. A pasta reservada
`cogitado-knifemen-apprentice-rat/` foi
renomeada para
`the-change-all-pointers-subroutine/` só
após confirmar que o destino não existia.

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
  em ciclo, tiradas da seção: **INICIO?**
  (começa em 09AD), **QUANTIA?** (a quantia
  da mudança vem em BC), **LIMITE?** (quem
  decide quais mudam é HL), **QUANTOS?**
  (são 9 ponteiros), **PRIMEIRO?** (o
  primeiro é D-FILE), **ABAIXO?** (abaixo de
  HL fica igual) e **DEPOIS?** (rotina
  seguinte começa em 09D8).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (099E/09D8/0918,
  DE/HL/AF, BC/DE/SP, 7/8/10,
  DF-CC/VARS/STKEND, MAIOR/MENOR/ZERO,
  09AD/099E/0A17);
  **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem
  mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de INICIO e QUANTOS.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da
  desmontagem da ROM; virou partida solo
  curta: quiz de 4 cartões sobre as 7
  perguntas da rotina, com distratores
  vizinhos, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Da
  seção vêm o tema, o título e os fatos
  (início 09AD, quantia em BC, limite em HL,
  9 ponteiros, primeiro D-FILE, abaixo de HL
  igual, seguinte 09D8).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-change-all-pointers-subroutine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-change-all-pointers-subroutine.wav` / `.cas` | `the-change-all-pointers-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-change-all-pointers-subroutine-mono.wav` / `.cas` | `the-change-all-pointers-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-change-all-pointers-subroutine-sg6.wav` / `.cas` | `the-change-all-pointers-subroutine-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques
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
| `the-change-all-pointers-subroutine` | `$34E8` |
| `the-change-all-pointers-subroutine-basic` | `$36C6` |
| `the-change-all-pointers-subroutine-mono` | `$350B` |
| `the-change-all-pointers-subroutine-mono-basic` | `$36E9` |
| `the-change-all-pointers-subroutine-sg6` | `$368C` |
| `the-change-all-pointers-subroutine-sg6-basic` | `$386A` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa da rotina,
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

# The 'Add-Char' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 474 da frente ZX 81 - MC 1000.
A seção da subrotina que abre espaço para
um novo caractere vira quiz: diante de uma pergunta
sobre a subrotina, escolhe-se, entre quatro
cartões, a resposta certa, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Pewtermen Apprentice and the Rat"**. Não foi
localizada edição ZX81/TS1000 confirmada
desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de
troca da frente, ele foi substituído por um
título ZX81 confirmado ainda não convertido:

- **The 'Add-Char' Subroutine**, seção da
  **Parte A (0000H–0F54H)** de **The Complete
  Timex TS1000/Sinclair ZX81 ROM
  Disassembly**, de **Ian Logan** e **Frank
  O'Hara** (Melbourne House, **1982**): a
  subrotina desloca a RAM de **(HL)** até
  **STKEND** um byte para cima e grava no
  espaço novo o código do caractere vindo
  no **registrador A**; fica perto de
  **0526** e chama a **ONE-SPACE** para
  abrir o espaço;
- o sumário e o corpo da edição conferem:
  a Parte A lista a subrotina ADD-CHAR, e
  o corpo descreve o deslocamento até
  STKEND e a gravação do código de A. É
  material do ZX81/TS1000, não de Spectrum
  nem de ZX80.

Anti-duplicado: slug
`the-add-char-subroutine`, título e fonte
livro+ano+parte foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e
sem hífen e as pastas criadas em paralelo
na sequência 474 — livres. Distinto de
**Adding Machine** e das rotinas já
convertidas. Nenhum
substituto foi abandonado por colisão nesta
tarefa. A pasta reservada
`cogitado-pewtermen-apprentice-rat/` foi
renomeada para `the-add-char-subroutine/`
só após confirmar que o destino não existia.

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
  em ciclo, tiradas da subrotina: **FUNCAO?**
  (abre espaço para um novo caractere),
  **CODIGO?** (código no registrador A),
  **BYTES?** (desloca a RAM um byte para
  cima), **PARTE?** (Parte A do livro),
  **ENDERECO?** (perto de 0526), **DESLOCA?**
  (de (HL) até STKEND) e **GRAVA?** (grava
  no espaço que acabou de abrir).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com a resposta embaralhada e
  distratores vizinhos (NUMERO/CURSOR/ERRO,
  B/HL/DE, DOIS/OITO/ZERO, B/C/D,
  0000/1DFF/4000, CH-ADD/D-FILE/RAMTOP,
  FECHAR/APAGAR/GRAVAR); **M** (ou fogo)
  confirma.
  Erro ou tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de CODIGO e BYTES.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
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
  perguntas da subrotina, com distratores
  vizinhos, níveis, tempo, vidas, cota,
  pontos e bônus do padrão da frente. Da
  subrotina vêm o tema, o título e os fatos
  (abre para um novo caractere, código no
  registrador A, um byte para cima, Parte A,
  perto de 0526, de (HL) até STKEND, grava
  no espaço novo).
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-add-char-subroutine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-add-char-subroutine.wav` / `.cas` | `the-add-char-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-add-char-subroutine-mono.wav` / `.cas` | `the-add-char-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-add-char-subroutine-sg6.wav` / `.cas` | `the-add-char-subroutine-sg6-basic.wav` / `.cas` |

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
| `the-add-char-subroutine` | `$3569` |
| `the-add-char-subroutine-basic` | `$3747` |
| `the-add-char-subroutine-mono` | `$358C` |
| `the-add-char-subroutine-mono-basic` | `$376A` |
| `the-add-char-subroutine-sg6` | `$370D` |
| `the-add-char-subroutine-sg6-basic` | `$38EB` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta da memória,
  confere a resposta certa da subrotina,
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

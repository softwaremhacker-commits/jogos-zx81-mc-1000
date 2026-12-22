# Mode Sorting — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 480 da frente ZX 81 - MC 1000.
A seção de ordenação dos modos vira
quiz: diante de uma pergunta sobre a
seção, escolhe-se, entre quatro
cartões, a resposta certa, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"The Basketmen Apprentice and the Rat"**
(série Apprentice Rat). Não foi
localizada edição ZX81/TS1000
confirmada desse título nas buscas —
é conto/fábula clássica, sem jogo ZX81
localizado com esse título. Pela regra
de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda
não convertido:

- **Mode Sorting**, seção da
  **Parte A (0000H–0F54H)** de **The
  Complete Timex TS1000/Sinclair ZX81
  ROM Disassembly**, de **Ian Logan** e
  **Frank O'Hara** (Melbourne House,
  **1982**): os modos diferentes dão
  valores diferentes às teclas do
  teclado, obtidos das tabelas de
  teclas; a seção começa em **04DF**
  com o rótulo **MODE-SORT**, lê
  **MODE** (`LD A,(MODE)`), em
  **FUNC-BASE** (04F2) aponta HL para
  **00CC** (base da tabela de funções),
  **FETCH-1** (04F7) testa **76** para
  a tecla K/L, **ENTER** (051B) chama
  **ADD-CHAR** (0526) e **BACK-NEXT**
  (0523) volta a **LOWER** (0472);
- o sumário e o corpo da edição
  conferem: a Parte A lista MODE
  SORTING depois de WAITING FOR A KEY
  e antes de THE 'ADD-CHAR'
  SUBROUTINE, e o corpo traz a seção
  em 04DF com os fatos acima. É
  material do ZX81/TS1000, não de
  Spectrum nem de ZX80.

Anti-duplicado: slug `mode-sorting`,
título e fonte livro+ano+parte foram
conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 480 —
livres. Candidatos descartados no corpo
da Sinclair Programs de julho/agosto de
1982: Rainbow (Spectrum, p. 11),
Ol' Faithful (ZX80, p. 41) e Golf
(p. 32, já convertido como `golf-zx81`).
A pasta reservada
`cogitado-basketmen-apprentice-rat/` foi
renomeada para `mode-sorting/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem
foi copiada: a mecânica foi recriada a
partir do título e da descrição
pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível
  (fácil/normal/difícil), **B** alterna
  a cota (6 ou 10 acertos), **H** abre
  a ajuda com as 7 perguntas e
  **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7
  perguntas**, em ciclo, tiradas da
  seção: **ONDE?** (começa em 04DF),
  **LE?** (lê MODE), **ROTULO?**
  (rótulo MODE-SORT, cartão MD-SORT),
  **BASE?** (FUNC-BASE aponta para
  00CC), **TESTA?** (FETCH-1 testa 76
  para K/L), **CHAMA?** (ENTER chama
  ADD-CHAR, cartão ADDCHAR) e
  **VOLTA?** (BACK-NEXT volta a
  LOWER).
- **O/P/A/Z** (ou as direções do
  joystick 1) move o cursor `>` entre
  os **4 cartões** em 2×2, com a
  resposta embaralhada e distratores
  vizinhos (04C1/0526/0537,
  FLAGS/LAST-K/X-PTR,
  DISP-6/FETCH-1/ENTER,
  00C7/0482/007E, 40/F0/7F,
  CURSOR/DECODE/NUMBER,
  UPPER/EDIT/NEWLINE); **M** (ou fogo)
  confirma. Erro ou tempo esgotado
  custa uma vida, e a mensagem mostra
  o valor certo.
- **Nível:** fácil dá 20 s por rodada,
  normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por
  segundo restante, 10 por acerto da
  sequência e 50 extras nas perguntas
  de LE e CHAMA. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta,
  **R** recomeça, **T** volta ao
  título. **Q** é inerte no teclado,
  pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota
  e vidas; a linha de informação mostra
  rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de
  referência da desmontagem da ROM;
  virou partida solo curta: quiz de 4
  cartões sobre as 7 perguntas da
  rotina, com distratores vizinhos,
  níveis, tempo, vidas, cota, pontos e
  bônus do padrão da frente. Da seção
  vêm o tema, o título e os fatos
  (início 04DF, leitura de MODE,
  rótulo MODE-SORT, base 00CC, teste
  76 de K/L, chamada a ADD-CHAR e
  volta a LOWER).
- Controles do MC-1000 (O/P/A/Z e M,
  ou joystick 1).
- Textos em português, sem acentos,
  como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/mode-sorting.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mode-sorting.wav` / `.cas` | `mode-sorting-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mode-sorting-mono.wav` / `.cas` | `mode-sorting-mono-basic.wav` / `.cas` |
| SG6 em blocos | `mode-sorting-sg6.wav` / `.cas` | `mode-sorting-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos
e destaques vermelhos. Na RG6,
desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto
  Freeway, `-Cz--audio -Cz--fast`;
  modo de jogo (gaming mode) e IRQ
  própria.
- Matriz de teclado direta via
  AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas
  alteradas (pergunta, cartões,
  placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido
  no `build.sh`:

| Build | BSS_END |
|---|---|
| `mode-sorting` | `$3526` |
| `mode-sorting-basic` | `$3704` |
| `mode-sorting-mono` | `$3549` |
| `mode-sorting-mono-basic` | `$3727` |
| `mode-sorting-sg6` | `$36CA` |
| `mode-sorting-sg6-basic` | `$38A8` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`,
  `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem
  pokes, com piloto que lê a pergunta
  da memória, confere a resposta certa
  da rotina, cartões distintos e
  resposta única, move o cursor 2×2
  nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra
    preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e
  desenho em simulação Z80; não prova
  carga de fita, som, teclado/joystick
  físicos nem temporização em hardware
  real.
- A SG6 é tela cheia em blocos: não
  mistura texto e blocos célula a
  célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa
  versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em
  hardware real pode ser necessário
  recompilar sem essa opção.
- Pasta completa com 40 itens.

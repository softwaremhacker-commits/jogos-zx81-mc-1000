# Sorting the Cursor Keys — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 481 da frente ZX 81 - MC 1000.
A seção de ordenação das teclas de
cursor vira quiz: diante de uma
pergunta sobre a seção, escolhe-se,
entre quatro cartões, a resposta
certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"The Vatmen Apprentice and the Rat"**
(série Apprentice Rat). Não foi
localizada edição ZX81/TS1000
confirmada desse título nas buscas —
é conto/fábula clássica, sem jogo ZX81
localizado com esse título. Pela regra
de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda
não convertido:

- **Sorting the Cursor Keys**, seção da
  **Parte A (0000H–0F54H)** de **The
  Complete Timex TS1000/Sinclair ZX81
  ROM Disassembly**, de **Ian Logan** e
  **Frank O'Hara** (Melbourne House,
  **1982**): os endereços das rotinas
  das teclas de cursor são obtidos
  somando o código do caractere duas
  vezes ao endereço-base **0482**, e o
  endereço é empilhado; a seção começa
  em **052B** com o rótulo **K/L-KEY**,
  que carrega A com **78**, **KEY-SORT**
  em **052D** passa A para E, HL aponta
  para **0482**, soma DE duas vezes, lê
  C e B de (HL) e faz **PUSH BC**;
- o sumário e o corpo da edição
  conferem: a Parte A lista SORTING
  THE CURSOR KEYS depois de THE
  'ADD-CHAR' SUBROUTINE e antes de
  CHOOSING K v. L MODE, e o corpo traz
  a seção em 052B com os fatos acima.
  É material do ZX81/TS1000, não de
  Spectrum nem de ZX80.

Anti-duplicado: slug
`sorting-the-cursor-keys`, título e
fonte livro+ano+parte foram conferidos
no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 481 —
livres. A pasta reservada
`cogitado-vatmen-apprentice-rat/` foi
renomeada para
`sorting-the-cursor-keys/` só após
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
  seção: **ONDE?** (começa em 052B),
  **CARREGA?** (K/L-KEY carrega A com
  78), **ROTULO?** (rótulo em 052D é
  KEY-SORT, cartão KEYSORT), **BASE?**
  (HL aponta para a base 0482),
  **SOMA?** (código somado a HL duas
  vezes), **LE?** (lê o endereço para
  BC) e **EMPILHA?** (empilha o par
  com PUSH BC).
- **O/P/A/Z** (ou as direções do
  joystick 1) move o cursor `>` entre
  os **4 cartões** em 2×2, com a
  resposta embaralhada e distratores
  vizinhos (0526/0537/04DF,
  76/7F/F0, K/L-KEY/CURSOR/ENTER,
  00CC/0562/0537, UMA/TRES/QUATRO,
  HL/DE/SP, POP BC/LD BC/INC HL);
  **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada,
  normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por
  segundo restante, 10 por acerto da
  sequência e 50 extras nas perguntas
  de CARREGA e LE. **Cota:** 6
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
  (início 052B, carga de 78 em A,
  rótulo KEY-SORT, base 0482, soma
  duas vezes, leitura para BC e
  PUSH BC).
- Controles do MC-1000 (O/P/A/Z e M,
  ou joystick 1).
- Textos em português, sem acentos,
  como no padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/sorting-the-cursor-keys.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sorting-the-cursor-keys.wav` / `.cas` | `sorting-the-cursor-keys-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sorting-the-cursor-keys-mono.wav` / `.cas` | `sorting-the-cursor-keys-mono-basic.wav` / `.cas` |
| SG6 em blocos | `sorting-the-cursor-keys-sg6.wav` / `.cas` | `sorting-the-cursor-keys-sg6-basic.wav` / `.cas` |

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
| `sorting-the-cursor-keys` | `$350F` |
| `sorting-the-cursor-keys-basic` | `$36ED` |
| `sorting-the-cursor-keys-mono` | `$3532` |
| `sorting-the-cursor-keys-mono-basic` | `$3710` |
| `sorting-the-cursor-keys-sg6` | `$36B3` |
| `sorting-the-cursor-keys-sg6-basic` | `$3891` |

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

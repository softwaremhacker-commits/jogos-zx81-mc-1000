# The 'Printing' Subroutine — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 484 da frente ZX 81 - MC 1000.
A sub-rotina de impressão da ROM do
ZX81 vira quiz: diante de uma pergunta
sobre a rotina, escolhe-se, entre
quatro cartões, a resposta certa, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**"The Ginnelmen Apprentice and the
Rat"** (série Apprentice Rat). Não foi
localizada edição ZX81/TS1000
confirmada desse título nas buscas —
é conto/fábula clássica, sem jogo ZX81
localizado com esse título. Pela regra
de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda
não convertido:

- **The 'Printing' Subroutine**, seção da
  **Parte A (0000H–0F54H)** de **The
  Complete Timex TS1000/Sinclair ZX81
  ROM Disassembly**, de **Ian Logan** e
  **Frank O'Hara** (Melbourne House,
  **1982**): **PRINT-CH** fica em **07F1**
  e **PRINT-SP** em **07F5**;
  **OUT-DIGIT** (**07E1**) soma **1C** ao
  dígito em **OUT-CODE** (**07EB**); o
  **bit 1 de FLAGS** desvia para
  **LPRINT-CH** (**0851**); **ENTER-CH**
  (**0808**) testa **S-POSN** com
  **CP +21**; o código de nova linha é
  **76** (**WRITE-N/L**, **0847**);
- o sumário e o corpo da edição
  conferem: a Parte A lista THE
  'PRINTING' SUBROUTINE depois de THE
  'KEYBOARD DECODE' SUBROUTINE e antes
  de THE 'LPRINT-CH' SUBROUTINE, e o
  corpo traz a rotina com os fatos
  acima. É material do ZX81/TS1000, não
  de Spectrum nem de ZX80.

Anti-duplicado: slug
`the-printing-subroutine`, título e
fonte livro+ano+parte foram conferidos
no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo
variantes com e sem hífen e as pastas
criadas em paralelo na sequência 484 —
livres (Printing Things to the Screen,
Printing with Frills e Plotting and
Printing são outros títulos/fontes). A
pasta reservada
`cogitado-ginnelmen-apprentice-rat/`
foi renomeada para
`the-printing-subroutine/` só após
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
  rotina: **ONDE?** (PRINT-CH em 07F1),
  **DIGITO?** (OUT-DIGIT em 07E1),
  **CODIGO?** (dígito soma +1C),
  **ESPACO?** (código zero vai a 07F5),
  **IMPRESS?** (bit 1 de FLAGS liga
  LPRINT), **POSICAO?** (S-POSN compara
  C com 21) e **NOVA?** (nova linha é
  76).
- **O/P/A/Z** (ou as direções do
  joystick 1) move o cursor `>` entre
  os **4 cartões** em 2×2, com a
  resposta embaralhada e distratores
  vizinhos da própria rotina
  (07DC/07BD/0851, 07DC/07EB/07F5,
  +76/+21/+7E, 07F1/0808/083E,
  PRINT/ENTER/WRITE, 76/1C/7F,
  7E/00/21);
  **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida, e a
  mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada,
  normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por
  segundo restante, 10 por acerto da
  sequência e 50 extras nas perguntas
  de DIGITO e POSICAO. **Cota:** 6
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
  (07F1, 07E1, +1C, 07F5, LPRINT,
  CP 21 e 76).
- Controles do MC-1000 (O/P/A/Z e M,
  ou joystick 1).
- Textos em português, sem acentos,
  como no padrão da frente.

## Versões e fitas

O mesmo fonte C
(`src/the-printing-subroutine.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-printing-subroutine.wav` / `.cas` | `the-printing-subroutine-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-printing-subroutine-mono.wav` / `.cas` | `the-printing-subroutine-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-printing-subroutine-sg6.wav` / `.cas` | `the-printing-subroutine-sg6-basic.wav` / `.cas` |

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
| `the-printing-subroutine` | `$34EA` |
| `the-printing-subroutine-basic` | `$36C8` |
| `the-printing-subroutine-mono` | `$350D` |
| `the-printing-subroutine-mono-basic` | `$36EB` |
| `the-printing-subroutine-sg6` | `$368E` |
| `the-printing-subroutine-sg6-basic` | `$386C` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`,
  `preview-mono.png`,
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

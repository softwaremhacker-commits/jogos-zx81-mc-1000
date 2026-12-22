# BOLEX — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 313 da frente ZX 81 - MC 1000. Um circuito com
bateria, resistor e lâmpada piscando mostra dois valores
conhecidos: ache o valor que falta, entre quatro opções,
contra o relógio, e acerte a cota de circuitos antes de
perder as vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“Mercury and the
Woodman”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **BOLEX: Beginner's Ohm's Law EXercises**, type-in
  ZX80/ZX81 da revista ***SYNC***, **vol. 2, nº 5,
  setembro/outubro de 1982**, páginas **62 e 64**;
- o corpo da edição confere a mecânica: dados dois valores
  entre corrente **I** (amperes), tensão **E** (volts),
  resistência **R** (ohms) e potência **P** (watts), o
  programa acha os outros dois por **E = I × R** e
  **P = I × E** e variantes (I = E/R, R = E/I,
  P = E × E / R etc.), com exemplos como 9 A a 120 V
  (achar R e P) e 120 V com 14 ohms (achar I e P).

Anti-duplicado: slug `bolex`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Ganeymede II (já convertido como Xylenium
Search), Morse Code Trainer (Morse Trainer já convertido),
Old Forty-Niner (Forty Niner já convertido) e Elimination,
How Many Blocks e Space Taxi (já convertidos, da mesma
edição da SYNC). A pasta reservada
`mercury-and-the-woodman/` foi renomeada para `bolex/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 circuitos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A linha de informação mostra os dois valores conhecidos
  e o tipo perguntado (ex.: `I=1A P=5W ?E`). **O/P** e
  **A/Z** movem a escolha entre as **4 opções** numéricas
  com unidade e **M** (ou fogo) confirma. No joystick 1,
  as direções e o fogo fazem o mesmo.
- Os valores são inteiros gerados a partir de I e R, com
  E = I × R e P = I × E, de modo que qualquer par
  conhecido determina o valor perguntado.
- **Nível (A):** fácil dá **25 s** por circuito e mostra a
  fórmula da pergunta (ex.: `E = P / I`); normal dá
  **18 s** e mostra a lei de Ohm (`E=I X R  P=I X E`);
  difícil dá **12 s**, sem dica e com opções próximas do
  valor certo.
- São **2 tentativas** por circuito: o primeiro erro
  elimina aquela opção; o segundo erro, ou o tempo
  esgotado, custa uma vida. Acerto vale **50 pontos mais
  2 por segundo restante**.
- **Cota:** 8 circuitos (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, circuitos/cota e vidas; a linha
  de informação mostra pergunta, tempo e tentativas
  (`P1 TEMPO 24 T2`).

## Adaptações declaradas

- Em vez de digitar dois valores e ler os outros dois,
  como no original, o jogo sorteia o par conhecido e
  pergunta **um** dos valores que faltam, entre 4 opções
  — o que também permite jogar só com o joystick 1.
- Os valores são inteiros pequenos gerados de I e R (sem
  decimais nem raiz quadrada na tela; nos pares com P, a
  fórmula de dica mostra a relação ao quadrado, ex.:
  `I X I = P / R`).
- O circuito com bateria, resistor e lâmpada piscando foi
  desenhado para esta conversão.
- Relógio por circuito, 2 tentativas, níveis, vidas, cota
  de 8/12 circuitos, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta. Do original
  vêm as quatro grandezas I, E, R e P, as relações
  E = I × R e P = I × E e a ideia de achar os valores que
  faltam a partir de dois conhecidos.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/bolex.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bolex.wav` / `bolex.cas` | `bolex-basic.wav` / `bolex-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bolex-mono.wav` / `bolex-mono.cas` | `bolex-mono-basic.wav` / `bolex-mono-basic.cas` |
| SG6 em blocos | `bolex-sg6.wav` / `bolex-sg6.cas` | `bolex-sg6-basic.wav` / `bolex-sg6-basic.cas` |

Na CG6, fundo azul, fio e textos amarelos, bateria e
lâmpada vermelhas piscando, resistor verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só a lâmpada piscando, as opções e
  as linhas alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bolex` | `$3521` |
| `bolex-basic` | `$36FF` |
| `bolex-mono` | `$3541` |
| `bolex-mono-basic` | `$371F` |
| `bolex-sg6` | `$35D3` |
| `bolex-sg6-basic` | `$37B1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  I/E/R/P, o par conhecido e as opções, confere
  E = I × R e P = I × E, erra uma vez, acerta até a cota
  pelo teclado e acerta pelo joystick 1, além de escolha
  O/P, Q inerte, pausa, cota 12, limites de tempo dos três
  níveis, opções próximas no difícil e derrota por dois
  erros em três circuitos:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

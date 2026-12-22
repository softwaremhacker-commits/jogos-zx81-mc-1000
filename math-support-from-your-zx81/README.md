# Math Support from Your ZX81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 571 da frente ZX 81 - MC 1000. As quatro
rotinas de matemática do type-in — fatores primos,
maior fator quadrado, equação do 2º grau e traçador
de gráficos — viram quiz: diante de uma pergunta
sobre a rotina ou um exemplo dela, escolhe-se, entre
quatro cartões, a resposta certa, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Johndaymen
Apprentice Rat"** (série Apprentice Rat). Não foi
localizada edição ZX81/TS1000 confirmada desse título
nas buscas — é conto/fábula clássica, sem jogo ZX81
localizado com esse título. Pela regra de troca da
frente, ele foi substituído por um título ZX81
confirmado ainda não convertido:

- **Math Support from Your ZX81**, type-in
  ZX81/TS1000 da revista **SYNC**, vol. 3, n. 2,
  março/abril de **1983**, p. **74**;
- o corpo da edição foi conferido: programa de
  quatro rotinas de matemática/álgebra usando as
  funções da ROM 8K, com 16K acessíveis pelo número
  do menu (1K/2K em partes) — 1 fatores primos de um
  inteiro, 2 maior fator quadrado, 3 coeficientes
  a, b, c da equação ax²+bx+c=0 com as raízes reais
  (exemplos 2x²-3x-5=0, x=2,5 ou x=-1; x²-9=0, x=3
  ou x=-3) e 4 traçador de gráficos (exemplo
  y=sen x, limite de y igual a 1) — é ZX81, não
  Spectrum nem ZX80.

Anti-duplicado: slug `math-support-from-your-zx81`,
título, variantes com e sem hífen
(`mathsupportfromyourzx81`, `math-support`,
`math-support-zx81`) e fonte revista+edição+página
(SYNC v3 n2, p. 74) foram conferidos nos três
catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da
sequência 571 — livres. É distinto de *Baby Maths*,
*Maths Maze*, *Math Maze*, *Monster Maths* e demais
títulos `math*` já convertidos. A pasta reservada
`cogitado-johndaymen-apprentice-rat/` foi renomeada
só após confirmar que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda com as 7 perguntas e **ENTER**
  começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**, em
  ciclo, tiradas das rotinas e dos exemplos:
  **PRIMOS?** (a rotina 1 fatora em primos),
  **FATOR?** (a rotina 2 procura o maior fator
  X.X), **EQUACAO?** (2X2-3X-5=0, X=2.5 ou -1),
  **GRAFICO?** (a rotina 4 desenha gráfico),
  **MENU?** (o menu tem 4 rotinas), **RAIZ?**
  (X2-9=0, X=3 ou -3) e **SEN X?** (Y=SEN X, limite
  Y=1).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** em 2×2, com a
  resposta embaralhada e distratores vizinhos do
  tema (CUBOS/PARES/RAIZES, X+X/X/2/X-1, 1/-5/5,
  TABELA/MAPA/TEXTO, 2/3/5, 9/-9/0, 3/7/40); **M**
  (ou fogo) confirma. Erro ou tempo esgotado custa
  uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas perguntas de GRAFICO e RAIZ. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um programa utilitário de quatro
  rotinas; virou partida solo curta: quiz de 4
  cartões sobre as 7 perguntas das rotinas e dos
  exemplos da descrição pública, com distratores
  vizinhos, níveis, tempo, vidas, cota, pontos e
  bônus do padrão da frente. Do original vêm o
  tema, o título e os fatos (4 rotinas, fatores
  primos, maior fator quadrado, equação do 2º grau
  com os exemplos 2X2-3X-5=0 e X2-9=0, traçador de
  gráficos com Y=SEN X e limite Y=1).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/math-support-from-your-zx81.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `math-support-from-your-zx81.wav` / `.cas` | `math-support-from-your-zx81-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `math-support-from-your-zx81-mono.wav` / `.cas` | `math-support-from-your-zx81-mono-basic.wav` / `.cas` |
| SG6 em blocos | `math-support-from-your-zx81-sg6.wav` / `.cas` | `math-support-from-your-zx81-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques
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
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `math-support-from-your-zx81` | `$34C7` |
| `math-support-from-your-zx81-basic` | `$36A5` |
| `math-support-from-your-zx81-mono` | `$34EA` |
| `math-support-from-your-zx81-mono-basic` | `$36C8` |
| `math-support-from-your-zx81-sg6` | `$366B` |
| `math-support-from-your-zx81-sg6-basic` | `$3849` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê a pergunta da memória, confere a resposta
  certa das rotinas, cartões distintos e resposta
  única, move o cursor 2×2 nos quatro sentidos,
  confirma o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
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

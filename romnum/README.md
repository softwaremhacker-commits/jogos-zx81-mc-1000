# Romnum — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 281 da frente ZX 81 - MC 1000. No templo, a águia
voa entre as colunas e o altar enquanto você diz quanto vale
o numeral romano — e o corvo cruza o céu para roubar seu
tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Eagle and the
Kite”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Romnum**, de **Keith**, de Taunton, Somerset, type-in
  para **ZX81 16K**;
- publicado na ***Sinclair Programs***, **agosto de 1985**,
  seção **Beginner** (página não localizada no texto
  digitalizado);
- o corpo da edição confere a mecânica: “este utilitário
  curto permite converter números romanos nos equivalentes
  decimais; digite um numeral romano como VIII ou MD e o
  equivalente será calculado rapidamente”, com a assinatura
  “Romnum foi escrito para o ZX-81 16K por Keith, de
  Taunton, Somerset”.

Anti-duplicado: slug `romnum`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. Candidatos descartados: **Three Towers**, da mesma
edição (Manuel Luna, Porto), por ser a Torre de Hanói já
convertida; **Potaball** e **Rugby Final**, listados como
ZX81 16K na Sinclair Library, por não ter sido localizado o
corpo da edição que os confirme. A pasta reservada
`the-eagle-and-the-kite/` foi renomeada para `romnum/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada pergunta mostra um **numeral romano** no topo, o
  **templo** no centro, entre as colunas e o altar, com a
  **águia** voando entre os dois, e **quatro cartões
  decimais** embaixo: um certo e três vizinhos. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** valores de 2 a 20, 30 s por pergunta.
  **Normal:** 21 a 100, 25 s. **Difícil:** 101 a 999, 20 s.
  A ajuda (**H**) traz a tabela I=1, V=5, X=10, L=50, C=100,
  D=500, M=1000.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra o
  valor certo (“ERA …”).
- O **corvo** cruza o topo de tempos em tempos (aviso “CORVO
  VEM!”); se chegar ao altar antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante — e a coroa de louro aparece.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o numeral
  romano e o tempo com os acertos (`TEMPO 25 OK 2`).

## Adaptações declaradas

- O original é um utilitário de conversão; aqui ele vira jogo
  de reflexo no padrão da frente: numeral romano sorteado por
  nível, quatro cartões decimais (três vizinhos gerados por
  ±1, ±5, ±10 e ±100), relógio por pergunta, pontos, vidas,
  cota e bônus. A conversão usa a tabela clássica com os
  subtrativos IV, IX, XL, XC, CD e CM.
- O templo com colunas e altar, os seis desenhos centrais
  (templo, arco, sol, águia, moeda e louro), a águia voando
  e o corvo que rouba tempo são acréscimos próprios.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/romnum.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `romnum.wav` / `romnum.cas` | `romnum-basic.wav` / `romnum-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `romnum-mono.wav` / `romnum-mono.cas` | `romnum-mono-basic.wav` / `romnum-mono-basic.cas` |
| SG6 em blocos | `romnum-sg6.wav` / `romnum-sg6.cas` | `romnum-sg6-basic.wav` / `romnum-sg6-basic.cas` |

Na CG6, céu azul, templo/altar/desenhos amarelos, colunas e
degraus verdes, corvo e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e os
cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `romnum` | `$34D7` |
| `romnum-basic` | `$36B5` |
| `romnum-mono` | `$3466` |
| `romnum-mono-basic` | `$3644` |
| `romnum-sg6` | `$346A` |
| `romnum-sg6-basic` | `$3648` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o corvo cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil (valor 101–999 conferido) e derrota pelo
  joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.

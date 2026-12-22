# Say What? — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 558 da frente ZX 81 - MC 1000. A voz vira um
histograma de 16 canais e você reconhece a palavra-comando
pelos picos altos — antes que o ruído roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Salemmen Apprentice
Rat”**. Não foi localizada edição ZX81/TS1000 confirmada
desse título. Pela regra de troca da frente, ele foi
substituído por um clássico/type-in ZX81 confirmado ainda
não convertido:

- **Say What?**, de **Brad Bennett**, type-in para
  **ZX81/TS1000 com pelo menos 16K**, na revista ***SYNC***
  vol. **3** nº **6**, **novembro/dezembro de 1983**,
  **pp. 46–56**;
- o corpo do artigo confere a mecânica: reconhecimento
  simples de voz com um amplificador construído pelo leitor
  e ligado à entrada EAR; até dez palavras de escolha do
  usuário, cada uma treinada repetindo-a oito vezes; a
  “impressão de voz” é um histograma (pseudoespectro de
  frequência) guardado em arquivo junto da palavra; no
  reconhecimento, a nova impressão é comparada às guardadas
  e a palavra mais parecida é mostrada na tela, acertando
  cerca de 9 em 10 com pronúncia consistente.

Anti-duplicado: slug `say-what`, título, a variante **Voice**
(nome do programa) e a fonte revista+edição+páginas foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da 558 e variantes de
grafia com e sem hífen — livres. A pasta reservada
`cogitado-salemmen-apprentice-rat/` foi renomeada para
`say-what/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do artigo, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 palavras), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra o **histograma da voz** em 16 canais,
  de **A** (esquerda) a **P** (direita), com o microfone
  varrendo o topo. Os **picos altos** são a assinatura da
  palavra falada. Embaixo, **quatro cartões** trazem uma
  palavra-comando e as **letras dos canais dos picos** dela
  (por exemplo, `LIST DL`: picos nos canais D e L). **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Nível fácil:** 2 picos, 30 s por palavra (RUN, LIST,
  SAVE, LOAD, COPY, STOP). **Normal:** 3 picos, 25 s (GOTO,
  THEN, FAST, SLOW, CONT, NEXT). **Difícil:** 3 picos com o
  ruído de fundo mais alto, 20 s (READ, DATA, POKE, PEEK,
  STEP, PLOT).
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  palavra certa (“ERA …”).
- O **ruído** cruza o topo de tempos em tempos (aviso “RUIDO
  VEM!”); se atravessar antes da sua resposta, rouba **5 s**
  do relógio.
- **Cota:** 6 palavras (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, palavras/cota e vidas, o tipo de
  assinatura e o tempo (`TEMPO 25 VOZ 2`).

## Adaptações declaradas

- Sem microfone nem amplificador no MC-1000: a voz é
  simulada pelo histograma de 16 canais A–P e a assinatura de
  cada palavra-comando é o conjunto de canais dos picos
  altos, declarado no cartão pelas letras dos canais. Do
  original vêm o histograma como impressão de voz, o arquivo
  de palavras treinadas, a comparação com as guardadas e
  mostrar a palavra reconhecida.
- Palavras-comando e assinaturas são próprias (6 por nível,
  18 no total); os cartões errados são outras palavras do
  mesmo nível. O ruído que rouba tempo, o relógio por
  palavra, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/say-what.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `say-what.wav` / `say-what.cas` | `say-what-basic.wav` / `say-what-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `say-what-mono.wav` / `say-what-mono.cas` | `say-what-mono-basic.wav` / `say-what-mono-basic.cas` |
| SG6 em blocos | `say-what-sg6.wav` / `say-what-sg6.cas` | `say-what-sg6-basic.wav` / `say-what-sg6-basic.cas` |

Na CG6, fundo azul, barras e cartões amarelos, topo dos
picos e cursor vermelhos, base verde. Na RG6, histograma
preto sobre fundo branco. Na SG6, os mesmos elementos em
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
| `say-what` | `$3352` |
| `say-what-basic` | `$3530` |
| `say-what-mono` | `$32E1` |
| `say-what-mono-basic` | `$34BF` |
| `say-what-sg6` | `$32E5` |
| `say-what-sg6-basic` | `$34C3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o ruído cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 6 palavras pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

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
- Pasta completa com 40 itens.

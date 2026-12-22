# Random Walks — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 372 da frente ZX 81 - MC 1000. Bolas caem por uma
peneira de portas, virando à direita com probabilidade P ou
à esquerda, até pousar numa das 9 colunas do histograma:
ajuste P, posicione o copo e apanhe a bola — sem deixar o
comedor roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Donkey and the
Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Random Walks**, de **Chandler**, type-in para **ZX81**;
- revista ***SYNC***, **vol. 2, nº 6**, edição de
  **novembro/dezembro de 1982**, páginas **100–101**;
- o corpo da edição confere: o programa para o ZX81 duplica
  o “Hexstat” — uma série de bolas cai por uma peneira de
  portas, virando à direita com probabilidade fixa P ou à
  esquerda, formando 9 colunas cujas alturas são
  proporcionais às probabilidades; no fim, um comedor apaga
  a parte de cima da tela e o histograma esperado, calculado
  pela fórmula binomial, aparece ao lado do obtido. Não é
  programa de Spectrum nem de ZX80.

Anti-duplicado: slug `random-walks`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen e tudo junto — livres.
Candidatos descartados na conferência: **Keygame**, da mesma
edição da SYNC, já convertido; **Space Warp** (SYNC vol. 2,
nº 3) é no corpo só ZX80; **Sheepdog Trial**, **On Target**,
**Number Tumbler** e **Numerology** já convertidos. A pasta
reservada `cogitado-donkey-rat/` foi renomeada para
`random-walks/` só após confirmar que o destino não existia
e que nenhum outro conversor da sequência 372 reivindicava
o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 bolas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A bola espera no funil, no topo da peneira de pinos. Antes
  de soltar, **A/Z** ajustam **P**, a probabilidade de virar
  à direita em cada porta (0,3, 0,5 ou 0,7), **O/P** movem
  o **copo** entre as 9 colunas e **M** (ou fogo) solta a
  bola. No joystick 1, cima/baixo ajustam P, esquerda/
  direita movem o copo e o fogo solta.
- A bola atravessa **8 portas**, virando à direita com
  probabilidade P ou à esquerda, e cai na coluna igual ao
  número de viradas à direita (0 a 8). O copo continua móvel
  durante a queda: apanhar na coluna certa conta para a
  cota e vale **40 + raridade da coluna para aquele P + 15
  por nível** — quanto mais longe do centro esperado, mais
  vale. Errar a coluna custa uma vida.
- Embaixo da peneira fica o **histograma** das colunas em
  que as bolas já caíram, com a marca vermelha da coluna
  central esperada para o P atual (“MEIO” na tela).
- **Nível fácil:** queda lenta, P começa em 0,5, 30 s para
  soltar. **Normal:** queda média, 25 s. **Difícil:** queda
  rápida, P começa enviesado (0,7 ou 0,3, alternando a cada
  bola), 20 s. Deixar o tempo acabar sem soltar custa uma
  vida (“BOLA PRESA!”).
- O **comedor** cruza o topo de tempos em tempos (aviso
  “COMEDOR VEM!”); se chegar ao funil antes de você soltar
  a bola, rouba **5 s** do relógio.
- **Cota:** 6 bolas apanhadas (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bolas/cota e vidas, o P atual ou
  “BOLA CAI...” e o tempo com a coluna do meio esperada.

## Adaptações declaradas

- O original é uma demonstração de estatística: o usuário
  informa P e assiste às bolas formarem o histograma, com o
  comedor apagando o topo no fim e o histograma binomial
  esperado ao lado. Aqui isso virou jogo de apanhar: o
  jogador ajusta P entre 0,3, 0,5 e 0,7, posiciona o copo
  entre as 9 colunas, solta a bola e pode corrigir o copo
  durante a queda pelas 8 portas; a marca do centro
  esperado resume, de forma simplificada e declarada, o
  histograma binomial do original.
- O comedor que rouba tempo, o relógio para soltar, pontos
  por raridade da coluna, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/random-walks.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `random-walks.wav` / `random-walks.cas` | `random-walks-basic.wav` / `random-walks-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `random-walks-mono.wav` / `random-walks-mono.cas` | `random-walks-mono-basic.wav` / `random-walks-mono-basic.cas` |
| SG6 em blocos | `random-walks-sg6.wav` / `random-walks-sg6.cas` | `random-walks-sg6-basic.wav` / `random-walks-sg6-basic.cas` |

Na CG6, céu azul, pinos, funil e copo amarelos, bola,
comedor e marcas vermelhos, chão verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e o
histograma em barras de blocos.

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
| `random-walks` | `$34CE` |
| `random-walks-basic` | `$36AC` |
| `random-walks-mono` | `$345E` |
| `random-walks-mono-basic` | `$363C` |
| `random-walks-sg6` | `$3287` |
| `random-walks-sg6-basic` | `$3465` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  copo/coluna final, ajusta P para cima e para baixo, espera
  o comedor cruzar e roubar tempo, apanha e erra de
  propósito (inclusive movendo o copo durante a queda),
  fecha a cota de 6 bolas pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 10, nível difícil (P
  enviesado) e derrota pelo joystick 1:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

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

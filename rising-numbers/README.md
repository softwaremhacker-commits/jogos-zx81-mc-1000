# Rising Numbers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 342 da frente ZX 81 - MC 1000. A conta aparece no
topo, o resultado sobe num balão e o tempo corre: quanto foi
subtraído? Responda antes de o balão chegar ao topo — e antes
que a rajada de vento roube seus segundos.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lion and the
Wolf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula; a mesma
fábula com o título invertido já rendeu **Numerology** nesta
frente. Pela regra de troca, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Rising Numbers**, de **Ms Goodridge**, type-in para
  **ZX81 1K**;
- publicado na ***ZX Computing*** de **junho/julho de 1983**,
  **pp. 46–47**, um dos seis programas educativos “Six of the
  best”, para ajudar crianças na aritmética simples;
- o corpo da edição confere a mecânica: um número inicial no
  topo, o resultado da subtração embaixo **subindo** pela
  tela, e o jogador deve dizer quanto foi subtraído antes de
  o número chegar ao topo; errar ou demorar custa uma vida.

Anti-duplicado: slug `rising-numbers`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. **Ants**, da mesma série “Six of the best”
(p. 45), já foi convertido e é outro programa; **Stairs** e
**Monster Division**, também da série, seguem livres. A
pasta reservada `cogitado-lion-wolf/` foi renomeada para
`rising-numbers/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 contas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada mostra a conta **B - ? = A** e o resultado **A**
  subindo num **balão**, entre nuvens, com um pássaro cruzando
  o topo. A pergunta é **SAIU QUANTO?**
- A resposta vai em **quatro cartões numéricos** — um deles é
  o próprio resultado, de isca. **O/P** e **A/Z** movem o
  cursor entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** número inicial de 8 a 15, 30 s por conta.
  **Normal:** 12 a 22, 25 s. **Difícil:** 18 a 27 (o teto do
  original), 20 s.
- Acertar vale **25 + 10 por nível + segundos restantes**;
  errar ou deixar o balão chegar ao topo custa uma vida e
  mostra a resposta (“SAIU 9”).
- A **rajada de vento** cruza a tela de tempos em tempos
  (aviso “VENTO VEM!”); se atravessar antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 contas certas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante — e o balão se
  salva.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, contas/cota e vidas, a conta e o
  tempo com a pergunta (`9S SAIU QUANTO?`).

## Adaptações declaradas

- Do original vêm o número inicial (até 27), o resultado
  subindo pela tela, a pergunta “quanto foi subtraído” e a
  perda de vida por erro ou demora. O balão, as nuvens, o
  pássaro e o chão são a encenação desta conversão.
- A resposta digitada do original vira quatro cartões
  numéricos, com o resultado como isca e vizinhos como
  distrações.
- O vento que rouba tempo, o relógio por conta, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/rising-numbers.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `rising-numbers.wav` / `rising-numbers.cas` | `rising-numbers-basic.wav` / `rising-numbers-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rising-numbers-mono.wav` / `rising-numbers-mono.cas` | `rising-numbers-mono-basic.wav` / `rising-numbers-mono-basic.cas` |
| SG6 em blocos | `rising-numbers-sg6.wav` / `rising-numbers-sg6.cas` | `rising-numbers-sg6-basic.wav` / `rising-numbers-sg6-basic.cas` |

Na CG6, céu verde, nuvens e letra amarelas, balão e pássaro
vermelhos, estrelas azuis. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos e os cartões em
fonte de blocos 3×5.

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
| `rising-numbers` | `$3751` |
| `rising-numbers-basic` | `$392F` |
| `rising-numbers-mono` | `$36EF` |
| `rising-numbers-mono-basic` | `$38CD` |
| `rising-numbers-sg6` | `$34F9` |
| `rising-numbers-sg6-basic` | `$36D7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a conta e o balão na grade,
  espera o vento cruzar e roubar tempo, acerta contas, erra
  de propósito, fecha a cota de 6 contas pelo teclado, deixa
  o tempo esgotar, além de pausa, cota 10, nível difícil e
  derrota pelo joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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

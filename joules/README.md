# Joules — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 364 da frente ZX 81 - MC 1000. A lâmpada acende
no centro da cena, a faísca corre pelo fio entre o poste e
a casa — e a nuvem cruza o céu para provocar um apagão e
roubar seu tempo enquanto você calcula a energia.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cat and the
Rat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula; **Cat
and Mouse**, já convertido na frente, é outro título. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Joules**, de **D Buckley**, type-in ZX81 na seção
  **Watts That?** da ***ZX Computing***, **outubro/novembro
  de 1982**, **p. 103**;
- o índice de type-ins da revista classifica o programa
  como utilitário ZX81 em BASIC — não é type-in só de
  Spectrum nem de ZX80 (o corpo da edição foi conferido
  contra as armadilhas do brief: o sumário da Sinclair
  Programs de setembro de 1983, por exemplo, traz “Errors
  and Mishaps”, que é seção de erratas, não programa).

Anti-duplicado: slug `joules`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen (`joule`, `watts-that`) — livres. Candidatos
descartados por colisão de título/conceito já convertido:
Calculating VAT (já há **VAT**), Cheque Book Balancer (já
há **Checkbook Balance** e **Bank Statement**), Areas (já
há **Area Calculator**), Chomp (é o **Dodgem Chomp**),
Fireman (já há **The Fireman**), Four in a Row (já há
**Connect Four**) e Guitar Chord Finder (já há **Chord
Master** e **Chords**). A pasta reservada
`cogitado-cat-rat/` foi renomeada para `joules/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da seção da
revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada pergunta mostra um **aparelho** (lâmpada, TV,
  geladeira, ferro, chuveiro…), a **fórmula** e os dois
  fatores, com **quatro cartões de resposta** embaixo: um
  certo e três vizinhos errados. **O/P** e **A/Z** movem o
  cursor entre os cartões e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Nível fácil:** potência **P = V × I**, em watts
  (6–30 V × 2–9 A), 30 s por pergunta. **Normal:** energia
  **E = P × t**, em Wh (50–500 W × 2–9 h), 25 s.
  **Difícil:** energia **E = P × t** em **joules**
  (100–900 W × 10–60 s), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta certa (“ERA …”).
- A **nuvem** cruza o topo de tempos em tempos (aviso
  “NUVEM VEM!”); se chegar à casa antes da sua resposta,
  provoca o apagão e rouba **5 s** do relógio.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a lâmpada
  acende no centro, com a faísca correndo pelo fio entre o
  poste e a casa.

## Adaptações declaradas

- O utilitário original virou jogo de perguntas: aparelhos,
  faixas de valores e cartões errados (resposta ± um passo
  e o dobro) são próprios, em pt-BR sem acentos. Do
  original vêm o tema — calcular energia/potência, a seção
  “Watts That?” — e o título.
- A nuvem que rouba tempo, o relógio por pergunta, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/joules.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `joules.wav` / `joules.cas` | `joules-basic.wav` / `joules-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `joules-mono.wav` / `joules-mono.cas` | `joules-mono-basic.wav` / `joules-mono-basic.cas` |
| SG6 em blocos | `joules-sg6.wav` / `joules-sg6.cas` | `joules-sg6-basic.wav` / `joules-sg6-basic.cas` |

Na CG6, céu azul, lâmpada/faísca/casa amarelas, poste e
chão verdes, nuvem e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
os cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `joules` | `$364A` |
| `joules-basic` | `$3828` |
| `joules-mono` | `$35D9` |
| `joules-mono-basic` | `$37B7` |
| `joules-sg6` | `$35DD` |
| `joules-sg6-basic` | `$37BB` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere V × I da primeira pergunta,
  espera a nuvem cruzar e roubar tempo, acerta e erra de
  propósito, fecha a cota de 6 acertos pelo teclado, deixa
  o tempo esgotar, além de pausa, cota 10, nível difícil e
  derrota pelo joystick 1:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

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

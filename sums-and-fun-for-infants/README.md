# Sums and Fun for Infants — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 323 da frente ZX 81 - MC 1000. Conte as maçãs,
some maçãs e estrelas e complete a conta nos cartões de
número — enquanto a nuvem cruza o céu para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolf and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Sums and Fun for Infants**, de **P E Bloxham**, type-in
  educativo para o **ZX81** em ***ZX Computing*** nº **5**,
  **fevereiro/março de 1983, pp. 52–57** (seção ZX81
  Education; o sumário apresenta um pacote educativo de
  somas para crianças, de seis páginas).

Anti-duplicado: slug `sums-and-fun-for-infants`, título e
fonte foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres. Candidatos descartados na
conferência do corpo da edição: *Ship Wreck* e *Jam
Search* (*Sinclair Programs*, agosto de 1984, p. 17) são
de Spectrum, não ZX81, apesar de constarem no sumário ao
lado de type-ins ZX81. A pasta reservada
`cogitado-wolf-dog/` foi renomeada para
`sums-and-fun-for-infants/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada pergunta mostra **maçãs e estrelas** em grupos no
  centro, entre a árvore e a casa, com a **conta** no alto
  e **quatro cartões de número** embaixo: um certo e três
  vizinhos. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** contar as maçãs (2 a 9), 30 s por
  pergunta. **Normal:** somar os dois grupos (conta até
  18), 25 s. **Difícil:** subtrair (maçãs riscadas) ou
  achar a parcela que falta (`4 + ? = 11`), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  resposta certa (“ERA …”).
- A **nuvem** cruza o topo de tempos em tempos (aviso
  “NUVEM VEM!”); se atravessar antes da sua resposta, rouba
  **5 s** do relógio.
- **Cota:** 8 acertos (padrão) ou 12. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, a conta e o
  tempo com as certas (`TEMPO 25 CERTA 2`).

## Adaptações declaradas

- As contas, os grupos de maçãs/estrelas e os desenhos são
  próprios; os cartões errados são números vizinhos gerados
  sem repetir. Do original vêm o tema (somas para crianças)
  e o caráter educativo; a divisão em contar/somar/
  subtrair-e-completar é a leitura desta conversão.
- A nuvem que rouba tempo, o relógio por pergunta, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/sums-and-fun-for-infants.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sums-and-fun-for-infants.wav` / `sums-and-fun-for-infants.cas` | `sums-and-fun-for-infants-basic.wav` / `sums-and-fun-for-infants-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sums-and-fun-for-infants-mono.wav` / `sums-and-fun-for-infants-mono.cas` | `sums-and-fun-for-infants-mono-basic.wav` / `sums-and-fun-for-infants-mono-basic.cas` |
| SG6 em blocos | `sums-and-fun-for-infants-sg6.wav` / `sums-and-fun-for-infants-sg6.cas` | `sums-and-fun-for-infants-sg6-basic.wav` / `sums-and-fun-for-infants-sg6-basic.cas` |

Na CG6, céu azul, maçãs e cursor vermelhos, estrelas, sol
e casa amarelos, árvore e chão verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
os cartões em fonte de blocos 3×5.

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
| `sums-and-fun-for-infants` | `$34ED` |
| `sums-and-fun-for-infants-basic` | `$36CB` |
| `sums-and-fun-for-infants-mono` | `$347C` |
| `sums-and-fun-for-infants-mono-basic` | `$365A` |
| `sums-and-fun-for-infants-sg6` | `$3388` |
| `sums-and-fun-for-infants-sg6-basic` | `$3566` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera a nuvem cruzar e roubar tempo,
  acerta e erra de propósito, fecha a cota de 8 acertos pelo
  teclado, deixa o tempo esgotar, além de pausa, cota 12,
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

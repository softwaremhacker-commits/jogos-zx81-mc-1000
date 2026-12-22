# Bowls — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 561 da frente ZX 81 - MC 1000. Boliche de
pista curta: mire a bola entre seis faixas, lance e
curve no caminho para derrubar os pinos com o menor
número de bolas.

## Origem e troca declarada

O cogitado reservado da sequência era **“Bakeremen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Bowls**, jogo nº 9 do pacote *1K Wonders*, da
  **XCX Software**, para ZX81 1K (folheto de instruções
  preservado no ZXDB/Spectrum Computing, entrada
  0031503; o ano não consta no folheto);
- o corpo do folheto foi conferido: as teclas 6 e 7
  movem a bola para cima e para baixo e é preciso
  derrubar os pinos (skittles) com o menor número de
  bolas possível — não é Spectrum nem ZX80.

Anti-duplicado: slug `bowls`, título, variantes com e
sem hífen e fonte+edição foram conferidos nos três
catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência
561 (Hermistonmen, Lagrandemen e Ontariomen
Apprentice Rat) — livres. É distinto de *ZX81 Micro
Bowls* (bocha inglesa, Home Computing Weekly) e de
*Skittles* (Sinclair/ICL), já convertidos. A pasta
reservada `cogitado-bakeremen-apprentice-rat/` foi
renomeada para `bowls/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do folheto, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade da bola), **B** alterna
  a cota (20 ou 30 pinos), **H** abre a ajuda com um
  exemplo, e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A bola fica à esquerda da pista, numa de **6
  faixas**, com a mira pontilhada. **A** sobe e **Z**
  desce de faixa (ou cima/baixo do joystick 1), como
  as teclas 6/7 do original. **M** (ou o fogo do
  joystick 1) **lança** a bola — e A/Z continua
  valendo com ela rolando, para **curvar** no caminho.
- À direita ficam **12 pinos** em triângulo. Pino
  atingido derruba também os vizinhos da mesma coluna
  e o de trás na mesma faixa; cada pino vale **20**
  pontos e conta para a cota. Limpar a pista vale
  **100** e repõe os 12 pinos.
- Duas **barreiras** verdes param a bola se ela passar
  na faixa delas — curve para desviar. As barreiras
  mudam de faixa a cada bola.
- Bola que não derruba nenhum pino tira uma das **3
  vidas**; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, pinos/cota e vidas; a linha
  de informação mostra pinos, bolas lançadas e pinos
  em pé.

## Adaptações declaradas

- Do original vêm a bola que sobe e desce entre
  faixas e o objetivo de derrubar os pinos com poucas
  bolas. As 6 faixas fixas, os 12 pinos em triângulo
  com derrubada em cadeia, as barreiras, a curva com a
  bola rolando e os pontos são acréscimos para dar
  objetivo e partida solo curta.
- Níveis, cota 20/30, vidas, vida extra na metade e
  bônus de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/bowls.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bowls.wav` / `bowls.cas` | `bowls-basic.wav` / `bowls-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bowls-mono.wav` / `bowls-mono.cas` | `bowls-mono-basic.wav` / `bowls-mono-basic.cas` |
| SG6 em blocos | `bowls-sg6.wav` / `bowls-sg6.cas` | `bowls-sg6-basic.wav` / `bowls-sg6-basic.cas` |

Na CG6, pista azul, faixas e barreiras verdes, pinos
amarelos com pescoço vermelho, bola vermelha e textos
amarelos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só bola, pinos, barreiras e
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bowls` | `$32B8` |
| `bowls-basic` | `$3496` |
| `bowls-mono` | `$32DD` |
| `bowls-mono-basic` | `$34BB` |
| `bowls-sg6` | `$3476` |
| `bowls-sg6-basic` | `$3654` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere os
  pinos em pé e o valor do pino, joga pelo teclado
  mirando, lançando e curvando a bola entre as
  barreiras até cumprir a cota de 20 (com vida extra na
  metade), testa pausa/R/T, cota 30, Q inerte e
  sobe/desce, e pelo joystick 1 sobe/desce de faixa e
  depois mira de propósito na faixa da barreira até
  perder as vidas com bolas sem pino:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre branco);
  - SG6: **79/79**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

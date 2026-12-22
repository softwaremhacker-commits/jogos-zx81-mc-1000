# Defenda — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 564 da frente ZX 81 - MC 1000. Defesa do
caça: o inimigo avança pela grade de 18 casas em
direção ao caça — mire a faixa e a distância e zape
antes que ele passe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Echomen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido. O
primeiro substituto, *Arrow Fire* do mesmo pacote,
foi abandonado por colisão de slug com outro
conversor em paralelo (sequência 563), conforme a
regra anti-colisão; o substituto final é:

- **Defenda**, jogo nº 7 do pacote *1K Wonders*, da
  **XCX Software**, para ZX81 1K (folheto de instruções
  preservado no ZXDB/Spectrum Computing, entrada
  0031503; o ano não consta no folheto);
- o corpo do folheto foi conferido: é preciso defender
  o caça zapando o inimigo que se aproxima antes que
  ele chegue — não é Spectrum nem ZX80.

Anti-duplicado: slug `defenda`, título, variantes com
e sem hífen e fonte+edição foram conferidos nos três
catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da
sequência 564 (Irrigonmen, Stanfieldmen e Umatillamen
Apprentice Rat) — livres. É distinto de *QS Defenda*
(Quicksilva), já convertido. A pasta reservada
`cogitado-echomen-apprentice-rat/` foi renomeada só
após confirmar que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do folheto, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade do avanço do inimigo
  e do zap), **B** alterna a cota (6 ou 10 inimigos
  zapados), **H** abre a ajuda com um exemplo, e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle,
  sem misturar.
- O caça fica à esquerda e o inimigo surge à direita,
  numa grade de **6 faixas × 3 distâncias** (18 casas),
  avançando uma distância de cada vez em direção ao
  caça. A mira pontilhada vai até a distância
  escolhida, marcada em vermelho no topo. **A** sobe e
  **Z** desce de faixa, **O** mira mais perto e **P**
  mais longe (ou as direções do joystick 1). **M** (ou
  o fogo do joystick 1) **zapa** a casa mirada.
- Zap certo vale **50** pontos mais **25** pela
  distância do inimigo (longe vale mais) e conta para
  a cota; um inimigo novo surge à direita. Zap errado
  só perde tempo — o inimigo continua avançando.
- Inimigo que passa pelo caça tira uma das **3
  vidas**; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, zapados/cota e vidas; a
  linha de informação mostra zapados, distância do
  inimigo e quantos já passaram.

## Adaptações declaradas

- Do original vêm defender o caça zapando o inimigo
  que se aproxima. A grade de 6 faixas × 3 distâncias,
  o avanço por casas, a mira com A/Z e O/P, os pontos
  por distância e o zap errado sem custo direto são
  acréscimos para dar objetivo e partida solo curta.
- Níveis, cota 6/10, vidas, vida extra na metade e
  bônus de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z, O/P e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/defenda.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `defenda.wav` / `defenda.cas` | `defenda-basic.wav` / `defenda-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `defenda-mono.wav` / `defenda-mono.cas` | `defenda-mono-basic.wav` / `defenda-mono-basic.cas` |
| SG6 em blocos | `defenda-sg6.wav` / `defenda-sg6.cas` | `defenda-sg6-basic.wav` / `defenda-sg6-basic.cas` |

Na CG6, campo azul, faixas verdes, inimigo vermelho
com centro amarelo, caça vermelho e textos amarelos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só caça, mira, zap, inimigo e
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `defenda` | `$3190` |
| `defenda-basic` | `$336E` |
| `defenda-mono` | `$31B3` |
| `defenda-mono-basic` | `$3391` |
| `defenda-sg6` | `$32FB` |
| `defenda-sg6-basic` | `$34D9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  distância e a posição pública do inimigo visível,
  joga pelo teclado mirando faixa e distância e
  zapando até cumprir a cota de 6 (com vida extra na
  metade), testa pausa/R/T, cota 10, Q inerte e os
  quatro sentidos da mira, e pelo joystick 1 move a
  mira nos quatro sentidos e depois não zapa, deixando
  os inimigos passarem até perder as vidas:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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

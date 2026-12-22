# Rats — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 556 da frente ZX 81 - MC 1000. Preso num
esgoto, o fugitivo segue viagem entre seis faixas
desviando dos ratos que vêm ao encontro dele — e
catando os queijos que aparecem pelo caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **“Albanymen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Rats**, jogo nº 8 do pacote *1K Wonders*, da
  **XCX Software**, para ZX81 1K (folheto de instruções
  preservado no ZXDB/Spectrum Computing, entrada
  0031503; o ano não consta no folheto);
- o corpo do folheto foi conferido: você é um
  criminoso indefeso preso num esgoto, continua a
  viagem evitando os ratos e usa as teclas 6 e 7 para
  subir e descer, saindo do caminho do rato — não é
  Spectrum nem ZX80.

Anti-duplicado: slug `rats`, título, variantes com e
sem hífen e fonte+edição foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo as paralelas da sequência 556 (Lebanonmen,
Sweethomemen e Brownsvillemen Apprentice Rat) —
livres. É distinto de *Rat Invasion*, *Rat Race* e
*Sewer Rat*, já convertidos. A pasta reservada
`cogitado-albanymen-apprentice-rat/` foi renomeada para
`rats/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do folheto, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade e o ritmo dos ratos),
  **B** alterna a cota (6 ou 10 queijos), **H** abre a
  ajuda com um exemplo, e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- O fugitivo fica à esquerda do esgoto, numa de **6
  faixas**. **A** sobe e **Z** desce de faixa (ou
  cima/baixo do joystick 1), como as teclas 6/7 do
  original. Os **ratos** vêm da direita na faixa deles:
  se um encostar, é mordida e perde uma vida (com um
  respiro de invulnerabilidade depois). Rato que passa
  sem morder vale **10** pontos.
- **Queijos** descem pelo esgoto de tempos em tempos:
  pegue-os ficando na mesma faixa quando chegarem —
  cada um vale **50** pontos e conta para a cota.
- **M** (ou o fogo do joystick 1) faz o fugitivo
  **gritar**: rato na mesma faixa, perto, foge
  espantado e vale **15** pontos; o grito tem recarga
  de alguns segundos.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, queijos/cota e vidas; a
  linha de informação mostra queijos, metros da jornada
  e ratos na tela.

## Adaptações declaradas

- Do original vêm o esgoto, o criminoso em viagem, os
  ratos a evitar e o sobe/desce entre faixas para sair
  do caminho. As 6 faixas fixas, os queijos da cota, o
  grito que espanta, os pontos por rato que passa e os
  metros da jornada são acréscimos para dar objetivo e
  partida solo curta.
- Níveis, cota 6/10, vidas, vida extra na metade e
  bônus de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/rats.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `rats.wav` / `rats.cas` | `rats-basic.wav` / `rats-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `rats-mono.wav` / `rats-mono.cas` | `rats-mono-basic.wav` / `rats-mono-basic.cas` |
| SG6 em blocos | `rats-sg6.wav` / `rats-sg6.cas` | `rats-sg6-basic.wav` / `rats-sg6-basic.cas` |

Na CG6, esgoto azul, faixas e ratos verdes, textos
amarelos e destaque vermelho. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só ratos, queijo, fugitivo e
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `rats` | `$34E0` |
| `rats-basic` | `$36BE` |
| `rats-mono` | `$3503` |
| `rats-mono-basic` | `$36E1` |
| `rats-sg6` | `$3589` |
| `rats-sg6-basic` | `$3767` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  faixa e o valor do queijo, joga pelo teclado
  desviando dos ratos e catando queijos até cumprir a
  cota de 6 (com vida extra na metade), testa pausa/R/T,
  cota 10, Q inerte e sobe/desce, e pelo joystick 1
  sobe/desce de faixa e depois entra de propósito na
  faixa dos ratos até perder as vidas:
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

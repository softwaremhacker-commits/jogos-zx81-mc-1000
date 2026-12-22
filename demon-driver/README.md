# Demon Driver — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 559 da frente ZX 81 - MC 1000. Guie o carro
pelo trânsito denso, desviando dos outros carros — e
catando os galões de combustível pelo caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **“Ashlandmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Demon Driver**, jogo nº 1 do pacote *1K Wonders*,
  da **XCX Software**, para ZX81 1K (folheto de
  instruções preservado no ZXDB/Spectrum Computing,
  entrada 0031503; o ano não consta no folheto);
- o corpo do folheto foi conferido: guie o carro pelo
  trânsito denso pelo maior tempo que puder, evitando
  os outros carros, pegando combustível pelo caminho
  para pontos extras, com as teclas 5 e 8 para guiar
  — não é Spectrum nem ZX80.

Anti-duplicado: slug `demon-driver`, título, variantes
com e sem hífen e fonte+edição foram conferidos no
catálogo `CATALOGO-ZX81.md`, em `catalogo-faixa-b.md`,
em `catalogo-faixa-c.md`, em `repo/` e em todas as
pastas `sequencia-*/` (faixas A/B/C), incluindo as
paralelas da sequência 559 — livres. É distinto de
*Demonstration* e de *Knights and Demons*, já
convertidos. A pasta reservada
`cogitado-ashlandmen-apprentice-rat/` foi renomeada
para `demon-driver/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública do folheto, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade e o ritmo do
  trânsito), **B** alterna a cota (6 ou 10 galões),
  **H** abre a ajuda com um exemplo, e **ENTER**
  começa no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- O carro fica à esquerda da pista, numa de **6
  faixas**. **A** sobe e **Z** desce de faixa (ou
  cima/baixo do joystick 1). Os **carros do trânsito**
  vêm da direita na faixa deles: se um encostar, é
  batida e perde uma vida (com um respiro de
  invulnerabilidade depois). Carro que passa sem
  bater vale **10** pontos.
- **Galões de combustível** descem pela pista de
  tempos em tempos: pegue-os ficando na mesma faixa
  quando chegarem — cada um vale **50** pontos e
  conta para a cota.
- **M** (ou o fogo do joystick 1) **buzina**: carro na
  mesma faixa, perto, sai da frente e vale **15**
  pontos; a buzina tem recarga de alguns segundos.
- São **3 vidas**; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, galões/cota e vidas; a
  linha de informação mostra galões, quilômetros da
  viagem e carros na tela.

## Adaptações declaradas

- Do original vêm o carro no trânsito denso, desviar
  dos outros carros e pegar combustível para pontos
  extras. As 6 faixas fixas com A/Z (no original, 5 e
  8 guiam), os galões da cota, a buzina que afasta,
  os pontos por carro que passa e os quilômetros da
  viagem são acréscimos para dar objetivo e partida
  solo curta.
- Níveis, cota 6/10, vidas, vida extra na metade e
  bônus de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/demon-driver.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `demon-driver.wav` / `demon-driver.cas` | `demon-driver-basic.wav` / `demon-driver-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `demon-driver-mono.wav` / `demon-driver-mono.cas` | `demon-driver-mono-basic.wav` / `demon-driver-mono-basic.cas` |
| SG6 em blocos | `demon-driver-sg6.wav` / `demon-driver-sg6.cas` | `demon-driver-sg6-basic.wav` / `demon-driver-sg6-basic.cas` |

Na CG6, pista azul, faixas e carros do trânsito
verdes, textos amarelos, carro do jogador e destaque
vermelhos, galões amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só carros, galão, jogador e
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `demon-driver` | `$3482` |
| `demon-driver-basic` | `$3660` |
| `demon-driver-mono` | `$34A7` |
| `demon-driver-mono-basic` | `$3685` |
| `demon-driver-sg6` | `$35D0` |
| `demon-driver-sg6-basic` | `$37AE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê faixa/galão/carros, desvia, buzina, pega os
  galões até fechar a cota pelo teclado, confere
  pausa/cota 10 e derrota por batidas pelo joystick
  1:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre
    branco);
  - SG6: **79/79**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

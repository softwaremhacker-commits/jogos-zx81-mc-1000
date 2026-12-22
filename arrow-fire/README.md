# Arrow Fire — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 563 da frente ZX 81 - MC 1000. Tiro ao
alvo com adivinhação: um dos 12 alvos de palha é o
alvo de ouro escondido, e a única dica é a faixa
dele — mire, dispare e curve a flecha no vento.

## Origem e troca declarada

O cogitado reservado da sequência era **“Boardmanmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Arrow Fire**, jogo nº 11 do pacote *1K Wonders*,
  da **XCX Software**, para ZX81 1K (folheto de
  instruções preservado no ZXDB/Spectrum Computing,
  entrada 0031503; o ano não consta no folheto);
- o corpo do folheto foi conferido: é preciso
  adivinhar onde o alvo está na linha, digitar um
  número de 1 a 27 e ver se a flecha acerta o alvo
  no lugar certo — não é Spectrum nem ZX80.

Anti-duplicado: slug `arrow-fire`, título, variante
sem hífen (`arrowfire`) e fonte+pacote+número 11
foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da
sequência 563 — livres. É distinto de *Arrows Game*,
já convertido. A pasta reservada
`cogitado-boardmanmen-apprentice-rat/` foi renomeada
para `arrow-fire/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública do folheto, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade da flecha), **B**
  alterna a cota (20 ou 30 alvos), **H** abre a ajuda
  com um exemplo, e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- A flecha fica à esquerda do campo, numa de **6
  faixas**, com a mira pontilhada. **A** sobe e **Z**
  desce de faixa (ou cima/baixo do joystick 1).
  **M** (ou o fogo do joystick 1) **dispara** a
  flecha — e A/Z continua valendo com ela voando,
  para **curvar no vento**.
- À direita ficam **12 alvos de palha** em triângulo.
  Um deles, sorteado a cada campo e sem marca
  visível, é o **alvo de ouro**: a linha de informação
  mostra `O` seguido da faixa dele (1 a 6), a única
  dica, como no palpite de posição do original.
- Alvo atingido derruba também os vizinhos da mesma
  coluna e o de trás na mesma faixa; cada alvo vale
  **20** pontos e conta 1 para a cota. O alvo de ouro
  vale **100** e conta 3. Limpar o campo vale **100**
  e repõe os 12 alvos, com novo alvo de ouro.
- Dois **escudos** verdes param a flecha se ela
  passar na faixa deles — curve para desviar. Os
  escudos mudam de faixa a cada flecha.
- Flecha que não derruba nenhum alvo tira uma das
  **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, alvos/cota e vidas; a
  linha de informação mostra alvos, flechas
  disparadas, alvos em pé e a faixa do ouro.

## Adaptações declaradas

- Do original vêm o palpite sobre a posição do alvo
  e o disparo da flecha. A linha numerada de 1 a 27
  virou o campo de 6 faixas com 12 alvos, a dica da
  faixa do ouro, a curva no vento, os escudos e os
  pontos são acréscimos para dar objetivo e partida
  solo curta.
- Níveis, cota 20/30, vidas, vida extra na metade e
  bônus de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/arrow-fire.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `arrow-fire.wav` / `arrow-fire.cas` | `arrow-fire-basic.wav` / `arrow-fire-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `arrow-fire-mono.wav` / `arrow-fire-mono.cas` | `arrow-fire-mono-basic.wav` / `arrow-fire-mono-basic.cas` |
| SG6 em blocos | `arrow-fire-sg6.wav` / `arrow-fire-sg6.cas` | `arrow-fire-sg6-basic.wav` / `arrow-fire-sg6-basic.cas` |

Na CG6, céu azul, alvos amarelos com centro
vermelho, escudos e linhas verdes, flecha vermelha e
textos amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só flecha, alvos, escudos e
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `arrow-fire` | `$3430` |
| `arrow-fire-basic` | `$360E` |
| `arrow-fire-mono` | `$3455` |
| `arrow-fire-mono-basic` | `$3633` |
| `arrow-fire-sg6` | `$35C6` |
| `arrow-fire-sg6-basic` | `$37A4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere
  os alvos em pé e o valor do alvo, joga pelo teclado
  mirando, disparando e curvando a flecha entre os
  escudos até cumprir a cota de 20 (com vida extra na
  metade), testa pausa/R/T, cota 30, Q inerte e
  sobe/desce, e pelo joystick 1 sobe/desce de faixa e
  depois mira de propósito na faixa do escudo até
  perder as vidas com flechas sem alvo:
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

# Ghastly Gonzo — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 610 da frente ZX 81 - MC 1000. O Gonzo
horripilante pula entre as 10 casas da casa
assombrada: leve o cursor até ele e prenda-o com M
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“Ouraymen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Ghastly Gonzo**, de **Michael Cronin**, type-in
  ZX81 na revista *Sinclair User*, janeiro de 1985,
  p. 116 (lista de type-ins ZX80/81 do The Type
  Fantastic: computador 81, jogo em BASIC — não é
  Spectrum nem ZX80).

Anti-duplicado: slug `ghastly-gonzo`, título, variante
sem hífen (`ghastlygonzo`) e fonte+edição+página foram
conferidos no catálogo, nas faixas B e C, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as
reservadas das sequências 609 e 610 do lote — livres.
A pasta reservada `cogitado-ouraymen-apprentice-rat/`
foi renomeada para `ghastly-gonzo/` só após confirmar
que o destino não existia, e 609/610 foram reconferidas
após a renomeação e antes de finalizar.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo de cada captura — 10, 8 ou
  6 segundos — e a frequência do pulo do Gonzo), **B**
  alterna a cota (6 ou 10 capturas), **H** abre a
  ajuda, e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O Gonzo é o **G!** numa das **10 casas** (2 fileiras
  de 5) e pula de casa em casa. Mova o cursor com
  **O/P/A/Z** (ou as direções do joystick 1) até a casa
  dele e aperte **M** (ou fogo) para prender: vale 50
  pontos mais 100 e bônus pelo tempo restante. Prender
  na casa errada, ou deixar o tempo esgotar, custa uma
  vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, capturas/cota e vidas; a
  linha de informação mostra capturas e tempo restante.

## Adaptações declaradas

- Sem descrição pública detalhada da mecânica original
  além do título e da ficha do type-in, o jogo foi
  recriado do título: monstro que pula entre casas,
  cursor que o persegue e captura com botão contra o
  relógio.
- Níveis, cota 6/10, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo
  curta.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/ghastly-gonzo.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ghastly-gonzo.wav` / `ghastly-gonzo.cas` | `ghastly-gonzo-basic.wav` / `ghastly-gonzo-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ghastly-gonzo-mono.wav` / `ghastly-gonzo-mono.cas` | `ghastly-gonzo-mono-basic.wav` / `ghastly-gonzo-mono-basic.cas` |
| SG6 em blocos | `ghastly-gonzo-sg6.wav` / `ghastly-gonzo-sg6.cas` | `ghastly-gonzo-sg6-basic.wav` / `ghastly-gonzo-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ghastly-gonzo` | `$32F2` |
| `ghastly-gonzo-basic` | `$34D0` |
| `ghastly-gonzo-mono` | `$3315` |
| `ghastly-gonzo-mono-basic` | `$34F3` |
| `ghastly-gonzo-sg6` | `$3496` |
| `ghastly-gonzo-sg6-basic` | `$3674` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  casa do Gonzo e as linhas de informação, joga pelo
  teclado capturando até cumprir a cota de 6 (com vida
  extra na metade), testa pausa/R/T, cota 10, Q inerte,
  e pelo joystick 1 captura uma vez e depois erra de
  propósito até perder as vidas:
  - CG6: **82/82**;
  - RG6: **83/83** (checagem extra preto sobre branco);
  - SG6: **82/82**.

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

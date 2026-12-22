# Bugbite — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 382 da frente ZX 81 - MC 1000. Você e a CPU montam
um inseto rolando um dado de quatro lados: 1 dá a cabeça, 2 e
3 dão as pernas e 4 dá o corpo — sempre na ordem. Quem
completar o inseto primeiro vence a rodada.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Miner and the
Rat"** (conto/fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto (Miner, Manic Miner, Rat
Race, Sewer Rat e Rat Invasion, já convertidos, são outros
jogos). Pela regra de troca da frente, ele foi substituído por
um type-in ZX81 confirmado ainda não convertido:

- **Bugbite**, type-in **ZX81** de 1K;
- publicado em ***49 Explosive Games for the ZX81***, edição
  de **Tim Hartnell** (**Interface, 1981**), **p. 31**;
- o corpo da edição traz o programa para o ZX81 (e ZX80 de
  ROM nova) descrevendo o dado de quatro lados, o inseto seu
  à esquerda e o do computador à direita, com cabeça, pernas
  e corpo na ordem — ou seja, há edição ZX81 confirmada.

Anti-duplicado: título, slug `bugbite` e variantes
`bug-bite`/`bug bite`, e fonte (livro + edição + página)
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidatos descartados na
conferência: **Random Barchart** e **Reaction Timer** (do
*ZX81 BASIC Book*) são variantes próximas de Bar Chart e
Reaction, já convertidos — e um irmão da sequência 382
reivindicou Reaction Timer; **Dodgem**, do mesmo livro, é
variante de Dodgems/Dodgem Chomp. A pasta reservada
`cogitado-miner-rat/` foi renomeada para `bugbite/` só após
confirmar que o destino não existia; nenhum outro conversor
da sequência 382 reivindicou o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 insetos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada é um inseto novo (besouro, formiga, aranha,
  grilo, joaninha, cigarra). O seu fica à esquerda; o da CPU,
  à direita. Uma borboleta cruza o alto da tela.
- O **dado gira** de 1 a 4 no alto da tela. **M** (ou fogo)
  para o dado: se a face for exatamente a parte que falta
  (1 cabeça, 2 perna, 3 perna, 4 corpo), a parte entra e vale
  **25 pontos**; face errada conta erro, sem perder vida.
  Depois da sua tentativa, a **CPU rola** o dado dela.
- A **aranha** cruza o alto de tempos em tempos e, ao chegar,
  dá uma rolagem extra à CPU.
- Completar o inseto vale **50 + 25 por nível + segundos
  restantes**, além dos 25 por parte. Se o tempo acabar,
  vence quem tiver mais partes; empate ou CPU completa custa
  uma vida.
- **Nível A:** fácil tem dado lento, CPU acertando 12% das
  roladas e 75 s; normal, dado médio, 25% e 60 s; difícil,
  dado rápido, 40% e 45 s.
- **Cota:** 2 insetos (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, insetos/cota e vidas; as barras
  VOCE e CPU comparam as partes montadas, e a linha de
  informação mostra o inseto, o tempo, a face do dado e a
  parte que falta.

## Adaptações declaradas

- Do original vêm o dado de quatro lados, a ordem das partes
  (1 cabeça, 2 e 3 pernas, 4 corpo) e os dois insetos lado a
  lado, o seu à esquerda e o do computador à direita.
- Acréscimos do padrão da frente para partida solo curta: o
  dado gira e você para na face (habilidade de tempo, em vez
  de sorte pura), a CPU rola após cada tentativa sua com
  chance por nível, aranha com rolagem extra, borboleta,
  insetos nomeados por rodada, relógio da rodada decidindo
  pelo avanço, níveis, vidas, pontos, cota e bônus.
- Controles do MC-1000 (M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/bugbite.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bugbite.wav` / `bugbite.cas` | `bugbite-basic.wav` / `bugbite-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bugbite-mono.wav` / `bugbite-mono.cas` | `bugbite-mono-basic.wav` / `bugbite-mono-basic.cas` |
| SG6 em blocos | `bugbite-sg6.wav` / `bugbite-sg6.cas` | `bugbite-sg6-basic.wav` / `bugbite-sg6-basic.cas` |

Na CG6, céu azul, grama e pernas verdes, seu inseto e o dado
amarelos, CPU, cabeça e aranha vermelhos, contornos azuis. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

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
| `bugbite` | `$35D9` |
| `bugbite-basic` | `$37B7` |
| `bugbite-mono` | `$359A` |
| `bugbite-mono-basic` | `$3778` |
| `bugbite-sg6` | `$3447` |
| `bugbite-sg6-basic` | `$3625` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  face do dado e a parte que falta e para o dado na face
  certa — monta os 2 insetos da cota pelo teclado, monta
  parte pelo joystick 1 e perde por tempo esgotado, além de
  aranha dando rolagem à CPU, face errada contando erro,
  pausa, cota 3, difícil e derrota completa:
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

Preparado por Marcelo Coelho Silva.

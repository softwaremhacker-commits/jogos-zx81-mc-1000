# Postman Pat — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 565 da frente ZX 81 - MC 1000. O carteiro
atravessa a rua de 6 faixas desviando dos carros
para entregar a carta nas casas do topo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Condonmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Postman Pat**, jogo nº 18 do pacote *1K Wonders*,
  da **XCX Software**, para ZX81 1K (folheto de
  instruções preservado no ZXDB/Spectrum Computing,
  entrada 0031503; o ano não consta no folheto);
- o corpo do folheto foi conferido: o carteiro
  atravessa a rua desviando dos obstáculos para
  entregar as cartas, com as teclas 5 e 8 — não é
  Spectrum nem ZX80.

Anti-duplicado: slug `postman-pat`, título, variantes
com e sem hífen (`postmanpat`) e fonte+edição foram
conferidos nos três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo as paralelas da sequência 565 (Arlingtonmen,
Fossilmen e Mitchellmen Apprentice Rat) — livres. É
distinto de *Postman* (type-in da *Sinclair Programs*,
novembro/dezembro de 1982), já convertido, de outra
fonte e mecânica. A pasta reservada
`cogitado-condonmen-apprentice-rat/` foi renomeada só
após confirmar que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do folheto, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade dos carros), **B**
  alterna a cota (6 ou 10 entregas), **H** abre a
  ajuda com um exemplo, e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- O carteiro começa na calçada de baixo. A rua tem
  **6 faixas** com **2 carros por faixa**, em sentidos
  alternados. **A** sobe e **Z** desce de fileira,
  **O** vai para a esquerda e **P** para a direita
  (ou as direções do joystick 1).
- Chegar às **casas do topo** entrega a carta, vale
  **100** pontos, conta para a cota e o carteiro volta
  à calçada de baixo com a próxima carta.
- Carro que acerta o carteiro tira uma das **3
  vidas** e ele volta à calçada; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, entregas/cota e vidas; a
  linha de informação mostra entregas, fileira atual
  e quantos atropelos já houve.

## Adaptações declaradas

- Do original vêm atravessar a rua desviando dos
  obstáculos para entregar as cartas. A rua de 6
  faixas com 2 carros por faixa em sentidos
  alternados, o movimento em grade com A/Z e O/P, as
  casas no topo como ponto de entrega e os 100 pontos
  por entrega são acréscimos para dar objetivo e
  partida solo curta.
- Níveis, cota 6/10, vidas, vida extra na metade e
  bônus de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z e O/P ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/postman-pat.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `postman-pat.wav` / `postman-pat.cas` | `postman-pat-basic.wav` / `postman-pat-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `postman-pat-mono.wav` / `postman-pat-mono.cas` | `postman-pat-mono-basic.wav` / `postman-pat-mono-basic.cas` |
| SG6 em blocos | `postman-pat-sg6.wav` / `postman-pat-sg6.cas` | `postman-pat-sg6-basic.wav` / `postman-pat-sg6-basic.cas` |

Na CG6, rua azul com faixas verdes, carros vermelhos
com cabine amarela, casas amarelas de telhado
vermelho, carteiro vermelho com a carta amarela e
textos amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só carteiro, carros e linhas
  alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `postman-pat` | `$30D4` |
| `postman-pat-basic` | `$32B2` |
| `postman-pat-mono` | `$30F7` |
| `postman-pat-mono-basic` | `$32D5` |
| `postman-pat-sg6` | `$31C3` |
| `postman-pat-sg6-basic` | `$33A1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  posição pública do carteiro e dos carros visíveis,
  joga pelo teclado atravessando a rua e entregando
  até cumprir a cota de 6 (com vida extra na metade),
  testa pausa/R/T, cota 10, Q inerte e os quatro
  sentidos, e pelo joystick 1 move nos quatro sentidos
  e depois espera na faixa, sendo atropelado até
  perder as vidas:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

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

# Horse Racing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 550 da frente ZX 81 - MC 1000. A aposta e as
odds do cavalo aparecem na tela: acerte o cartão com o
total devolvido antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Sherwoodmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Horse Racing**, de **George Skinner**, type-in
  **ZX81** em *Home Computing Weekly* nº 30, 27 de
  setembro a 3 de outubro de 1983, p. 23;
- o corpo da edição foi conferido (ZX81, não Spectrum
  nem ZX80): são três programas úteis de Skinner na
  página — Horse Racing, Gas Bill e Electricity Bill,
  estes dois já convertidos. O Horse Racing pede a
  aposta, as odds na forma 3/1, 7/2, 9/4 e o nome do
  cavalo apoiado, calcula o prêmio e, se o jogador
  quiser, transfere o prêmio para o próximo cavalo —
  dois vencedores no mesmo dia. O ponto decimal vai
  antes dos pence, e o texto observa que o programa
  também serve para outras corridas, como galgos.

Anti-duplicado: slug `horse-racing`, título, variantes
com e sem hífen (`horseracing`) e fonte+edição+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da
sequência 550 (Tualatinmen, Wilsonvillemen e
Kingcitymen Apprentice Rat) — livres. É distinto de
**Horse Race** (ZX81 2K, 1982) e de **Racehorse
Trainer**, já convertidos: título, autor e fonte
diferentes. A pasta reservada
`cogitado-sherwoodmen-apprentice-rat/` foi renomeada
para `horse-racing/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do programa, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por rodada), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com a conta do
  prêmio, e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra um cavalo (VENTO, TROVAO, ESTRELA,
  RELAMPAGO, COMETA, FURIA ou VELOZ), a **aposta em
  pence** e as **odds a/b** (3/1, 7/2, 9/4, 5/2, 2/1,
  5/4, 7/4 ou 4/1), com **4 cartões** de valores em
  pence. O prêmio é aposta × a/b e o cartão certo é o
  **total devolvido**, aposta + prêmio. Os outros
  cartões trazem só o prêmio e os dois valores
  acrescidos de 25p. Mova o cursor com **O/P/A/Z** (ou
  as direções do joystick 1) e confirme com **M** (ou
  fogo). Acerto vale 100 pontos mais bônus de tempo e
  de sequência; erro ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- O calculador de prêmio virou quiz de 4 cartões sobre
  o total devolvido, com níveis, cota 6/10, vidas,
  pontos e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm a aposta, as odds
  na forma a/b, o nome do cavalo, o cálculo do prêmio
  em pence e a transferência para o próximo cavalo,
  aqui como bônus de acertos seguidos.
- Apostas e odds são sorteadas de modo que o prêmio
  seja sempre um número inteiro de pence.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/horse-racing.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `horse-racing.wav` / `horse-racing.cas` | `horse-racing-basic.wav` / `horse-racing-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `horse-racing-mono.wav` / `horse-racing-mono.cas` | `horse-racing-mono-basic.wav` / `horse-racing-mono-basic.cas` |
| SG6 em blocos | `horse-racing-sg6.wav` / `horse-racing-sg6.cas` | `horse-racing-sg6-basic.wav` / `horse-racing-sg6-basic.cas` |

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
| `horse-racing` | `$30EF` |
| `horse-racing-basic` | `$32CD` |
| `horse-racing-mono` | `$3112` |
| `horse-racing-mono-basic` | `$32F0` |
| `horse-racing-sg6` | `$3293` |
| `horse-racing-sg6-basic` | `$3471` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  conta aposta/odds/prêmio/total e os 4 cartões, joga
  pelo teclado até cumprir a cota de 6 (com vida extra
  na metade), testa pausa/R/T, cota 10, Q inerte, e
  pelo joystick 1 acerta e depois erra até perder as
  vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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

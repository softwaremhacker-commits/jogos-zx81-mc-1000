# Matchsticks — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 342 da frente ZX 81 - MC 1000. Uma pilha de
fósforos sobre a mesa e um adversário que não é
infalível: tire de 1 até o máximo da partida — quem
pegar o último fósforo perde.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and
the Bear”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Matchsticks**, type-in para **ZX81** (com listagem
  também para o Spectrum), sem autor creditado no corpo
  da edição;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1982**, páginas **104–105**, na
  seção “Picking It Up”;
- o corpo da edição confere a mecânica: variação do
  jogo de *Last Year at Marienbad*, pilha de fósforos em
  número sorteado pelo programa, limite de quantos
  pegar por vez, turnos alternados com o computador,
  quem pega o último perde e o computador não é
  programado para ser infalível.

Anti-duplicado: slug `matchsticks`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Distinto
de **Matches** (memória de pares, sequência 191) e de
**Nim**/**23 Bricks**, já convertidos. Candidatos
descartados pelo corpo da edição: Tourist Trap, Catch
e Shift são ZX80 (apesar do sumário), e Xylenium Search
já foi convertido. A pasta reservada
`cogitado-fox-bear/` foi renomeada para `matchsticks/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 partidas vencidas), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- Cada partida sorteia a **pilha (16–24 fósforos)** e o
  **máximo por jogada (2–4)**, como no type-in. Os
  fósforos escolhidos ficam sublinhados na mesa.
- **O/P** (ou **A/Z**) escolhe quantos tirar, de 1 até o
  máximo — ou até o que restar na pilha — e **M** (ou
  fogo) tira. No joystick 1, as direções e o fogo fazem
  o mesmo. A linha de mensagem mostra a escolha (ex.:
  `TIRAR 2 DE 13`) e depois quanto a CPU tirou.
- **Quem pega o último fósforo perde a partida.** A CPU
  mira deixar a pilha em 1 módulo (máximo+1), mas erra
  com chance de **50/25/10%** conforme o nível — o
  original também não é infalível.
- **Tempo por vez:** 25/20/15 segundos conforme o nível;
  estourar custa uma vida. São **3 vidas**; na metade da
  cota ganha-se uma vida extra.
- **Pontos:** 5 por fósforo tirado e 200 mais 2 por
  segundo restante ao vencer a partida. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, vitórias/cota e vidas; as
  linhas de informação mostram pilha e máximo
  (`PILHA 11 MAX 4`) e o último lance de cada um com o
  tempo (`VOCE1 CPU4 T25`).

## Adaptações declaradas

- Do original vêm a pilha sorteada, o máximo por jogada,
  os turnos alternados, a derrota de quem pega o último
  e a CPU falível. As faixas 16–24 e 2–4 seguem os
  sorteios do type-in.
- Acréscimos do padrão da frente para partida solo
  curta: níveis com chance de erro e tempo por vez,
  cota de 3/5 vitórias, vidas, vida extra na metade,
  pontos e bônus.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/matchsticks.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `matchsticks.wav` / `matchsticks.cas` | `matchsticks-basic.wav` / `matchsticks-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `matchsticks-mono.wav` / `matchsticks-mono.cas` | `matchsticks-mono-basic.wav` / `matchsticks-mono-basic.cas` |
| SG6 em blocos | `matchsticks-sg6.wav` / `matchsticks-sg6.cas` | `matchsticks-sg6-basic.wav` / `matchsticks-sg6-basic.cas` |

Na CG6, parede azul, fósforos amarelos de cabeça
vermelha, mesa verde e textos amarelos/vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `matchsticks` | `$3205` |
| `matchsticks-basic` | `$33E3` |
| `matchsticks-mono` | `$31A5` |
| `matchsticks-mono-basic` | `$3383` |
| `matchsticks-sg6` | `$3245` |
| `matchsticks-sg6-basic` | `$3423` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  joga o ótimo (deixa a pilha em 1 módulo máximo+1) —
  fecha a cota de 3 vitórias pelo teclado e vence uma
  partida pelo joystick 1, além de escolha de quantos
  tirar, resposta da CPU, pausa, cota 5 e derrota por
  tempo esgotado:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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

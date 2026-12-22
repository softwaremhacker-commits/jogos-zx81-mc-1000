# LUCA — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 315 da frente ZX 81 - MC 1000. Pilha de 100
palitos de fósforo sobre a mesa: a cada mesa um máximo
é sorteado, você e o computador tiram de 1 até o
máximo por vez e quem tirar o último palito vence a
mesa. Vença a cota de mesas antes de perder as vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Olive-Tree and the Fig-Tree”** (fábula de Esopo). Não
foi localizada edição ZX81/TS1000 confirmada desse
título — só a fábula. Pela regra de troca da frente,
ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Luca**, type-in ZX81 da revista ***Sinclair
  User***, **nº 3, junho de 1982**, página **32**;
- o corpo da edição confere a seção de programas
  (pp. 31–38, todos para o ZX81): Robots (p. 31),
  Luca (p. 32), Squash e Mastermind (p. 33),
  Histogram (pp. 34–35), ZX-Iatrist (pp. 36–37) e
  Trident (p. 38) — os vizinhos já convertidos nesta
  frente confirmam a paginação. A descrição pública
  do Luca é a de uma variante do Nim para dois
  jogadores: uma pilha de 100 palitos, cada um tira
  até um máximo predeterminado por vez.

Anti-duplicado: slug `luca`, título e fonte
revista+edição+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen —
livres. O candidato ZX-Iatrist, da mesma edição, foi
descartado porque outro conversor da sequência 315
já o havia reivindicado. A pasta reservada
`cogitado-olive-fig/` foi renomeada para `luca/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 mesas), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- Você começa cada mesa. **O/P** (ou **A/Z**) ajustam
  quantos palitos tirar, de 1 até o máximo da mesa,
  sem passar do que resta da pilha; os palitos
  escolhidos piscam no fim da pilha. **M**/fogo tira.
  No joystick 1, as direções e o fogo fazem o mesmo.
- O **máximo** da mesa é sorteado entre 6, 7, 8, 10,
  11 e 12 (o 9 fica fora: 100 é múltiplo de 10 e
  quem começa perderia contra jogo perfeito). O
  computador tira logo depois de você; quem tirar o
  **último palito** vence a mesa.
- A estratégia é deixar a pilha num **múltiplo de
  máximo + 1**. O computador a conhece e a usa
  conforme o nível: fácil em 25% das vezes (com a
  dica na tela), normal em 60% e difícil sempre; nas
  outras vezes, tira ao acaso.
- Cada palito que você tira vale **2 pontos** e a
  mesa vencida vale **100**. Perder a mesa custa uma
  vida.
- **Cota:** 2 mesas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, mesas/cota e vidas; as
  linhas de informação mostram mesa e pilha
  (`MESA1 PILHA 100`), máximo e faixa da tirada
  (`MAX 8 TIRE 1-8`) e de quem é a vez com a última
  tirada do computador (`SUA VEZ CPU 0`).

## Adaptações declaradas

- A cena com os 100 palitos desenhados em 5 fileiras
  de 20 sobre a mesa, com os escolhidos piscando, foi
  desenhada para esta conversão.
- Partida solo contra o computador (o original é
  para dois jogadores), você começando cada mesa,
  máximo sorteado por mesa com o 9 excluído pela
  razão acima e a regra de quem tira o último vence
  são a leitura jogável da descrição pública.
- A habilidade do computador por nível (25/60/100%
  de uso da estratégia do múltiplo), os pontos por
  palito e por mesa, níveis, vidas, cota de 2/3 mesas
  e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/luca.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `luca.wav` / `.cas` | `luca-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `luca-mono.wav` / `.cas` | `luca-mono-basic.wav` / `.cas` |
| SG6 em blocos | `luca-sg6.wav` / `.cas` | `luca-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, palitos e textos amarelos,
cabeças vermelhas, escolhidos e mesa verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e
  IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só os palitos escolhidos, os
  retirados e as linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `luca` | `$2E09` |
| `luca-basic` | `$2FE7` |
| `luca-mono` | `$2E29` |
| `luca-mono-basic` | `$3007` |
| `luca-sg6` | `$2F03` |
| `luca-sg6-basic` | `$30E1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê pilha e máximo, joga a estratégia do
  múltiplo até cumprir a cota pelo teclado e vencer
  mesa pelo joystick 1, além de Q inerte, pausa,
  cota 3, parâmetros dos três níveis e derrota
  tirando sempre 1 contra o computador perfeito do
  difícil:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre
    branco);
  - SG6: **106/106**.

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

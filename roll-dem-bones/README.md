# Roll Dem Bones — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 432 da frente ZX 81 - MC 1000.
Dois dados giram na tela e o jogador trava
na soma alvo, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Maharajas Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas — é conto/fábula clássica.
Pela regra de troca da frente, ele foi
substituído por um título ZX81 confirmado
ainda não convertido:

- **Roll Dem Bones**, de **Martin Frobisher**,
  type-in ZX81 da coluna **Tote that barge,
  read that data** em **ZX Computing**,
  **agosto/setembro de 1982**, página **115**;
- o sumário de type-ins da revista foi
  conferido: utilitário ZX81 em BASIC; a mesma
  página traz outro programa distinto, Sea
  Raider, já convertido de outra fonte — este
  é o programa Roll Dem Bones.

Anti-duplicado: slug `roll-dem-bones`, título
e fonte revista+edição+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  somas), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra uma **soma alvo** de 4 a
  10, girando em ciclo. Os dois dados giram na
  tela, com os pontos e a soma corrente à
  mostra; **M** (ou fogo) trava os dados.
- Travar na soma alvo acerta. Travar numa soma
  vizinha (alvo mais/menos 1) é **QUASE**: não
  custa vida, mas a rodada passa e a sequência
  zera. Travar longe do alvo, ou deixar o tempo
  acabar, custa uma vida.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com somas de palpite embaralhadas;
  se o cartão escolhido for a soma alvo e o
  jogador travar nela, ganha 50 pontos extras.
- **Nível:** fácil dá 20 s por rodada e giro
  lento dos dados, normal 15 s e giro médio,
  difícil 10 s e giro rápido.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  do palpite certo. **Cota:** 6 somas (padrão)
  ou 10. São 5 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, somas/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário ZX81 de dados, da
  coluna sobre READ/DATA; virou partida solo
  curta de reflexo: travar os dados girando na
  soma alvo, com QUASE nas somas vizinhas,
  cartões de palpite, níveis, tempo, vidas,
  cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o tema e
  os dados.
- Os dados giram por uma tabela de pares que
  cobre todas as somas de 4 a 10 a cada volta,
  para o alvo sempre aparecer; as faces são
  desenhadas em pontos, sem arte copiada.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/roll-dem-bones.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `roll-dem-bones.wav` / `.cas` | `roll-dem-bones-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `roll-dem-bones-mono.wav` / `.cas` | `roll-dem-bones-mono-basic.wav` / `.cas` |
| SG6 em blocos | `roll-dem-bones-sg6.wav` / `.cas` | `roll-dem-bones-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (dados, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `roll-dem-bones` | `$3396` |
| `roll-dem-bones-basic` | `$3574` |
| `roll-dem-bones-mono` | `$33B9` |
| `roll-dem-bones-mono-basic` | `$3597` |
| `roll-dem-bones-sg6` | `$353A` |
| `roll-dem-bones-sg6-basic` | `$3718` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a soma corrente e o alvo, espera
  a soma certa e trava os dados, confere faces,
  soma e cartões distintos na faixa, move o
  cursor 2×2 nos quatro sentidos, acerta até
  fechar a cota de 6 pelo teclado e uma soma
  pelo joystick 1, além de Q inerte, pausa,
  cota 10 e derrota travando longe do alvo:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

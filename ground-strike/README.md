# Ground Strike — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 341 da frente ZX 81 - MC 1000. Pilote rente ao
terreno que rola sob o avião, solte bombas nos tanques e
depósitos em terra e teça o caminho pela artilharia
antiaérea (flak) sem bater no chão.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ass and the
Bear”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Ground Strike**, type-in **ZX81 sem expansão** (código de
  máquina), de **Philip Tyler**;
- revista ***Your Computer***, edição de **abril de 1983**,
  página **84**;
- o corpo da edição confere a mecânica: missão rente ao
  terreno para destruir alvos em terra, tecendo um caminho
  perigoso pela pesada artilharia antiaérea, no ZX-81 sem
  expansão levado ao limite.

Anti-duplicado: slug `ground-strike`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Ground Attack,
Air Strike e Substrike são outros jogos, já convertidos.
Candidatos descartados: Shoot Out (variante de Shootout, já
convertido) e Climber (já convertido). A pasta reservada
`cogitado-ass-bear/` foi renomeada para `ground-strike/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública do
corpo da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 alvos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** ajusta a posição do avião, **A/Z** a altitude e
  **M** (ou fogo) solta a bomba, que cai em diagonal para a
  frente. No joystick 1, as direções e o fogo fazem o mesmo.
  Só há uma bomba por vez.
- O terreno rola da direita para a esquerda com altura
  variável; **tanques** (100 pontos) e **depósitos** (150
  pontos) surgem sobre ele. A explosão da bomba alcança o
  alvo na mesma coluna ou **1 coluna ao lado** — antecipe a
  soltura conforme a altitude.
- **Flak** cruza o céu em direção ao avião: bater no flak,
  bater no terreno ou estourar o **tempo da surtida**
  (90/75/60 s conforme o nível) custa uma vida e começa
  surtida nova, mantendo os alvos já destruídos. O nível
  também muda a velocidade da rolagem e a frequência do flak.
- **Cota:** 8 alvos (padrão) ou 12. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, alvos/cota e vidas; a linha de
  informação mostra o tempo restante e a surtida.

## Adaptações declaradas

- Do original vêm o avião rente ao terreno, os alvos em terra
  e o flak pesado. Bomba diagonal única com explosão de raio
  1 coluna, tanques/depósitos com pontos, tempo de surtida,
  cota de 8/12 alvos, níveis, vidas e bônus são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/ground-strike.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ground-strike.wav` / `ground-strike.cas` | `ground-strike-basic.wav` / `ground-strike-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ground-strike-mono.wav` / `ground-strike-mono.cas` | `ground-strike-mono-basic.wav` / `ground-strike-mono-basic.cas` |
| SG6 em blocos | `ground-strike-sg6.wav` / `ground-strike-sg6.cas` | `ground-strike-sg6-basic.wav` / `ground-strike-sg6-basic.cas` |

Na CG6, céu azul, terreno verde, avião, nuvens e textos
amarelos, alvos e flak vermelhos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `ground-strike` | `$3817` |
| `ground-strike-basic` | `$39F5` |
| `ground-strike-mono` | `$37B4` |
| `ground-strike-mono-basic` | `$3992` |
| `ground-strike-sg6` | `$371F` |
| `ground-strike-sg6-basic` | `$38FD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade (avião, alvos, flak), mantém a altitude, desvia do
  flak e solta a bomba na antecipação certa — fecha a cota
  de 8 alvos pelo teclado, além de movimentos nas 4 direções,
  Q inerte, pausa, cota 12 e derrota mergulhando no terreno
  pelo joystick 1:
  - CG6: **80/80**;
  - RG6: **81/81** (checagem extra preto sobre branco);
  - SG6: **80/80**.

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

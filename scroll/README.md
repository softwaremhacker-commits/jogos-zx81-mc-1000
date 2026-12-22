# Scroll — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 358 da frente ZX 81 - MC 1000. As letras sobem
pela tela como num letreiro: leve o coletor à coluna certa
e apanhe a letra-alvo quando ela cruzar a linha de captura.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fish and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Scroll**, type-in **ZX81 16K**, de **O Jones**, de
  Liverpool;
- revista ***Sinclair Programs***, edição de **outubro de
  1983**, página **20**;
- o corpo da edição confere: é uma rotina curta que rola as
  letras ou símbolos contidos no PRINT da linha 2 **de baixo
  para cima** da tela.

Anti-duplicado: slug `scroll`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (no catálogo só
há Scrollvaders, outro jogo). Candidatos descartados pelo
corpo das edições: Tree Eaters e Sheep Dog (Spectrum,
*Sinclair Programs* jan/1984), Guided Missile e Gangster
(Spectrum 16K, out/1983), Security (já convertido como
Security Devices), Fire Brigade do sumário (no corpo é Fire
Escape, já convertido), Cover the Box (já convertido como
Shut the Box), Ol'Faithful (ZX80), Two's Up e Alphabet Sort
(já convertidos) e Generate (Spectrum). A pasta reservada
`cogitado-fish-dog/` foi renomeada para `scroll/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 letreiros), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- As letras sobem em **5 colunas**, de baixo para cima, como
  na rotina original. A linha de informação mostra a
  **letra-alvo** e quantos alvos faltam (`ALVO K FALTAM 8`),
  o letreiro e o prazo (`LETREIRO 1 T88`).
- **O/P** move o coletor no topo entre as colunas e **M**
  (ou fogo) apanha a letra da coluna quando ela está na
  **linha de captura** (a marca no alto da coluna). No
  joystick 1, esquerda/direita e fogo fazem o mesmo.
- Apanhar o alvo vale **50 pontos** e sorteia um alvo novo.
  Apanhar uma **letra errada**, ou deixar o **alvo passar**
  do topo, custa uma vida. Apanhar com a linha vazia só
  avisa.
- **8 alvos** fecham um letreiro (+500 mais 2 por segundo
  restante do prazo). O prazo é de **90/75/60 segundos**
  conforme o nível, que também muda a velocidade da subida;
  estourar o prazo custa uma vida e recomeça o letreiro.
- **Cota:** 2 letreiros (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, letreiros/cota e vidas.

## Adaptações declaradas

- O original é uma **rotina**, não um jogo: ela só rola o
  texto do PRINT de baixo para cima. A conversão mantém a
  subida das letras e acrescenta o jogo por cima — 5 colunas,
  coletor, letra-alvo, linha de captura, 8 alvos por
  letreiro, cota de 2/3 letreiros, prazo e velocidade por
  nível, vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/scroll.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `scroll.wav` / `scroll.cas` | `scroll-basic.wav` / `scroll-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `scroll-mono.wav` / `scroll-mono.cas` | `scroll-mono-basic.wav` / `scroll-mono-basic.cas` |
| SG6 em blocos | `scroll-sg6.wav` / `scroll-sg6.cas` | `scroll-sg6-basic.wav` / `scroll-sg6-basic.cas` |

Na CG6, fundo azul, guias das colunas verdes, alvo e coletor
vermelhos, demais letras e textos amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×8
  e as letras que mudaram de posição são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `scroll` | `$3024` |
| `scroll-basic` | `$3202` |
| `scroll-mono` | `$3022` |
| `scroll-mono-basic` | `$3200` |
| `scroll-sg6` | `$30F3` |
| `scroll-sg6-basic` | `$32D1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  alvo e as letras na tela, leva o coletor à coluna do alvo
  e apanha na linha de captura — fecha a cota de 2 letreiros
  pelo teclado e apanha um alvo pelo joystick 1, além de
  pausa, cota 3 e derrota deixando os alvos passarem:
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

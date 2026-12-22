# Random Numbers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 393 da frente ZX 81 - MC 1000. O gerador sorteia
números de 1 a 10 que caem por cinco calhas: mova a cesta,
apare só o número igual ao alvo e desvie dos errados.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dressmaker and
the Rat”**. Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto/fábula. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Random Numbers**, capítulo de **Tim Hartnell** em
  ***Making the Most of Your ZX81*** (Reston, 1981),
  páginas **3–6**;
- o corpo do livro confere a mecânica: o programa
  **NUMBER GENERATOR** imprime números de **1 a 10**
  sorteados com `INT(10*RND)+1`, enchendo a tela, como
  primeira demonstração do gerador de números aleatórios
  do ZX81.

Anti-duplicado: slug `random-numbers`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen, com espaço e tudo junto — livres
(`random-bar-chart`, `random-rectangles` e `random-walks`
são outros programas). Candidatos descartados: **Ol'
Faithful** é programa de ZX80 no corpo da *Sinclair
Programs* de julho/agosto de 1982; **Cover the Box** é o
Shut the Box já convertido; **Clearance** é Spectrum no
corpo da edição de setembro/outubro de 1982; **Echochamber**
e **Jumping Jack Rabbit** já foram convertidos como Echo
Chamber e Jumping Jackrabbit; **Strings and Ladders**
contém o Snakes and Ladders já convertido. A pasta
reservada `cogitado-dressmaker-rat/` foi renomeada para
`random-numbers/` só após confirmar que o destino não
existia; nenhum outro conversor da sequência 393
reivindicou o substituto (as irmãs reivindicaram
`simple-decision-makers`, `russian-roulette`,
`building-a-library` e `for-next`).

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do capítulo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (10 ou 16 alvos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move a cesta entre as cinco calhas (um toque, uma
  calha); no joystick 1, esquerda/direita fazem o mesmo.
  **M** (ou fogo, ou **A**/cima) troca o alvo por um novo
  sorteio, custando 10 pontos.
- Os números de **1 a 10** caem das calhas da máquina. O
  **alvo** aparece no topo (`ALVO 8 CESTA 4`). Aparar o
  número igual ao alvo vale **25 pontos** e sorteia alvo
  novo; aparar número **errado custa uma vida**; deixar o
  alvo cair no chão custa **25 pontos**; número errado no
  chão vale 2 pontos. Nunca há dois números iguais ao alvo
  em cena ao mesmo tempo.
- **Nível:** fácil queda a cada 18 quadros, surgimento a
  cada 60 e até 3 números em cena; normal 15/50 e até 4;
  difícil 11/40 e até 5.
- **Cota:** 10 alvos (padrão) ou 16. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, alvos/cota e vidas; a linha de
  informação mostra o alvo e a calha da cesta.

## Adaptações declaradas

- O original só imprime a sequência sorteada de 1 a 10 na
  tela; aqui os números caem em calhas e viram jogo de
  aparar o alvo, com cesta, troca de alvo paga, níveis,
  vidas, pontos, cota e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm o título,
  a faixa de 1 a 10 e o sorteio contínuo do gerador.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/random-numbers.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `random-numbers.wav` / `random-numbers.cas` | `random-numbers-basic.wav` / `random-numbers-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `random-numbers-mono.wav` / `random-numbers-mono.cas` | `random-numbers-mono-basic.wav` / `random-numbers-mono-basic.cas` |
| SG6 em blocos | `random-numbers-sg6.wav` / `random-numbers-sg6.cas` | `random-numbers-sg6-basic.wav` / `random-numbers-sg6-basic.cas` |

Na CG6, fundo azul, números e textos amarelos, máquina,
paredes e cesta vermelhos, chão verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com dígitos em blocos 3×3 e o
placar também em blocos.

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
| `random-numbers` | `$32C0` |
| `random-numbers-basic` | `$349E` |
| `random-numbers-mono` | `$3293` |
| `random-numbers-mono-basic` | `$3471` |
| `random-numbers-sg6` | `$33A5` |
| `random-numbers-sg6-basic` | `$3583` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  alvo, calha da cesta e números em cena, espera o errado
  cair antes de entrar na calha do alvo, apara a cota de 10
  pelo teclado e 2 alvos pelo joystick 1, além de troca de
  alvo, errado aparado custando vida, pausa, cota 16 e
  derrota aparando errados:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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

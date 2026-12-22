# Pattern-Master — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 386 da frente ZX 81 - MC 1000. O desenho que
**evolui espelhado nos quatro quadrantes** vira partida:
a caneta anda num quadrante de 14×9 e carimba os
**quatro espelhos** de uma vez. Pintar todos os
**14 pontos-guia** (um por coluna, em curvas de onda,
arco, zigue-zague ou degrau) completa o padrão; pintar
fora dos pontos é **borrão** e gasta a tinta da vez, e a
**borracha** apaga um ponto já pintado de tempos em
tempos — o desenho continua evoluindo, como no
original.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Merchant
and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título —
só o conto. Pela regra de troca da frente, ele foi
substituído por um programa ZX81/TS1000 confirmado
ainda não convertido:

- **Pattern-Master**, programa do livro
  **Getting Acquainted With Your ZX81**, de Tim Hartnell
  (Creative Computing Press, **1982**), página **22**,
  seção “Plotting and Print”;
- o corpo da edição confere a mecânica: o programa pede
  um caractere e gera um desenho em constante evolução
  carimbando esse caractere espelhado nos quatro
  quadrantes da tela, depois apaga pontos espelhados
  com espaços, e recomeça.

Anti-duplicado: slug `pattern-master`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`patternmaster` e `pattern master` — livres; `pattern-i`,
`pattern-ii`, `pattern-makers` e `universal-patterner`
são outros programas, o **Capriccio** da página 23 do
mesmo livro é outro programa (grade fina com PLOT/
UNPLOT) já convertido, e a página 22 estava livre. A
pasta reservada `cogitado-merchant-rat/` foi renomeada
para `pattern-master/` só após confirmar que o destino
não existia e que as pastas irmãs da sequência 386 não
reivindicavam o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 7 padrões), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra a moldura do desenho com os
  **pontos-guia** em vermelho (preto na RG6), os pontos
  pintados preenchidos, os borrões marcados e o cursor
  da caneta — tudo espelhado nos quatro quadrantes. A
  linha de informação mostra padrão, tempo e tinta
  (“TIN”).
- **O/P/A/Z** (ou o joystick 1) move a caneta no
  quadrante; **M** (ou fogo) **sobe e baixa a caneta**.
  Com a caneta baixa, andar pinta o rastro nos quatro
  espelhos. Ponto-guia pintado vale **10 pontos**;
  completar o padrão vale 100 mais 10 por tinta restante
  e 2 por segundo restante. Borrão gasta **1 de tinta**;
  tinta zerada ou tempo esgotado custa **uma vida** e o
  padrão recomeça. A **borracha** apaga um ponto pintado
  de tempos em tempos — é preciso repintá-lo.
- **Nível (A):** tinta 14/10/7, tempo por padrão de
  75/60/45 segundos e borracha a cada 10/7/5 segundos
  (fácil/normal/difícil).
- **Cota:** 4 padrões (padrão) ou 7. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, padrões/cota e vidas.

## Adaptações declaradas

- O original era uma demonstração sem jogador: ele só
  carimbava o caractere escolhido em posições aleatórias
  espelhadas e depois apagava pontos, em ciclo. Os
  pontos-guia em curvas, a caneta que sobe e baixa, o
  borrão que gasta tinta, a borracha periódica como
  obstáculo, o tempo por padrão, os níveis, as vidas, a
  cota de 4/7 padrões, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo
  curta. Do original vêm o carimbo espelhado nos quatro
  quadrantes e o apagar de pontos espelhados, aqui como
  a borracha.
- Na SG6 a tela vai em blocos, com desenho, pontos e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/pattern-master.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pattern-master.wav` / `pattern-master.cas` | `pattern-master-basic.wav` / `pattern-master-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pattern-master-mono.wav` / `pattern-master-mono.cas` | `pattern-master-mono-basic.wav` / `pattern-master-mono-basic.cas` |
| SG6 em blocos | `pattern-master-sg6.wav` / `pattern-master-sg6.cas` | `pattern-master-sg6-basic.wav` / `pattern-master-sg6-basic.cas` |

Na CG6, fundo azul com moldura e pontos pintados
amarelos, pontos-guia e borrões vermelhos e cursor
verde. Na RG6, tudo preto sobre fundo branco, com o
borrão só no contorno. Na SG6, a tela em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas (cursor,
  pintura, borracha) e as linhas de placar/informação
  mudadas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `pattern-master` | `$2E3C` |
| `pattern-master-basic` | `$301A` |
| `pattern-master-mono` | `$2E9E` |
| `pattern-master-mono-basic` | `$307C` |
| `pattern-master-sg6` | `$2E5E` |
| `pattern-master-sg6-basic` | `$303C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê pontos-guia, pintura, cursor e tinta da memória e
  completa os padrões — movimentos nas quatro direções,
  Q inerte no teclado, caneta alta/baixa, borrão
  gastando tinta, cota de 4 padrões pelo teclado com
  vida extra na metade, pausa, cota 7, padrão completo
  pelo joystick 1 e derrota por tinta zerada:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

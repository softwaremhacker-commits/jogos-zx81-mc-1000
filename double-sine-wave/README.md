# Double Sine Wave — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 388 da frente ZX 81 - MC 1000. A plotagem
dupla vira partida: **duas ondas senoidais espelhadas**
— seno e menos seno, cruzando no meio da tela —
aparecem em pontinhos e a sua pena precisa **traçar as
duas curvas inteiras**, deixando rastro no modo desenha
e apagando no modo apaga. Pintura fora das curvas é
**mancha** vermelha: a onda só fecha sem nenhuma
mancha, e 6 manchas — ou o tempo esgotado — custam uma
vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wheelwright
and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título —
só o conto. Pela regra de troca da frente, ele foi
substituído por um programa ZX81/TS1000 confirmado
ainda não convertido:

- **Double Sine Wave**, programa curto de **Tony Baker**
  no livro **Getting Acquainted With Your ZX81**, de Tim
  Hartnell (Creative Computing Press, **1982**), página
  **7**, na seção *Serious Applications*;
- o corpo da edição confere a mecânica: são programas
  curtos para demonstrar a capacidade de plotagem do
  ZX81 em modo SLOW, e o Double Sine Wave plota com
  `PLOT` duas ondas espelhadas, uma com o seno do
  ângulo e outra com o seno do ângulo negado.

Anti-duplicado: slug `double-sine-wave`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`doublesinewave`, `double-sine` e `sine-wave` — livres
(*Sine Curves* e *Cascading Sine Curves*, da mesma
seção do livro, são outros programas já convertidos).
A pasta reservada `cogitado-wheelwright-rat/` foi
renomeada para `double-sine-wave/` só após confirmar que
o destino não existia e que as pastas irmãs da sequência
388 reivindicavam outros títulos (*butterfly* e
*table-and-graph*).

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 7 ondas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **tela de desenho 14×9** mostra as duas curvas
  espelhadas em pontinhos, um período inteiro do seno
  ao longo das 14 colunas. A pena começa no
  **cruzamento esquerdo** das curvas, **apagando**.
  **O/P/A/Z** (ou o joystick 1) move a pena; **D** põe no
  modo **desenha**, **R** volta ao modo **apaga** e **M**
  (ou fogo) **alterna** o modo — trocar de modo não pinta
  a célula atual; o rastro é ao mover. Desenhando, a pena
  pinta cada célula em que entra; apagando, apaga cada
  célula em que entra, inclusive pintura certa.
- Célula das curvas pintada vale **10 pontos** na
  primeira vez. Pintura fora das curvas é **mancha**
  (vermelha na CG6/SG6, emoldurada com ponto na RG6).
  A onda fecha quando **as duas curvas estão pintadas e
  não sobra mancha**, valendo **100 pontos** mais o tempo
  restante. **6 manchas** ao mesmo tempo, ou o **tempo
  esgotado**, custam **uma vida**: as manchas são
  limpas, a pintura certa fica e o tempo recomeça.
- **Nível (A):** amplitude das ondas de 2/3/4 células
  (curvas de 22/26/26 células) e tempo por onda de
  120/90/60 segundos (fácil/normal/difícil). A **fase**
  das curvas gira 3 colunas a cada rodada, então o
  cruzamento muda de lugar.
- **Cota:** 4 ondas (padrão) ou 7. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, ondas/cota e vidas; a linha de
  informação mostra número e tamanho da onda
  (largura×altura), tempo, quantas células faltam e
  quantas manchas há.

## Adaptações declaradas

- O original era uma demonstração gráfica sem jogador: o
  computador plotava as duas ondas espelhadas de uma
  vez. A pena que traça as curvas, os modos
  desenha/apaga, as manchas com limite de 6, o tempo por
  onda, os níveis de amplitude, a fase que gira a cada
  rodada, as vidas, a cota de 4/7 ondas, os pontos e os
  bônus são acréscimos do padrão da frente para partida
  solo curta. Do original vêm as duas ondas espelhadas
  plotadas em seno, aqui em curvas de células na tela
  14×9, com um período inteiro por tela.
- Na SG6 a tela vai em blocos (pontinho = curva, bloco
  amarelo = pintado, vermelho = mancha, moldura azul =
  pena) e o placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/double-sine-wave.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `double-sine-wave.wav` / `double-sine-wave.cas` | `double-sine-wave-basic.wav` / `double-sine-wave-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `double-sine-wave-mono.wav` / `double-sine-wave-mono.cas` | `double-sine-wave-mono-basic.wav` / `double-sine-wave-mono-basic.cas` |
| SG6 em blocos | `double-sine-wave-sg6.wav` / `double-sine-wave-sg6.cas` | `double-sine-wave-sg6-basic.wav` / `double-sine-wave-sg6-basic.cas` |

Na CG6, tela azul com curvas em pontinhos amarelos,
pintura amarela, mancha vermelha e pena emoldurada de
vermelho. Na RG6, pontinhos e pintura pretos sobre fundo
branco, mancha emoldurada com ponto. Na SG6, a tela em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da tela
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `double-sine-wave` | `$3053` |
| `double-sine-wave-basic` | `$3231` |
| `double-sine-wave-mono` | `$315E` |
| `double-sine-wave-mono-basic` | `$333C` |
| `double-sine-wave-sg6` | `$3118` |
| `double-sine-wave-sg6-basic` | `$32F6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  curvas, pintura e pena da memória e traça as ondas
  célula a célula alternando desenha/apaga — mancha
  proposital fora das curvas com D e limpeza com R,
  cota de 4 ondas pelo teclado com vida extra na
  metade, pausa, cota 7, onda pelo joystick 1 e derrota
  por manchas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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

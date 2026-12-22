# Chords — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 319 da frente ZX 81 - MC 1000. O jogo pede um
acorde — “DO MAIOR”, “RE MENOR” — e você marca as três
notas dele no teclado de piano, ouvindo cada nota, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Snake and the
File”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Chords**, de **Paul Hopgood**, type-in para o **ZX81**
  de 16K em ***Sinclair Programs***, **julho/agosto de
  1982, p. 18**. O corpo da edição foi conferido: entrando
  o nome do acorde, as notas que o compõem aparecem num
  teclado de piano no alto da tela, com código para os
  elementos do acorde (nota, maior/menor, diminuto); o
  programa pede a expansão de 16K.

Anti-duplicado: slug `chords`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. **Chord Master** (acordes de violão, outra
fonte) já convertido é outro título. A pasta reservada
`cogitado-snake-file/` foi renomeada para `chords/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
jogo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acordes), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **acorde pedido** aparece no topo, com a raiz de DO a
  SOL sustenido; a marquinha verde sobre o piano indica a
  tecla da raiz. O piano tem **17 teclas**, de DO ao MI da
  oitava seguinte, brancas e pretas.
- **O/P** andam com o cursor pelas teclas (cada tecla toca
  a sua nota no AY), **M** (ou fogo) **marca/desmarca** a
  nota, **A** (ou cima, ou ENTER) **confirma** o acorde e
  **Z** (ou baixo) **limpa** as marcas.
- Confirmar errado diz **quantas notas estão certas** e
  gasta uma tentativa: são **3 tentativas** por acorde
  (2 no difícil). Sem tentativa, ou com o **tempo
  esgotado**, o acorde certo é revelado no piano e
  perde-se uma vida.
- **Nível fácil:** só maior/menor em raízes naturais
  (DO, RE, MI, FA, SOL), 45 s e a **fórmula** do acorde
  na tela (1 3 5, 1 3- 5). **Normal:** entram diminuto e
  raízes sustenidas, 35 s, sem fórmula. **Difícil:**
  entram também aumentado e sus4, 25 s e 2 tentativas.
- Acorde certo vale **100 + 25 por nível + 20 por
  tentativa restante + segundos restantes**.
- **Cota:** 6 acordes (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- Do original vêm a ideia de ajuda ao estudo de acordes, o
  teclado de piano na tela mostrando as notas do acorde e
  os tipos maior, menor e diminuto com código próprio.
- Recriação declarada desta conversão, no padrão da frente:
  o sentido do jogo foi invertido para virar desafio — o
  programa pede o acorde e o jogador marca as notas, em
  vez de digitar o nome e ver a resposta; piano de 17
  teclas com som de cada nota, raízes de DO a SOL
  sustenido, tipos aumentado/sus4 no difícil, fórmula no
  fácil, tentativas com contagem de notas certas,
  revelação do acorde ao perder, tempo por acorde, pontos,
  vidas e cota 6/10.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente; sustenido vai abreviado (“DOSUST”, “SOLSUST”).

## Versões e fitas

O mesmo fonte C (`src/chords.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `chords.wav` / `chords.cas` | `chords-basic.wav` / `chords-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `chords-mono.wav` / `chords-mono.cas` | `chords-mono-basic.wav` / `chords-mono-basic.cas` |
| SG6 em blocos | `chords-sg6.wav` / `chords-sg6.cas` | `chords-sg6-basic.wav` / `chords-sg6-basic.cas` |

Na CG6, fundo azul, teclas brancas amarelas, pretas
vermelhas e notas marcadas verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `chords` | `$3532` |
| `chords-basic` | `$3710` |
| `chords-mono` | `$3514` |
| `chords-mono-basic` | `$36F2` |
| `chords-sg6` | `$34CE` |
| `chords-sg6-basic` | `$36AC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  raiz e tipo do acorde pedido, marca e apaga nota, erra
  de propósito gastando tentativa, resolve os 6 acordes da
  cota pelo teclado, deixa o tempo esgotar, além de pausa,
  cota 10, nível difícil, acorde pelo joystick 1 e derrota
  por erros:
  - CG6: **103/103**;
  - RG6: **104/104** (checagem extra preto sobre branco);
  - SG6: **103/103**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

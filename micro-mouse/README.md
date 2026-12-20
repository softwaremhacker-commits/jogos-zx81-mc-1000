# Micro-Mouse — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 298 da frente ZX 81 - MC 1000. O rato parte de
perto do canto superior esquerdo, dentro da moldura cheia de
obstáculos sorteados, e você o guia até a toca no canto
inferior direito — contando os movimentos, como no original.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bees and the
Shepherd”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Micro-Mouse**, de **Tim Hartnell**, listagem para
  **ZX81 16K** em ***Getting Acquainted With Your ZX81***
  (Creative Computing Press, **1982**), **pp. 64–65**;
- a descrição do livro confere a mecânica: um “rato” parte de
  uma posição perto do canto superior esquerdo da tela,
  mirando o canto inferior direito; há uma moldura sólida na
  tela e vários obstáculos colocados ao acaso dentro dela;
  quando o rato finalmente chega ao fim, o número de
  movimentos que ele levou é mostrado; os obstáculos mudam de
  posição e ele começa de novo.

Anti-duplicado: slug `micro-mouse`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. **Micro Mouse Goes De-bugging** (MC Lothlorien), já
convertido, é outro título e outra mecânica, assim como
**Micro Bowls**. A pasta reservada
`the-bees-and-the-shepherd/` foi renomeada para
`micro-mouse/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do livro, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 travessias), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Guie o **rato** do canto superior esquerdo até a **toca**
  no canto inferior direito, desviando dos **obstáculos**
  sorteados dentro da moldura. **O/P** e **A/Z** movem (no
  joystick 1, as direções fazem o mesmo) e as **pegadas**
  marcam o caminho já feito. Os **movimentos** da travessia
  são contados e mostrados no placar (`TEMPO 42 MOV 11`).
- **M** (ou fogo) **fareja**: diz para que lado fica a toca
  (“TOCA A LESTE” / “TOCA AO SUL”) e, se o gato estiver
  encostado, assusta o gato por alguns passos dele.
- **Nível fácil:** 16 obstáculos, 45 s por travessia, gato
  anda a cada 7 movimentos do rato. **Normal:** 24
  obstáculos, 40 s, gato a cada 6. **Difícil:** 32
  obstáculos, 35 s, gato a cada 5.
- Cada travessia tem **3 queijos** (+25 pontos cada) e
  **2 ratoeiras** (pisar custa uma vida). O **gato** persegue
  o rato um passo de cada vez; se pegar, custa uma vida.
  Deixar o tempo acabar também custa uma vida.
- Chegar à toca vale **80 + segundos restantes + 25 por
  queijo da travessia**, com desconto de 1 ponto a cada
  2 movimentos acima de 40 (mínimo de 30).
- **Cota:** 4 travessias (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- Obstáculo sorteado só fica se a toca continuar alcançável
  (conferência por busca em largura a cada sorteio), e
  queijos, ratoeiras e o gato só nascem em células
  alcançáveis — toda travessia tem solução.

## Adaptações declaradas

- No original o rato anda **sozinho**, como demonstração do
  ZX81, e o jogador só assiste; aqui o jogador guia o rato —
  é a adaptação central, declarada. Do original vêm a
  moldura, os obstáculos aleatórios dentro dela, a partida
  perto do canto superior esquerdo, a meta no canto inferior
  direito, a contagem de movimentos e os obstáculos mudando
  a cada travessia.
- Queijos, ratoeiras, gato perseguidor, farejo, relógio por
  travessia, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente. O gato anda por movimentos do rato (não
  pelo relógio), para a perseguição acompanhar o ritmo do
  jogador.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/micro-mouse.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `micro-mouse.wav` / `micro-mouse.cas` | `micro-mouse-basic.wav` / `micro-mouse-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `micro-mouse-mono.wav` / `micro-mouse-mono.cas` | `micro-mouse-mono-basic.wav` / `micro-mouse-mono-basic.cas` |
| SG6 em blocos | `micro-mouse-sg6.wav` / `micro-mouse-sg6.cas` | `micro-mouse-sg6-basic.wav` / `micro-mouse-sg6-basic.cas` |

Na CG6, campo azul, moldura, queijos e rato amarelos,
obstáculos e pegadas verdes, gato, ratoeiras e toca
vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto —
moldura, obstáculos e pegadas verdes (a cor na SG6 é por
bloco de 2×3 elementos, e cores iguais evitam vazamento
entre células vizinhas), queijos amarelos, rato e ratoeiras
vermelhos, gato e toca azuis, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células do rato e do gato
  (antes/depois) são redesenhadas a cada quadro; a cena
  20×10 inteira só é desenhada na entrada da travessia.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `micro-mouse` | `$3D08` |
| `micro-mouse-basic` | `$3EE6` |
| `micro-mouse-mono` | `$3CBB` |
| `micro-mouse-mono-basic` | `$3E99` |
| `micro-mouse-sg6` | `$3A49` |
| `micro-mouse-sg6-basic` | `$3C27` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e navega por busca em largura (desviando de
  obstáculos, ratoeiras e do gato): fareja, come queijo,
  fecha a cota de 4 travessias pelo teclado, deixa o tempo
  esgotar, além de pausa, cota 6, nível difícil (32
  obstáculos conferidos na grade), travessia pelo joystick 1
  e derrota pisando nas ratoeiras:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.

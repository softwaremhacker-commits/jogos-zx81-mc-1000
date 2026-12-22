# Digger — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 358 da frente ZX 81 - MC 1000. Você é o X que foge
do quadrado xadrez: cave um buraco, saia dele e atraia o
perseguidor para a cova — mas só o buraco mais recente mata.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dolphin and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Digger**, de **Scott Ford**, type-in **ZX81 1K** da seção
  **1K Corral** da ***ZX Computing***, **junho/julho de 1984**,
  **p. 39** (publicado junto com Catch, sob o título “Catch
  and Digger”);
- o corpo da edição foi conferido: a seção é de programas 1K
  para o ZX81, e a descrição diz que você (o X invertido)
  tenta escapar do quadrado xadrez que o persegue; apertando
  **0** você cava um buraco para atrair o perseguidor; pode
  cavar mais de um, mas **só o mais recente é fatal** para o
  inimigo; e não adianta se esconder na cova — ser pego
  dentro dela também perde.

Anti-duplicado: slug `digger`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem hífen
— livres. **Gravedigger** (Usborne) e **Digger Dan** (Ocean,
Spectrum) são outros títulos, de outras fontes e mecânicas.
A pasta reservada `cogitado-dolphin-dog/` foi renomeada para
`digger/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 armadilhas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada **caça** põe você de um lado da arena 20×10 e o
  **perseguidor xadrez** do outro, na mesma fileira central
  (os lados trocam a cada caça). **O/P** e **A/Z** movem o X
  pela terra, abrindo túnel; **M** (ou fogo) **cava um
  buraco** na sua casa. No joystick 1, as direções e o fogo
  fazem o mesmo.
- **Só o buraco mais recente é fatal** (ele pisca); os
  antigos ficam inertes e o perseguidor cruza por cima deles
  sem cair. Cave, saia da cova e fique **além do buraco
  fatal, na mesma linha ou coluna**, para atrair o
  perseguidor para dentro dele.
- Se o perseguidor alcançar você, perde uma vida — e se ele
  chegar junto com você **dentro da própria cova fatal**,
  também perde (“PEGO NA COVA!”), como no original.
- **Pedras** bloqueiam você e o perseguidor (a fileira
  central fica livre para a isca funcionar); **gemas**
  enterradas valem **25** pontos ao passar por cima.
- **Nível fácil:** 4 pedras, 20 s por caça. **Normal:** 8
  pedras, 16 s. **Difícil:** 12 pedras, 13 s. O perseguidor
  acelera a cada armadilha fechada, em todos os níveis.
- Armadilha vale **100 + 25 por nível + segundos restantes**;
  deixar o tempo acabar custa uma vida.
- **Cota:** 6 armadilhas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, armadilhas/cota e vidas, a caça e
  o tempo, e gemas e buracos da caça.

## Adaptações declaradas

- Do original vêm o X fugindo do quadrado xadrez, cavar
  buracos para atrair o perseguidor, só o buraco mais
  recente ser fatal e perder ao ser pego dentro da própria
  cova. Cavar passou da tecla **0** do ZX81 para **M/fogo**,
  no padrão de controles da frente.
- Arena de terra/túnel 20×10, pedras, gemas, tempo por caça,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente; o perseguidor anda sempre reduzindo a distância
  (e contorna pedra pelo outro eixo), em vez do avanço
  probabilístico do BASIC 1K.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/digger.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `digger.wav` / `digger.cas` | `digger-basic.wav` / `digger-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `digger-mono.wav` / `digger-mono.cas` | `digger-mono-basic.wav` / `digger-mono-basic.cas` |
| SG6 em blocos | `digger-sg6.wav` / `digger-sg6.cas` | `digger-sg6-basic.wav` / `digger-sg6-basic.cas` |

Na CG6, terra verde com pontos vermelhos, túnel azul, jogador
e gemas amarelos, perseguidor xadrez vermelho/amarelo e
buraco fatal piscando vermelho/amarelo. Na RG6, os mesmos
elementos pretos sobre fundo branco, diferenciados pela
forma. Na SG6, arena em blocos alinhados ao byte SG6 (terra
verde, pedras azuis, gemas e buracos amarelos, perseguidor
vermelho) sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da arena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `digger` | `$39C8` |
| `digger-basic` | `$3BA6` |
| `digger-mono` | `$3BD5` |
| `digger-mono-basic` | `$3DB3` |
| `digger-sg6` | `$367E` |
| `digger-sg6-basic` | `$385C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que cava
  buraco velho e fatal e confere que o velho é inerte e o
  último mata, fecha a cota de 6 armadilhas pelo teclado,
  foge até o tempo esgotar, além de pausa, cota 10, nível
  difícil e derrota pelo joystick 1:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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

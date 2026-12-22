# Escape from Omicron — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 354 da frente ZX 81 - MC 1000. Náufrago no
planeta rochoso Omicron, atravesse a planície de rochas
até a nave de resgate no canto oposto, fugindo do monstro
Crag que persegue você passo a passo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Mule and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Escape from Omicron**, type-in **ZX81** de
  **Sean Morley**;
- revista ***ZX Computing***, edição de
  **junho/julho de 1984**, página **78**;
- o corpo da edição confere a mecânica: “escape or die in
  this exciting ZX81 game” — o jogador está encalhado no
  planeta rochoso Omicron, uma nave de resgate foi enviada
  e é preciso atravessar a planície de rochas para
  alcançá-la, fugindo do Crag (“YOU WERE EATEN BY THE
  CRAG”), com níveis de dificuldade e teclas de seta. Não
  confundir com o jogo comercial de Spectrum de mesmo
  título, de outro autor.

Anti-duplicado: slug `escape-from-omicron`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: 3-Dimensional Cubes (já convertido como
Three-Dimensional Cubes), Elephant's Graveyard (já
convertido como Elephants Graveyard), Biorhythm
Calculator/Biorhythms (já convertido) e Cheque Book
Balancer (mesma família do Checkbook Balance/Bank
Statement já convertidos). A pasta reservada
`cogitado-mule-dog/` foi renomeada para
`escape-from-omicron/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 fugas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** anda pela planície 20×10 (ou as direções do
  joystick 1). Você parte do canto inferior esquerdo e a
  **nave** espera no canto superior direito; as **rochas**
  bloqueiam o caminho (sempre há uma rota livre).
- O **Crag** parte do canto inferior direito e persegue
  você pelo eixo de maior distância, desviando das rochas
  — e **esmagando** a rocha quando fica encurralado. Se
  ele alcançar você, custa uma vida.
- **M** (ou fogo) dispara um **sinalizador** que cega o
  Crag por 2 segundos (+25 pontos); são 3 por fuga.
- O **oxigênio** drena sem parar; os 5 **cristais** da
  planície valem 50 pontos e +5 segundos de oxigênio.
  Cada passo vale 2 pontos e alcançar a nave vale
  **300 mais 5 por segundo de oxigênio restante**.
- **Nível (A):** fácil 18 rochas, Crag a cada 22 quadros
  e 90 s de oxigênio; normal 26 rochas, 17 quadros e
  75 s; difícil 34 rochas, 13 quadros e 60 s.
- **Cota:** 3 fugas (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; as linhas
  de informação mostram oxigênio e distância do Crag
  (`O2 87 CRAG 20`) e sinalizadores/cristais
  (`SINAL 2 CRIST 0`).

## Adaptações declaradas

- A planície virou grade 20×10 com rochas sorteadas por
  nível e caminho garantido até a nave; o Crag persegue
  pelo eixo maior, desvia e esmaga rochas quando
  encurralado.
- Sinalizadores que cegam o Crag, cristais com oxigênio
  extra, oxigênio drenando, cota de 3/5 fugas, níveis,
  vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm o
  náufrago em Omicron, a nave de resgate, a planície de
  rochas, o Crag que come o jogador e os níveis de
  dificuldade.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/escape-from-omicron.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `escape-from-omicron.wav` / `escape-from-omicron.cas` | `escape-from-omicron-basic.wav` / `escape-from-omicron-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `escape-from-omicron-mono.wav` / `escape-from-omicron-mono.cas` | `escape-from-omicron-mono-basic.wav` / `escape-from-omicron-mono-basic.cas` |
| SG6 em blocos | `escape-from-omicron-sg6.wav` / `escape-from-omicron-sg6.cas` | `escape-from-omicron-sg6-basic.wav` / `escape-from-omicron-sg6-basic.cas` |

Na CG6, planície azul, rochas e Crag vermelhos, astronauta,
cristais e textos amarelos, nave e solo verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `escape-from-omicron` | `$3813` |
| `escape-from-omicron-basic` | `$39F1` |
| `escape-from-omicron-mono` | `$37B1` |
| `escape-from-omicron-mono-basic` | `$398F` |
| `escape-from-omicron-sg6` | `$3725` |
| `escape-from-omicron-sg6-basic` | `$3903` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  acha o caminho até a nave por busca em largura lendo a
  grade, dispara sinalizador quando o Crag chega perto —
  fecha a cota de 3 fugas pelo teclado e uma fuga pelo
  joystick 1, além de sinalizador, Q inerte, pausa, cota
  5 e derrota deixando o Crag alcançar o jogador:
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

# Cubemaster — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 313 da frente ZX 81 - MC 1000. O cubo de Rubik
vem embaralhado na planificação: gire as faces até cada
face ficar de uma cor só, dentro do orçamento de giros e
do relógio, e resolva a cota de cubos antes de perder as
vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man Bitten
by a Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula (o
mesmo cogitado já gerou a troca Lace Maker na sequência
264). Pela regra de troca da frente, ele foi substituído
por um programa ZX81 confirmado ainda não convertido:

- **Cubemaster**, de **Simon Lane**, programa para o
  ZX81 publicado na revista ***Your Computer***, edição
  de **fevereiro de 1982** (vol. 2, nº 2), páginas
  **16–17**, com a listagem a seguir;
- o corpo da edição confere a mecânica: o programa
  resolve o cubo de Rubik em três etapas (face de cima,
  camada do meio e face de baixo), sempre com a face
  **vermelha em cima** e a **laranja embaixo**, a frente
  azul, as cores numeradas de **1 a 6** (1 vermelho,
  2 azul, 3 branco, 4 verde, 5 amarelo, 6 laranja),
  giros de 90 graus nos dois sentidos e a tela mostrando
  o estado do cubo enquanto o programa dita os giros.

Anti-duplicado: slug `cubemaster`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo a
variante com hífen — livres. Candidatos descartados por
já convertidos: Flip, Etch-a-Sketch, Sea Raider e os
demais títulos de *70 Games for the Timex/Sinclair 1000
and 1500*, os da Usborne (*Computer Battlegames* e
*Computer Spacegames*) e Checkmate, Bomb Run e Dog Race
das revistas. A pasta reservada
`the-man-bitten-by-a-dog/` foi renomeada para
`cubemaster/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 cubos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O cubo aparece **planificado**: cima, esquerda, frente,
  direita, trás e baixo, cada casa com o **número da
  cor** (1 a 6, como na fonte). A face escolhida tem
  moldura piscando e o nome embaixo (`FACE FRENTE`).
- **O/P** escolhe a face, **A** gira a face no sentido
  anti-horário, **Z** no horário e **M** desfaz o último
  giro (devolvendo o giro ao orçamento). No joystick 1,
  esquerda/direita escolhem, cima/baixo giram e o fogo
  desfaz.
- **Nível (A):** fácil embaralha com **3 giros**,
  orçamento de **12 giros** e **240 s**; normal, **5**
  giros, orçamento **20** e **180 s**; difícil, **8**
  giros, orçamento **32** e **120 s**. Estourar o
  orçamento ou o tempo custa uma vida.
- Resolver vale **100 pontos mais 5 por giro restante e
  metade dos segundos que sobram**.
- **Cota:** 2 cubos (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cubos/cota e vidas; a linha de
  informação mostra cubo, giros/orçamento e tempo
  (`C1 0/12 T240`).

## Adaptações declaradas

- Em vez de o programa ditar a solução de um cubo físico
  digitado pelo usuário, como no original, o cubo vem
  **embaralhado pelo programa** e o jogador gira as
  faces na tela até resolver — adaptação de jogo para
  partida solo curta.
- Do original vêm o cubo 3×3, os centros fixos (cima
  vermelha, frente azul, baixo laranja), as cores
  numeradas de 1 a 6 em cada casa, os giros de 90 graus
  nos dois sentidos e o estado do cubo desenhado na
  tela, aqui em planificação.
- Embaralhamento por nível, orçamento de giros, relógio,
  desfazer, vidas, cota de 2/3 cubos, pontos e bônus são
  acréscimos do padrão da frente.
- Na CG6 as seis cores do cubo usam as quatro cores do
  modo (branco e amarelo dividem o amarelo; vermelho e
  laranja dividem o vermelho) e o número em cada casa é
  quem identifica a cor, como na fonte. Na SG6, um ponto
  central distingue o 5 do 3 e o 6 do 1.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/cubemaster.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cubemaster.wav` / `cubemaster.cas` | `cubemaster-basic.wav` / `cubemaster-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cubemaster-mono.wav` / `cubemaster-mono.cas` | `cubemaster-mono-basic.wav` / `cubemaster-mono-basic.cas` |
| SG6 em blocos | `cubemaster-sg6.wav` / `cubemaster-sg6.cas` | `cubemaster-sg6-basic.wav` / `cubemaster-sg6-basic.cas` |

Na CG6, fundo azul e casas nas cores do modo com o
número da cor. Na RG6, casas pretas e brancas alternadas
pelo número, também numeradas, sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: a cada giro, só as casas que
  mudam de cor são redesenhadas, além da moldura da face
  escolhida e das linhas alteradas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cubemaster` | `$3AD6` |
| `cubemaster-basic` | `$3CB4` |
| `cubemaster-mono` | `$3AF6` |
| `cubemaster-mono-basic` | `$3CD4` |
| `cubemaster-sg6` | `$3BEC` |
| `cubemaster-sg6-basic` | `$3DCA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê os giros do embaralhamento e resolve invertendo-os
  pelo teclado e pelo joystick 1, além de escolha de face
  O/P, giro e desfazer conferidos na planificação, Q
  inerte, pausa, cota 3, orçamentos e profundidades dos
  três níveis e derrota estourando o orçamento em três
  cubos:
  - CG6: **111/111**;
  - RG6: **112/112** (checagem extra preto sobre branco);
  - SG6: **111/111**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

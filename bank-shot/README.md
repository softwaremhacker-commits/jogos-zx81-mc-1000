# Bank Shot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 582 da frente ZX 81 - MC 1000.
A bola de bilhar cai em diagonal, tabela nas
paredes da mesa e entra numa de cinco caçapas
numeradas. O jogador dá um único palpite por
bola, antes que ela chegue.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Nasellemen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da
frente, ele foi substituído por um título
ZX81/TS1000 confirmado ainda não convertido:

- **Bank Shot**, programa ZX81/TS1000 de 2K da
  revista-cassete **Synchro-Sette** (S & S
  Company, revista de assinatura para Sinclair
  ZX81/TS1000), edição de **junho/julho de
  1983**, seção *This Month's Programs* (a
  partir da p. 2 da edição), entre os programas
  2K da fita (Bank Shot, Deposit Multiplier,
  Math-Helper e Number Master);
- a descrição pública da edição diz: a bola
  aparece do topo, move-se em ângulo para a
  esquerda, bate na parede e tabela para a
  direita rumo a uma das 5 caçapas; apertar a
  tecla correspondente (1 a 5) a tempo soma
  100 pontos; tecla errada ou nenhuma faz o
  número da caçapa desaparecer, e com quatro
  números sumidos o jogo acaba.

Anti-duplicado: título, slug `bank-shot`,
variantes com e sem hífen, com espaço e tudo
junto, e fonte+edição+seção foram conferidos
nos três catálogos da frente
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas
as pastas `sequencia-*/` — livres. A pasta
reservada `cogitado-nasellemen-apprentice-rat/`
foi renomeada para `bank-shot/` ao decidir o
substituto, como reserva imediata.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/
  normal/difícil — muda a velocidade da bola),
  **B** alterna a cota (8 ou 12 acertos), **H**
  abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem misturar
  teclado e joystick na mesma partida.
- A bola surge no topo da mesa, cai em diagonal
  e tabela nas paredes laterais até uma das
  **5 caçapas** numeradas embaixo.
- Um palpite por bola: no teclado, teclas
  **1 a 5** direto, ou **O/P** move o marcador
  e **M** confirma; no joystick 1, esquerda/
  direita move o marcador e o fogo confirma.
  **Q** é inerte no teclado (é o “baixo” do
  joystick 1).
- Acerto vale **100 pontos**. Erro — ou nenhum
  palpite até a bola chegar — apaga a caçapa
  alvo e custa uma vida; são **4 vidas** (como
  no original, quatro caçapas sumidas encerram
  o jogo).
- Na metade da cota, **vida extra** e uma
  caçapa apagada é restaurada. Cumprir a cota
  paga bônus de **300 + 100 por vida** restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título.

Textos em pt-BR sem acentos. Crédito apenas
“Preparado por Marcelo Coelho Silva.”

## Adaptações declaradas

- O original é um programa 2K de reflexo sem
  cota nem níveis: nível (A), cota 8/12 (B),
  vida extra na metade, bônus 300 + 100/vida,
  pausa e ajuda seguem o padrão da frente.
- As 4 vidas formalizam a regra original dos
  quatro números de caçapa desaparecidos; o
  erro apaga a caçapa alvo (se ela já tiver
  sumido, apaga a primeira restante).
- Além das teclas 1 a 5 do original, o marcador
  O/P + M e o joystick 1 seguem o padrão de
  controle da frente.
- A trajetória é uma grade 28×22 com tabelas
  nas paredes; a caçapa final é sorteada e a
  largada é escolhida para a bola terminar
  nela — o palpite é de leitura da trajetória.

## Versões e arquivos

Mesmo fonte C (`src/bank-shot.c`), três
versões, cada uma com fita principal
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, `.bin` e `.map`.

- **CG6 colorida**: `bank-shot` +
  `bank-shot-basic`.
- **RG6 fiel preto sobre branco** (`-DMONO`):
  `bank-shot-mono` + `bank-shot-mono-basic`.
- **SG6 em blocos, placar em blocos**
  (`-DSG6`): `bank-shot-sg6` +
  `bank-shot-sg6-basic`.

Modo de jogo com IRQ própria, matriz de
teclado direta via AY-3-8910 com registrador 7
reescrito a cada varredura e desenho
incremental (só a bola, o marcador e o HUD
mudam por quadro). `./build.sh` recompila os
seis builds e confere `BSS_END < $4000`.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os três de título
`preview-title*.png`, conferidos visualmente.

## Testes

Smoke sem pokes em `tests/smoke_z80.py`
(python do venv com `z80` + `pillow`), verde
nas três versões — CG6 92/92, RG6 93/93
(checagem extra preto sobre branco) e SG6
92/92 — cobrindo título, nível, cota, ajuda,
Q inerte, marcador, acerto por tecla numérica,
sem-palpite, metade da cota com vida extra,
bônus, pausa/R/T, cota 12, joystick 1,
derrota e `BSS_END < $4000`.

`BSS_END` dos seis builds: CG6 `$2B1D`,
CG6 BASIC `$2CFB`, RG6 `$2B42`, RG6 BASIC
`$2D20`, SG6 `$2CA1`, SG6 BASIC `$2E7F` —
todos abaixo de `$4000`.

Pasta final com exatamente 40 itens, sem
`__pycache__`.

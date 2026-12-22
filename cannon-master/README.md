# Cannon Master — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 585 da frente ZX 81 - MC 1000.
No topo de uma torre de batalha bem armada,
o jogador aguarda o ataque inimigo: naves
descem por cinco pistas rumo à torre e o
canhão precisa abatê-las antes que cheguem.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Ukiahmen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **Cannon Master**, type-in ZX81 da revista
  **Computer & Video Games**, número **20**,
  **junho de 1983**, **páginas 64–65**;
- o sumário da edição descreve: no alto de
  uma torre de batalha fortemente armada,
  aguardar o ataque inimigo — ação cósmica
  para o ZX81. O índice de type-ins da revista
  confirma título, edição, páginas e máquina
  (ZX81).

Anti-duplicado: título, slug `cannon-master`,
variantes com e sem hífen, com espaço e tudo
junto, e fonte+edição+páginas foram conferidos
nos três catálogos da frente
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas
as pastas `sequencia-*/` — livres. A pasta
reservada `cogitado-ukiahmen-apprentice-rat/`
foi renomeada para `cannon-master/` ao decidir
o substituto, como reserva imediata, e as
pastas das sequências 585 e 586 foram
reconferidas antes de finalizar, sem slug
igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública do sumário, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/
  normal/difícil — muda a velocidade da
  descida), **B** alterna a cota (8 ou 12
  naves abatidas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar teclado e
  joystick na mesma partida.
- Cada nave desce por uma das **5 pistas**
  numeradas rumo à torre, na base da tela.
- Mirar: **O/P** move a mira entre as pistas
  ou as teclas **1 a 5** miram direto; **M**
  atira. No joystick 1, esquerda/direita move
  a mira e o fogo atira. **Q** é inerte no
  teclado (é o “baixo” do joystick 1).
- Acerto na pista da nave vale **100 pontos**.
  Tiro na pista errada trava o canhão por um
  instante. Nave que alcança a torre custa
  **1 vida**; são **4 vidas**.
- Na metade da cota, **vida extra**. Cumprir
  a cota paga bônus de **300 + 100 por vida**
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título.

Textos em pt-BR sem acentos. Crédito apenas
“Preparado por Marcelo Coelho Silva.”

## Adaptações declaradas

- Da descrição pública constam a torre de
  batalha, o ataque inimigo e a ação cósmica;
  as 5 pistas de descida, a mira por pista, o
  tiro com trava no erro e as 4 vidas são a
  recriação desta conversão.
- Nível (A), cota 8/12 (B), vida extra na
  metade, bônus 300 + 100/vida, pausa e ajuda
  seguem o padrão da frente.
- O marcador de mira numerado e o joystick 1
  seguem o padrão de controle da frente.

## Versões e arquivos

Mesmo fonte C (`src/cannon-master.c`), três
versões, cada uma com fita principal
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, `.bin` e `.map`.

| Versão | TLOAD (gaming) | BASIC (LOAD+RUN) |
|---|---|---|
| CG6 colorida | `cannon-master.wav` / `.cas` | `cannon-master-basic.wav` / `.cas` |
| RG6 fiel preto sobre branco (`-DMONO`) | `cannon-master-mono.wav` / `.cas` | `cannon-master-mono-basic.wav` / `.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `cannon-master-sg6.wav` / `.cas` | `cannon-master-sg6-basic.wav` / `.cas` |

Na CG6, céu azul, campo verde, pistas e torre
amarelos, nave e mira vermelhas. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto,
com o placar também em blocos.

Modo de jogo com IRQ própria, matriz de
teclado direta via AY-3-8910 com registrador 7
reescrito a cada varredura e desenho
incremental (só a nave, a mira, o feixe e o HUD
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
Q inerte, mira O/P e por tecla numérica,
acerto, metade da cota com vida extra, bônus,
nave alcançando a torre, pausa/R/T, cota 12,
joystick 1, derrota e `BSS_END < $4000`.

`BSS_END` dos seis builds: CG6 `$2AC2`,
CG6 BASIC `$2CA0`, RG6 `$2AE4`, RG6 BASIC
`$2CC2`, SG6 `$2BF6`, SG6 BASIC `$2DD4` —
todos abaixo de `$4000`.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização
  em hardware real ou no MAME4droid.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar
  vai em blocos. O EMU1000 não renderiza SG6;
  para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa
  opção.

Pasta final com exatamente 40 itens, sem
`__pycache__`.

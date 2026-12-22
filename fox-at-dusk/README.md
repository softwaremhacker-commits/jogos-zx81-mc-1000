# Fox at Dusk — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 588 da frente ZX 81 - MC 1000.
Ao entardecer, a raposa Reynard ronda o
campo e espia de uma das 9 moitas antes de
se esconder. O mestre da caçada precisa
armar a armadilha na moita certa antes que
a noite feche.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Monmouthmen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **Fox at Dusk**, type-in ZX81 da revista
  **Computer & Video Games**, número **11**,
  **setembro de 1982**, **páginas 40–41**;
- o sumário da edição descreve: a raposa
  Reynard está à espreita no seu ZX81 e você,
  mestre da caçada ZX, deve prender o bandido
  de cauda peluda. O índice de type-ins da
  revista confirma título, edição, páginas e
  máquina (ZX81).

Anti-duplicado: título, slug `fox-at-dusk`,
variantes com e sem hífen, com espaço e tudo
junto, e fonte+edição+páginas foram conferidos
nos três catálogos da frente
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas
as pastas `sequencia-*/` — livres (`foxhunt`,
de outra fonte, é outro jogo). A pasta
reservada `cogitado-monmouthmen-apprentice-rat/`
foi renomeada para `fox-at-dusk/` ao decidir
o substituto, como reserva imediata, e as
pastas das sequências 587 e 588 foram
reconferidas antes de finalizar, sem slug
igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública do sumário, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/
  normal/difícil — muda o tempo da espiada e
  a velocidade do entardecer), **B** alterna a
  cota (6 ou 10 capturas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar teclado e
  joystick na mesma partida.
- A raposa **espia** de uma das **9 moitas**
  (grade 3×3) e depois se esconde. Memorize a
  moita!
- Mover a moldura: **O/P/A/Z** ou as teclas
  **1 a 9** miram direto; **M** arma a
  armadilha. No joystick 1, as direções movem
  e o fogo arma. **Q** é inerte no teclado
  (é o “baixo” do joystick 1).
- Captura vale **100 pontos**. Armadilha
  vazia faz a raposa **pular para uma moita
  vizinha** e espiar de novo, mais depressa.
  Se a noite fechar sem captura, custa
  **1 vida**; são **4 vidas**.
- Na metade da cota, **vida extra**. Cumprir
  a cota paga bônus de **300 + 100 por vida**
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título.

Textos em pt-BR sem acentos. Crédito apenas
“Preparado por Marcelo Coelho Silva.”

## Adaptações declaradas

- Da descrição pública constam a raposa
  Reynard à espreita, o mestre da caçada e a
  prisão do bandido de cauda peluda; as 9
  moitas, a espiada com memória, o salto para
  a moita vizinha e o entardecer que fecha a
  noite são a recriação desta conversão.
- Nível (A), cota 6/10 (B), vida extra na
  metade, bônus 300 + 100/vida, pausa e ajuda
  seguem o padrão da frente.
- A mira direta por teclas 1 a 9 e o joystick
  1 seguem o padrão de controle da frente.

## Versões e arquivos

Mesmo fonte C (`src/fox-at-dusk.c`), três
versões, cada uma com fita principal
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, `.bin` e `.map`.

| Versão | TLOAD (gaming) | BASIC (LOAD+RUN) |
|---|---|---|
| CG6 colorida | `fox-at-dusk.wav` / `.cas` | `fox-at-dusk-basic.wav` / `.cas` |
| RG6 fiel preto sobre branco (`-DMONO`) | `fox-at-dusk-mono.wav` / `.cas` | `fox-at-dusk-mono-basic.wav` / `.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `fox-at-dusk-sg6.wav` / `.cas` | `fox-at-dusk-sg6-basic.wav` / `.cas` |

Na CG6, céu azul de entardecer, moitas
verdes, moldura e raposa vermelhas, textos
amarelos. Na RG6, desenhos pretos sobre fundo
branco, com a raposa em branco sobre a moita
preta. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

Modo de jogo com IRQ própria, matriz de
teclado direta via AY-3-8910 com registrador 7
reescrito a cada varredura e desenho
incremental (só a moldura, as moitas e o HUD
mudam por quadro). `./build.sh` recompila os
seis builds e confere `BSS_END < $4000`.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os três de título
`preview-title*.png`, conferidos visualmente.

## Testes

Smoke sem pokes em `tests/smoke_z80.py`
(python do venv com `z80` + `pillow`), verde
nas três versões — CG6 94/94, RG6 95/95
(checagem extra preto sobre branco) e SG6
94/94 — cobrindo título, nível, cota, ajuda,
Q inerte, moldura O/P/A/Z e por tecla
numérica, captura, metade da cota com vida
extra, bônus, noite fechando, pausa/R/T,
cota 10, joystick 1, derrota e
`BSS_END < $4000`.

`BSS_END` dos seis builds: CG6 `$2C36`,
CG6 BASIC `$2E14`, RG6 `$2C55`, RG6 BASIC
`$2E33`, SG6 `$2DCC`, SG6 BASIC `$2FAA` —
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

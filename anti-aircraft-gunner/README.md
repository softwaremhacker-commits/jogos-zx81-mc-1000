# Anti-Aircraft Gunner — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 585 da frente ZX 81 - MC 1000.
Um avião desliza pelo céu mudando de
velocidade: mova a bateria antiaérea,
aponte e dispare — são só 20 tiros no
total para cumprir a cota de abates.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Rufusmen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas — é conto/fábula clássica,
sem jogo ZX81 localizado com esse nome. Pela
regra de troca da frente, ele foi substituído
por um programa ZX81 confirmado ainda não
convertido:

- **Anti-Aircraft Gunner**, programa
  **ZX81/TS1000** catalogado na lista de
  software para ZX81, TS-1000 e TS-1500 do
  **Timex/Sinclair Computers**
  (timexsinclair.com), ficha
  “Anti-Aircraft Gunner”;
- a descrição pública da ficha diz: jogo de
  galeria de tiro em gráficos de bloco, atirar
  num alvo que desliza, com mudanças aleatórias
  de velocidade e limite de **20 tiros**;
- autor, editora e ano não constam na ficha
  consultada. É material do ZX81/TS1000, não de
  Spectrum nem de ZX80.

Anti-duplicado: título, slug
`anti-aircraft-gunner` e variantes com e sem
hífen foram conferidos nos três catálogos da
frente (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`),
em `repo/` e em todas as pastas
`sequencia-*/` — livres. Os já convertidos
`gunner`, `alien-gunner`, `night-gunner`,
`rear-gunner` e `galactic-gunner` são outros
programas. A pasta `anti-aircraft-gunner/` foi
criada em `sequencia-585/` logo ao decidir o
substituto, como reserva imediata, e as pastas
de `sequencia-585/` e `sequencia-586/` foram
reconferidas antes de finalizar, sem slug
igual de outro conversor.

Nota de percurso: uma primeira conversão desta
sequência, Spider's Web (Nicholas Wilding, ZX
Computing, outubro/novembro de 1983), foi
abandonada e apagada na conferência final ao
se constatar que o mesmo programa já estava
convertido como `spider/` (sequência 427),
pela regra fonte+edição+seção.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/
  normal/difícil — muda a velocidade do avião),
  **B** alterna a cota (6 ou 10 abates), **H**
  abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível —
  quem começa escolhe o controle, sem misturar
  teclado e joystick na mesma partida.
- O avião cruza o céu em uma de **4 alturas**,
  alternando o sentido a cada avião e mudando
  de velocidade a cada passo. **O/P** move o
  canhão (no joystick 1, esquerda/direita) e
  **M**/fogo dispara. **Q** é inerte no teclado
  (é o “baixo” do joystick 1).
- São **20 tiros no total**. Acerto vale
  **50 pontos + 25 por altura** (avião mais
  alto vale mais). Avião que escapa pelo outro
  lado custa uma vida; são **3 vidas**. Ficar
  sem tiros antes da cota também encerra.
- Na metade da cota, **vida extra**. Cumprir a
  cota paga bônus de **300 + 100 por vida**
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título.

Textos em pt-BR sem acentos. Crédito apenas
“Preparado por Marcelo Coelho Silva.”

## Adaptações declaradas

- A descrição pública fala em alvo deslizando,
  gráficos de bloco, velocidade aleatória e 20
  tiros; aqui o alvo é um avião em 4 alturas,
  com canhão móvel na base, tiro que sobe pela
  coluna, sentido alternado a cada avião e
  pontuação por altura.
- Nível (A), cota 6/10 (B), 3 vidas, vida extra
  na metade, bônus 300 + 100/vida, pausa e
  ajuda seguem o padrão da frente.

## Versões e arquivos

Mesmo fonte C (`src/anti-aircraft-gunner.c`),
três versões, cada uma com fita principal
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, `.bin` e `.map`.

- **CG6 colorida**: `anti-aircraft-gunner` +
  `anti-aircraft-gunner-basic`.
- **RG6 fiel preto sobre branco** (`-DMONO`):
  `anti-aircraft-gunner-mono` +
  `anti-aircraft-gunner-mono-basic`.
- **SG6 em blocos, placar em blocos**
  (`-DSG6`): `anti-aircraft-gunner-sg6` +
  `anti-aircraft-gunner-sg6-basic`.

Modo de jogo com IRQ própria, matriz de
teclado direta via AY-3-8910 com registrador 7
reescrito a cada varredura e desenho
incremental (só avião, canhão, tiro e HUD
mudam por quadro). `./build.sh` recompila os
seis builds e confere `BSS_END < $4000`.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os três de título
`preview-title*.png`, conferidos visualmente.

## Testes

Smoke sem pokes em `tests/smoke_z80.py`
(python do venv com `z80` + `pillow`), verde
nas três versões — CG6 93/93, RG6 94/94
(checagem extra preto sobre branco) e SG6
93/93 — cobrindo título, nível, cota, ajuda,
Q inerte, canhão O/P, abate com piloto por
teclas, tiros gastos, avião que escapa,
metade da cota com vida extra, bônus,
pausa/R/T, cota 10, joystick 1, derrota e
`BSS_END < $4000`.

`BSS_END` dos seis builds: CG6 `$2960`,
CG6 BASIC `$2B3E`, RG6 `$2983`, RG6 BASIC
`$2B61`, SG6 `$2A67`, SG6 BASIC `$2C45` —
todos abaixo de `$4000`.

Pasta final com exatamente 40 itens, sem
`__pycache__`.

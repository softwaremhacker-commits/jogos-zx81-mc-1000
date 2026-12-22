# Number Muncher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 583 da frente ZX 81 - MC 1000. Dez dígitos
inversos espalhados pela arena e um muncher que atravessa
sozinho da esquerda para a direita: suba e desça para comer
os números mais altos — e desvie do placar no centro.

## Origem e troca declarada

O cogitado reservado da sequência era **“Washougalmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um título ZX81/TS1000
confirmado ainda não convertido:

- **Number Muncher**, *game program* da revista
  **Synchro-Sette** (S & S Company, revista de assinatura
  para Sinclair ZX-81/TS-1000), **volume 2, número 1,
  janeiro de 1983, p. 7**;
- o corpo da edição confere a mecânica: dez números
  inversos de 0 a 9 aparecem na tela, o muncher atravessa
  da esquerda para a direita com a tecla **1** subindo e a
  tecla **0** descendo, são dez passadas, o placar é
  exibido no centro da tela após cada passada, vale comer
  os números mais altos para pontuar e, se o muncher
  tentar comer o placar, o jogo acaba com grande desconto
  de pontos. É material ZX81/TS1000, não Spectrum nem ZX80.

Anti-duplicado: título, slug `number-muncher`, variantes
com e sem hífen e tudo junto, e fonte+edição+página foram
conferidos nos três catálogos da frente (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e
em todas as pastas `sequencia-*/` — livres (Muncher,
Muncher 2, Blob Muncher e Monster Muncher, já convertidos,
são outros jogos). A pasta reservada
`cogitado-washougalmen-apprentice-rat/` foi renomeada para
`number-muncher/` ao decidir o substituto, como reserva
imediata, e as pastas de `sequencia-583/` e
`sequencia-584/` foram reconferidas antes de finalizar,
sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública no corpo da edição, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil —
  muda a velocidade da travessia), **B** alterna a cota
  (40 ou 70 de soma de dígitos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O muncher atravessa a arena de **28×10** sozinho, da
  esquerda para a direita. **A/Z** — ou as teclas **1/0** do
  original — sobem e descem; no joystick 1, cima/baixo
  fazem o mesmo. **M** (ou fogo) dá um impulso de uma
  coluna. **Q** é inerte no teclado, pois é o “baixo” do
  joystick 1.
- Cada passada espalha **10 dígitos inversos de 0 a 9**.
  Comer um dígito vale o seu **valor × 10 pontos** e soma o
  valor na cota — número alto vale mais, como no original.
- O **placar no centro** da arena é zona de perigo: entrar
  nele custa **1 vida e 100 pontos** (são 3 vidas).
- **Cota:** somar 40 (padrão) ou 70 em dígitos comidos,
  em quantas passadas forem precisas. Na metade da cota,
  **vida extra**. Cumprir a cota paga bônus de
  **300 + 100 por vida** restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Textos em pt-BR sem acentos. Crédito apenas
“Preparado por Marcelo Coelho Silva.”

## Adaptações declaradas

- O original tem dez passadas e acaba se o muncher comer
  o placar: aqui as passadas continuam até a cota 40/70
  (B), comer o placar custa 1 vida e 100 pontos (3 vidas),
  e nível (A), vida extra na metade, bônus 300 + 100/vida,
  pausa e ajuda seguem o padrão da frente.
- A arena virou uma grade 28×10 com o placar fixo no
  centro (colunas 12–15, linhas 4–5); os 10 dígitos
  inversos 0–9 por passada e as teclas 1 sobe / 0 desce
  vêm do original.
- A/Z, o impulso com M/fogo e o joystick 1 seguem o
  padrão de controle da frente.

## Versões e arquivos

Mesmo fonte C (`src/number-muncher.c`), três versões, cada
uma com fita principal gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, `.bin` e `.map`.

- **CG6 colorida**: `number-muncher` +
  `number-muncher-basic`.
- **RG6 fiel preto sobre branco** (`-DMONO`):
  `number-muncher-mono` + `number-muncher-mono-basic`.
- **SG6 em blocos, placar em blocos** (`-DSG6`):
  `number-muncher-sg6` + `number-muncher-sg6-basic`.

Modo de jogo com IRQ própria, matriz de teclado direta via
AY-3-8910 com registrador 7 reescrito a cada varredura e
desenho incremental (só a célula do muncher, os dígitos
vizinhos na SG6 e o HUD mudam por quadro). `./build.sh`
recompila os seis builds e confere `BSS_END < $4000`.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os três de título `preview-title*.png`,
conferidos visualmente.

## Testes

Smoke sem pokes em `tests/smoke_z80.py` (python do venv com
`z80` + `pillow`), com piloto que lê a posição do muncher e
dos dígitos, desvia do placar e come até a cota — verde nas
três versões: CG6 **83/83**, RG6 **84/84** (checagem extra
preto sobre branco) e SG6 **83/83**, cobrindo título, nível,
cota, ajuda, Q inerte, teclas 1/0, impulso, metade da cota
com vida extra, bônus, comer o placar, pausa/R/T, cota 70,
joystick 1, derrota e `BSS_END < $4000`.

`BSS_END` dos seis builds: CG6 `$2C57`, CG6 BASIC `$2E35`,
RG6 `$2C73`, RG6 BASIC `$2E51`, SG6 `$2E84`, SG6 BASIC
`$3062` — todos abaixo de `$4000`.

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

Pasta final com exatamente 40 itens, sem `__pycache__`.

# ZX-Iatrist — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 315 da frente ZX 81 - MC 1000. Você é o
psiquiatra de plantão: o paciente deita no sofá, diz uma
frase com um tema escondido e você escolhe, entre três
respostas, a que conversa com o tema certo — antes que a
paciência (o relógio da sessão) acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Old Woman and
the Hen”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **ZX-Iatrist**, type-in **ZX81** de **Dilwyn Jones**;
- revista ***Sinclair User***, edição **nº 3, junho de
  1982**, páginas **36–37**;
- o corpo da edição (archive.org) confere: a seção de
  programas ocupa as pp. 31–38 e o texto apresenta um
  programa de 5K para o ZX-81 que mantém uma espécie de
  conversa como psiquiatra, reconhece algumas palavras e
  frases comuns e escolhe respostas adequadas — ou nem
  tanto —, às vezes citando diretamente a frase digitada;
  pede o nome do usuário e comenta o nome antes de a
  conversa começar.

Anti-duplicado: slug `zx-iatrist`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes `zxiatrist`/`iatrist` com e sem hífen — livres.
**Eliza** (Sinclair Softech, TS1000) já foi convertida,
mas é outro título e outra fonte. Da mesma edição já
foram convertidos Robots, Squash e Trident; Luca, também
da edição, é um jogo tipo Nim. A pasta reservada
`cogitado-old-woman-hen/` foi renomeada para
`zx-iatrist/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte, listagem ou frase foi copiada:
a mecânica foi recriada a partir do título e da descrição
pública no corpo da edição, com as adaptações declaradas
abaixo. Todas as frases dos pacientes e respostas são
próprias, em português sem acentos.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pacientes curados), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada paciente diz uma frase com um de **8 temas**: medo,
  mãe, trabalho, sono, dinheiro, computador (o ZX81),
  solidão e comida — duas frases possíveis por tema, ex.:
  `MEDO DE ALTURA`, `CHEFE ME COBRA`, `O ZX81 TRAVOU`.
- **A/Z** (ou **O/P**) move o cursor `>` entre as **3
  respostas** e **M** (ou fogo) responde. No joystick 1,
  as direções e o fogo fazem o mesmo. Só uma resposta é do
  tema da frase (ex.: `FALE DO MEDO`, `E O TRABALHO?`,
  `E O ZX81?`); as outras duas são de temas diferentes.
- Resposta certa **cura** o paciente: **100 pontos + 2 por
  segundo restante** da sessão. Resposta errada ou tempo
  esgotado custa **uma vida** e o paciente vai embora.
- O tempo por paciente conforme o nível: **45 s** (fácil),
  **30 s** (normal), **20 s** (difícil), mostrado ao lado
  do nome do paciente (`DUDA T44`).
- **Cota:** 6 curados (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, curados/cota e vidas; as linhas
  de informação mostram nome e tempo do paciente, a frase
  dele e as três respostas com o cursor.

## Adaptações declaradas

- A conversa livre digitada do original (reconhecer
  palavras na frase do usuário e responder citando-a)
  virou um jogo de escuta solo curto: o paciente fala uma
  frase própria com um tema e o jogador escolhe a resposta
  do tema certo entre três, contra o relógio. Do original
  vêm o consultório, o psiquiatra-computador, o
  reconhecimento de temas/palavras comuns e as respostas
  nem sempre adequadas.
- Temas, frases, respostas, nomes de pacientes, cota
  6/10, tempo por nível, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (A/Z ou O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/zx-iatrist.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx-iatrist.wav` / `zx-iatrist.cas` | `zx-iatrist-basic.wav` / `zx-iatrist-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx-iatrist-mono.wav` / `zx-iatrist-mono.cas` | `zx-iatrist-mono-basic.wav` / `zx-iatrist-mono-basic.cas` |
| SG6 em blocos | `zx-iatrist-sg6.wav` / `zx-iatrist-sg6.cas` | `zx-iatrist-sg6-basic.wav` / `zx-iatrist-sg6-basic.cas` |

Na CG6, consultório azul, quadros e médico vermelhos,
paciente, balão de fala e textos amarelos, sofá e chão
verdes. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×4 são redesenhadas, e as linhas de informação só
  quando cursor, paciente ou tempo mudam.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `zx-iatrist` | `$3189` |
| `zx-iatrist-basic` | `$3367` |
| `zx-iatrist-mono` | `$312E` |
| `zx-iatrist-mono-basic` | `$330C` |
| `zx-iatrist-sg6` | `$31CE` |
| `zx-iatrist-sg6-basic` | `$33AC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tema/cursor/resposta certa, move o cursor e responde —
  fecha a cota de 6 curados pelo teclado (com vida extra
  na metade), confere pausa, cota 10, cura pelo joystick
  1 e derrota por três respostas erradas:
  - CG6: **82/82**;
  - RG6: **83/83** (checagem extra preto sobre branco);
  - SG6: **82/82**.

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

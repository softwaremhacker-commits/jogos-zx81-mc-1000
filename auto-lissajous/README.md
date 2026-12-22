# Auto-Lissajous — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 339 da frente ZX 81 - MC 1000. Copie a teia do
modelo ajustando as frequências X e Y — mas a fase da sua
teia varre sozinha, e conferir só acerta na fase certa.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sheep and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Auto-Lissajous**, de **Frazer Melton**, type-in para
  **ZX81** na ***ZX Computing***, **agosto/setembro de
  1982**, **p. 58**, no artigo “Graphics: Weaving a Tangled
  Web”;
- o corpo da edição confere o tema: as figuras de Lissajous,
  do físico francês Jules Antoine Lissajous (1822–1880) —
  uma partícula sob dois movimentos periódicos em ângulo reto
  traça padrões entrelaçados ao dançar; o programa mostra o
  que Lissajous descobriu.

Anti-duplicado: slug `auto-lissajous`, título, título do
artigo (“Weaving a Tangled Web”/“Tangled Web”) e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres.
Candidato descartado por armadilha de sumário: **Sheep Dog**
(Sinclair Programs, janeiro de 1984, p. 8) é da coluna
Spectrum no corpo da edição, não ZX81; **Sheepdog**, **Sheep
Roundup** e **Sheepdog Trial**, já convertidos, são outros
jogos, de outras fontes. A pasta reservada
`cogitado-sheep-dog/` foi renomeada para `auto-lissajous/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 teias), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- A **teia modelo** fica à esquerda, em pontos, e a **sua
  teia** à direita, com eixos e centro marcados e pinos de
  fase no topo dos dois lados. **O/P** escolhe a frequência
  (**FREQ X** ou **FREQ Y**, de 1 a 5) e **A/Z** ajusta. No
  joystick 1, as direções fazem o mesmo.
- A **fase** da sua teia (5 passos de 45 graus) **varre
  sozinha** — é o “auto” do título — e a linha de mensagem
  mostra frequência e fase atuais. **M** (ou fogo) confere:
  só acerta com as duas frequências certas **e** na fase
  certa, quando as teias se sobrepõem.
- Conferência errada custa **1 conferência e 5 s**, e a
  mensagem diz quantos dos 3 parâmetros estão certos. Sem
  conferências ou sem tempo, perde uma vida.
- **Nível fácil:** frequências do modelo de 1 a 3, 60 s,
  5 conferências, fase a cada 75 quadros. **Normal:** 1 a 4,
  50 s, 4 conferências, fase a cada 45 quadros e o modelo
  muda uma frequência sozinho a cada 30 s (“MODELO MUDOU!”).
  **Difícil:** 1 a 5, 40 s, 3 conferências, fase a cada
  30 quadros e modelo mudando a cada 20 s.
- Acertar vale **100 + 2 por segundo restante + 20 por
  conferência que sobrou**, mais 10 por parâmetro certo novo
  nas conferências.
- **Cota:** 6 teias (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, teias/cota e vidas, o tempo e as
  conferências restantes (`TEMPO 51 CONF 4`).

## Adaptações declaradas

- Do original vêm o tema e o nome: desenhar figuras de
  Lissajous de dois movimentos periódicos em ângulo reto
  (aqui, x = sen(FREQ X·t + fase), y = sen(FREQ Y·t), com
  tabela de seno própria de 64 passos). O jogo de copiar o
  modelo, a fase varrendo sozinha como desafio de tempo, os
  pinos de fase, tempo, conferências, pontos, vidas, cota,
  bônus e o modelo que muda sozinho são acréscimos do padrão
  da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/auto-lissajous.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `auto-lissajous.wav` / `auto-lissajous.cas` | `auto-lissajous-basic.wav` / `auto-lissajous-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `auto-lissajous-mono.wav` / `auto-lissajous-mono.cas` | `auto-lissajous-mono-basic.wav` / `auto-lissajous-mono-basic.cas` |
| SG6 em blocos | `auto-lissajous-sg6.wav` / `auto-lissajous-sg6.cas` | `auto-lissajous-sg6-basic.wav` / `auto-lissajous-sg6-basic.cas` |

Na CG6, fundo azul, teia modelo e eixos amarelos, sua teia
vermelha, centro verde. Na RG6, teias pretas sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas; as teias só são recalculadas quando
  frequência, fase, marcador ou impacto mudam.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `auto-lissajous` | `$33C9` |
| `auto-lissajous-basic` | `$35A7` |
| `auto-lissajous-mono` | `$33AA` |
| `auto-lissajous-mono-basic` | `$3588` |
| `auto-lissajous-sg6` | `$3404` |
| `auto-lissajous-sg6-basic` | `$35E2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  modelo/jogador, confere errado de propósito, ajusta as
  frequências, espera a fase varrer até alinhar e confere,
  fecha a cota de 6 teias pelo teclado, além de pausa,
  cota 10, nível normal pelo joystick 1, tempo esgotado e
  derrota no difícil:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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

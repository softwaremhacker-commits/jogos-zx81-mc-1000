# Pigeon Shoot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 580 da frente ZX 81 - MC 1000. Um dia de caça:
pombos cruzam o céu um a um, em alturas e sentidos
sorteados, e você move a mira e atira antes que eles
fujam pelo outro lado da arena.

## Origem e troca declarada

O cogitado reservado da sequência era **“Cannonbeachmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Pigeon Shoot**, type-in para **ZX81 16K**, seção
  **Open Forum**;
- revista ***Popular Computing Weekly***, vol. 1, nº **32**,
  **25 de novembro de 1982**, p. **14** (primeira página do
  Open Forum, que começa na p. 14 da edição);
- o corpo da edição confere: o cabeçalho diz “on ZX81”,
  jogo para o ZX81 16K, um dia de caça ao pombo, tiro com a
  tecla **F** (sem segurar a tecla apertada) e uma pergunta
  inicial ao jogador — é material do ZX81, não de Spectrum
  nem de ZX80. A mesma edição traz Missile Strike na p. 8,
  já convertido, que é outro jogo.

Anti-duplicado: slug `pigeon-shoot`, título, variantes com e
sem hífen (`pigeonshoot`) e fonte revista+edição+seção+página
foram conferidos nos três catálogos (principal, faixa B e
faixa C), em `repo/` e em todas as pastas `sequencia-*/` das
três faixas — livres (Pigeon Race, já convertido, é outro
jogo). A pasta reservada
`cogitado-cannonbeachmen-apprentice-rat/` foi renomeada para
`pigeon-shoot/` logo ao decidir o substituto, e as pastas de
`sequencia-579/` e `sequencia-580/` foram reconferidas antes
de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pombos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **M** (ou fogo) solta o pombo e depois atira. A mira anda
  com **O/P** (esquerda/direita) e **A/Z** (sobe/desce) — ou
  com as direções do joystick 1.
- Cada pombo cruza a arena batendo as asas, numa altura
  sorteada e num sentido sorteado. Você tem **3 tiros** por
  pombo: acertar vale **50 mais a altura** do voo, e
  acertar no **primeiro tiro** dá **+25**.
- Pombo que foge pelo outro lado, ou tiros esgotados, custa
  **1 das 3 vidas**.
- **Cota:** 6 pombos abatidos (padrão) ou 10. Na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante. O nível muda a velocidade
  do voo.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pombos/cota e vidas; a linha de
  informação mostra os tiros restantes e a altura do pombo
  (`TIROS 3 ALT 89`) e a barra verde marca o avanço na cota.

## Adaptações declaradas

- A tecla **F** de tiro do original virou **M**/fogo, no
  padrão de controles da frente; a pergunta inicial do
  original virou as opções de nível e cota do título.
- Mira livre em duas dimensões, 3 tiros por pombo, pontos
  por altura, bônus de primeiro tiro, níveis, vidas, cota
  6/10, vida extra na metade e bônus final são acréscimos do
  padrão da frente para partida solo curta. Do original vêm
  o título, o dia de caça ao pombo no ZX81 16K e o tiro por
  tecla sem segurar.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/pigeon-shoot.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pigeon-shoot.wav` / `pigeon-shoot.cas` | `pigeon-shoot-basic.wav` / `pigeon-shoot-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pigeon-shoot-mono.wav` / `pigeon-shoot-mono.cas` | `pigeon-shoot-mono-basic.wav` / `pigeon-shoot-mono-basic.cas` |
| SG6 em blocos | `pigeon-shoot-sg6.wav` / `pigeon-shoot-sg6.cas` | `pigeon-shoot-sg6-basic.wav` / `pigeon-shoot-sg6-basic.cas` |

Na CG6, céu azul, pombo vermelho de asa amarela, mira,
nuvens e textos amarelos, chão e árvores verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só pombo e mira são apagados e
  redesenhados quando se movem, e as linhas de texto só são
  reescritas quando mudam.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `pigeon-shoot` | `$2CC6` |
| `pigeon-shoot-basic` | `$2EA4` |
| `pigeon-shoot-mono` | `$2CD8` |
| `pigeon-shoot-mono-basic` | `$2EB6` |
| `pigeon-shoot-sg6` | `$2E56` |
| `pigeon-shoot-sg6-basic` | `$3034` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto caçador
  que solta cada pombo, segue o voo com a mira e atira
  alinhado — cumpre a cota de 6 pelo teclado, abate um pombo
  pelo joystick 1 e perde sem atirar, além de mira nas
  quatro direções nos dois controles, Q inerte, pausa, cota
  10 e vida extra na metade:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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

# Cover — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 367 da frente ZX 81 - MC 1000. Você é o corretor:
cada cliente mostra a casa com um risco desenhado — fogo,
roubo, água, vidro quebrado, raio, temporal — e você escolhe
a apólice certa entre quatro cartões, antes que o sinistro
cruze a rua e roube seu tempo. A cobertura perfeita fecha a
cota de apólices.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Cock and the
Rat"** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Cover**, de **F A Marshall**, type-in doméstico
  **ZX81/Spectrum** em BASIC, na seção **"The Perfect
  Cover"**;
- publicado na ***ZX Computing***, **agosto/setembro de
  1984**, **p. 79**;
- o índice de type-ins da revista registra o programa como
  `[D/1S/B]` (doméstico, ZX81 e Spectrum, BASIC) — ou seja,
  há edição ZX81 confirmada, não é coluna só de Spectrum.

Anti-duplicado: slug `cover`, título e fonte (revista +
edição + página) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes com e
sem hífen — livres. Candidatos descartados: **Tourist Trap**
é ZX80 4K na ZX Computing do verão de 1982, pp. 38-41 (e o
homônimo de agosto/setembro de 1983, p. 50, é Spectrum 48K);
**3-Dimensional Cubes** já foi convertido como
**Three-Dimensional Cubes** (ZX Computing, dezembro de
1982/janeiro de 1983, p. 37); **Cheque Book Balancer** foi
evitado pela vizinhança com **Checkbook Balance**, já
convertido de outra fonte. A pasta reservada
`cogitado-cock-rat/` foi renomeada para `cover/` só após
confirmar que o destino não existia; nenhum outro conversor
da sequência 367 reivindicou o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da seção pública ("The
Perfect Cover", programa doméstico), com as adaptações
declaradas abaixo. A mecânica exata do type-in original não
consta das descrições públicas consultadas.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 apólices), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada cliente mostra a **casa com o risco** no centro, entre
  o jardim e o cofre, com o **corretor** andando na rua, e
  **quatro cartões de apólice** embaixo: uma certa e três de
  outros riscos. **O/P** e **A/Z** movem o cursor entre os
  cartões e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** risco claro da casa (FOGO, ROUBO, AGUA,
  VIDRO, RAIO, VENTO), 30 s por cliente. **Normal:** risco e
  valor (INCENDIO, FURTO, ENCHENTE, QUEBRA, TEMPORAL, DANO),
  25 s. **Difícil:** a **parte exposta que pisca** da casa
  (CHAMINE, PORTAO, CANO, JANELA, ANTENA, ARVORE), 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  apólice certa ("ERA …").
- O **sinistro** cruza o topo de tempos em tempos (aviso
  "SINISTRO VEM!"); se chegar ao cofre antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 apólices (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante — casa protegida.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, apólices/cota e vidas, o tipo do
  cliente e o tempo com as apólices (`TEMPO 25 APOL 2`).

## Adaptações declaradas

- Do original vêm o título, o tema doméstico de cobertura
  ("The Perfect Cover") e a plataforma ZX81. Corretor, casas,
  riscos desenhados, cartões de apólice, sinistro que rouba
  tempo, relógio por cliente, pontos, vidas, cota e bônus são
  recriação/adaptação declarada no padrão da frente, com
  desenhos e textos próprios em pt-BR sem acentos (6 riscos
  por nível, 18 no total; cartões errados são apólices de
  outros riscos do mesmo nível).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/cover.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cover.wav` / `cover.cas` | `cover-basic.wav` / `cover-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cover-mono.wav` / `cover-mono.cas` | `cover-mono-basic.wav` / `cover-mono-basic.cas` |
| SG6 em blocos | `cover-sg6.wav` / `cover-sg6.cas` | `cover-sg6-basic.wav` / `cover-sg6-basic.cas` |

Na CG6, rua azul, casa e cartões amarelos, risco e cursor
vermelhos, jardim e chão verdes. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos e os cartões
em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cover` | `$3607` |
| `cover-basic` | `$37E5` |
| `cover-mono` | `$3596` |
| `cover-mono-basic` | `$3774` |
| `cover-sg6` | `$359A` |
| `cover-sg6-basic` | `$3778` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, espera o sinistro cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  apólices pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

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

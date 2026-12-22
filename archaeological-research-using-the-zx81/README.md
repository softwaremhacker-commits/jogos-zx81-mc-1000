# Archaeological Research Using the ZX81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 585 da frente ZX 81 - MC 1000. Quiz sobre a
pesquisa arqueológica com o ZX81: leia a pergunta e
acerte o cartão com a resposta certa antes de o tempo
acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Goldendalemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um artigo/type-in
ZX81 confirmado ainda não convertido:

- **Archaeological Research Using the ZX81**, de Juan
  Jose Castillos, revista **SYNC**, volume 3, número 2,
  março/abril de 1983, páginas **22, 26–27** (8K ROM,
  16K RAM);
- o corpo da edição confere a mecânica: o egiptólogo
  fez 6 anos de levantamento de cemitérios egípcios
  pré-dinásticos e dinásticos iniciais; com o programa
  passou a trabalhar 10 vezes mais rápido; o máximo é
  de 90 tumbas com 16K e de 1.000 com o pacote de 64K
  (48K úteis), subindo o RAMTOP com POKE 16389,255; o
  SYNCSUM do programa listado é 103, ele deve ser
  executado com RUN uma só vez e o menu volta com
  GOTO 120. É material ZX81/TS1000, não Spectrum nem
  ZX80.

Anti-duplicado: slug
`archaeological-research-using-the-zx81`, título,
variantes com e sem hífen e fonte+edição+páginas foram
conferidos nos três catálogos, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas das
sequências 585 e 586 — livres. A pasta reservada
`cogitado-goldendalemen-apprentice-rat/` foi renomeada
para `archaeological-research-using-the-zx81/`
imediatamente ao decidir o substituto, como reserva
contra colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do artigo, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por pergunta), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com as 7
  perguntas e respostas, e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada traz uma das **7 perguntas** do artigo
  (6 anos de levantamento; 10 vezes mais rápido; 90
  tumbas com 16K; 1.000 tumbas com 64K; SYNCSUM 103;
  menu com GOTO 120; POKE 16389,255) e **4 cartões**;
  mova o cursor com **O/P/A/Z** (ou as direções do
  joystick 1) e confirme com **M** (ou fogo). Acerto
  vale 100 pontos mais bônus de tempo e de sequência;
  erro ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- O artigo virou quiz de 4 cartões sobre 7 perguntas,
  com níveis, cota 6/10, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo
  curta. Do artigo vêm os 6 anos de levantamento, o
  ganho de 10 vezes, os limites de 90 e 1.000 tumbas,
  o SYNCSUM 103, o GOTO 120 e o POKE 16389,255.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C
(`src/archaeological-research-using-the-zx81.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `archaeological-research-using-the-zx81.wav` / `archaeological-research-using-the-zx81.cas` | `archaeological-research-using-the-zx81-basic.wav` / `archaeological-research-using-the-zx81-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `archaeological-research-using-the-zx81-mono.wav` / `archaeological-research-using-the-zx81-mono.cas` | `archaeological-research-using-the-zx81-mono-basic.wav` / `archaeological-research-using-the-zx81-mono-basic.cas` |
| SG6 em blocos | `archaeological-research-using-the-zx81-sg6.wav` / `archaeological-research-using-the-zx81-sg6.cas` | `archaeological-research-using-the-zx81-sg6-basic.wav` / `archaeological-research-using-the-zx81-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `archaeological-research-using-the-zx81` | `$3556` |
| `archaeological-research-using-the-zx81-basic` | `$3734` |
| `archaeological-research-using-the-zx81-mono` | `$3579` |
| `archaeological-research-using-the-zx81-mono-basic` | `$3757` |
| `archaeological-research-using-the-zx81-sg6` | `$36FA` |
| `archaeological-research-using-the-zx81-sg6-basic` | `$38D8` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que joga pelo
  teclado até cumprir a cota de 6 (com vida extra na
  metade), testa pausa/R/T, cota 10, Q inerte, e pelo
  joystick 1 acerta e depois erra até perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

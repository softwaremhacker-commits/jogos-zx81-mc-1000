# Memory Scrunching — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 549 da frente ZX 81 - MC 1000. Quiz sobre as
dicas de economia de RAM do ZX81/TS1000: leia a pergunta
e acerte o cartão com a resposta certa antes de o tempo
acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Corneliusmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um artigo ZX81
confirmado ainda não convertido:

- **Memory Scrunching on the TS1000 and ZX81**, de James
  Grosjean, revista **SYNC**, volume 3, número 5,
  setembro/outubro de 1983, página **80** (no sumário:
  “Over 30 tips on ZX/TS memory saving”);
- o corpo da edição confere a mecânica: o artigo recolhe
  mais de 30 dicas para poupar RAM em programas
  ZX81/TS1000; o número de linha ocupa 2 bytes, um
  número ocupa 6 bytes mais os dígitos e o marcador de
  fim de linha é CHR$ 118; a dica 1 manda eliminar os
  REM, a dica 4 apagar o STOP final, a dica 12 usar
  variável de uma letra e a dica 16 usar o CLEAR. É
  material ZX81/TS1000, não Spectrum nem ZX80.

Anti-duplicado: slug `memory-scrunching`, título,
variantes com e sem hífen e fonte+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência 549
(Hillsboromen, Beavertonmen e Tigardmen Apprentice Rat)
— livres. A pasta reservada
`cogitado-corneliusmen-apprentice-rat/` foi renomeada
para `memory-scrunching/` só após confirmar que o
destino não existia.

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
  (dica 1: tirar os REM; número ocupa 6 bytes mais os
  dígitos — no cartão, `6+DIG`; número de linha ocupa
  2 bytes — no cartão, `2B`; fim de linha CHR$ 118;
  dica 12: variável de 1 letra; dica 16: CLEAR; dica 4:
  apagar o STOP final) e **4 cartões**; mova o cursor
  com **O/P/A/Z** (ou as direções do joystick 1) e
  confirme com **M** (ou fogo). Acerto vale 100 pontos
  mais bônus de tempo e de sequência; erro ou tempo
  esgotado custa uma vida.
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
  curta. Do artigo vêm as dicas 1, 4, 12 e 16, o custo
  em bytes do número de linha e dos números e o
  marcador CHR$ 118.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/memory-scrunching.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `memory-scrunching.wav` / `memory-scrunching.cas` | `memory-scrunching-basic.wav` / `memory-scrunching-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `memory-scrunching-mono.wav` / `memory-scrunching-mono.cas` | `memory-scrunching-mono-basic.wav` / `memory-scrunching-mono-basic.cas` |
| SG6 em blocos | `memory-scrunching-sg6.wav` / `memory-scrunching-sg6.cas` | `memory-scrunching-sg6-basic.wav` / `memory-scrunching-sg6-basic.cas` |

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
| `memory-scrunching` | `$34C4` |
| `memory-scrunching-basic` | `$36A2` |
| `memory-scrunching-mono` | `$34E7` |
| `memory-scrunching-mono-basic` | `$36C5` |
| `memory-scrunching-sg6` | `$3668` |
| `memory-scrunching-sg6-basic` | `$3846` |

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

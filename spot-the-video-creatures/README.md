# Spot the Video Creatures — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 413 da frente ZX 81 - MC 1000. No quadro,
a descrição de uma criatura dos jogos de vídeo:
boca amarela que come pontos, fileira que desce
do espaço, alma que persegue no labirinto... O
jogador acha a criatura certa entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Soldiers Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por uma seção
confirmada ainda não convertida:

- **Spot the Video Creatures**, seção de **Usborne
  Guide to Computer and Video Games**, de **Ian
  Graham** (Usborne, **1982**), página **44**;
- o sumário da edição confere título e página; a
  seção é um quadro para reconhecer as criaturas
  dos jogos de vídeo da época pelo desenho e pelo
  jeito de se mover na tela.

Anti-duplicado: slug `spot-the-video-creatures`,
título e fonte livro+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. As irmãs
da 413 reivindicaram em paralelo
`how-a-computer-works`, `talking-games` e
`lighting-up-the-display`, sem colisão com este
substituto. A pasta reservada
`cogitado-soldiers-apprentice-rat/` foi renomeada
para `spot-the-video-creatures/` só após confirmar
que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 acertos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 criaturas**, em
  ciclo, com a descrição no quadro (linhas 10–40):
  a boca amarela é `BOCA`, a fileira do espaço é
  `ALIEN`, quem persegue no labirinto é `ALMA`, quem
  pula entre carros e rio é `SAPO`, quem voa e atira
  é `NAVE`, quem anda com antena é `ROBO` e quem
  nada fugindo do tubarão é `PEIXE`.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as criaturas embaralhadas e distratores (`CARRO`,
  `TREM`, `BOLA`); **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida e mostra a criatura
  certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas criaturas da nave e do peixe. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um quadro de reconhecimento das
  criaturas dos jogos de vídeo; virou partida solo
  curta: achar a criatura descrita entre 4 cartões,
  7 criaturas girando, distratores, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o tema — avistar
  a criatura — e o espírito de quadro de aula.
- Os nomes foram abreviados para caber nos cartões
  (`BOCA`, `ALIEN`, `ALMA`, `SAPO`, `NAVE`, `ROBO`,
  `PEIXE`), sem desenhos copiados dos jogos citados.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/spot-the-video-creatures.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spot-the-video-creatures.wav` / `.cas` | `spot-the-video-creatures-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spot-the-video-creatures-mono.wav` / `.cas` | `spot-the-video-creatures-mono-basic.wav` / `.cas` |
| SG6 em blocos | `spot-the-video-creatures-sg6.wav` / `.cas` | `spot-the-video-creatures-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `spot-the-video-creatures` | `$3001` |
| `spot-the-video-creatures-basic` | `$31DF` |
| `spot-the-video-creatures-mono` | `$3024` |
| `spot-the-video-creatures-mono-basic` | `$3202` |
| `spot-the-video-creatures-sg6` | `$31A5` |
| `spot-the-video-creatures-sg6-basic` | `$3383` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê descrição e cartões, confere que o cartão
  certo é a criatura descrita, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo joystick
  1, além de Q inerte, pausa, cota 10 e derrota por
  erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

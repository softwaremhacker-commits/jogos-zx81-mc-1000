# Making Sound Effects — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 412 da frente ZX 81 - MC 1000. No quadro,
a pergunta sobre o som: onde ficam as instruções,
quem faz o som sair, por onde ele viaja? O jogador
escolhe a resposta certa entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Gilders Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por uma seção
confirmada ainda não convertida:

- **Making Sound Effects**, seção de **Usborne
  Guide to Computer and Video Games**, de **Ian
  Graham** (Usborne, **1982**), página **20**;
- o sumário da edição confere título e página; a
  seção conta que as instruções do som ficam na
  memória e as mensagens fazem o alto-falante
  soar; o som viaja em ondas pelo ar, o agudo vibra
  rápido e o grave devagar, e o ritmo da vibração
  é a frequência; pulsos da memória vão ao
  alto-falante eletrostático de dois discos e
  padrões diferentes de pulsos dão sons diferentes.

Anti-duplicado: slug `making-sound-effects`, título
e fonte livro+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto — livres, e distintos de
`i-love-the-sound-of-breaking-glass`, já convertido.
As irmãs da 412 reivindicaram em paralelo
`how-arcade-games-work`,
`how-a-computer-plays-games` e `tv-games`, sem
colisão com este substituto. A pasta reservada
`cogitado-gilders-apprentice-rat/` foi renomeada
para `making-sound-effects/` só após confirmar que
o destino estava livre.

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
- Cada rodada gira por uma das **7 perguntas**, em
  ciclo, com o enunciado no quadro (linhas 10–40):
  as instruções ficam na `RAM`, quem faz o som sair
  é a `CAIXA`, as ondas viajam pelo `AR`, o agudo
  vibra `VELOZ`, o ritmo se chama `FREQ`, o falante
  tem `DOIS` discos e padrões de pulsos dão `SONS`.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas e distratores (`ROM`,
  `CHIP`, `LUZ`, `LENTO`); **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra a
  resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas perguntas do ritmo e dos padrões. **Cota:** 6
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

- O original é uma seção explicativa sobre como o
  computador faz efeitos sonoros; virou partida
  solo curta: quiz de 4 cartões sobre o que a seção
  conta, 7 perguntas girando, distratores, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente. Do original vêm o tema — o
  som que nasce dos pulsos na caixa — e o espírito
  de quadro de aula.
- As respostas foram abreviadas para caber nos
  cartões (`RAM`, `CAIXA`, `AR`, `VELOZ`, `FREQ`,
  `DOIS`, `SONS`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/making-sound-effects.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `making-sound-effects.wav` / `.cas` | `making-sound-effects-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `making-sound-effects-mono.wav` / `.cas` | `making-sound-effects-mono-basic.wav` / `.cas` |
| SG6 em blocos | `making-sound-effects-sg6.wav` / `.cas` | `making-sound-effects-sg6-basic.wav` / `.cas` |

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
| `making-sound-effects` | `$2FE0` |
| `making-sound-effects-basic` | `$31BE` |
| `making-sound-effects-mono` | `$3003` |
| `making-sound-effects-mono-basic` | `$31E1` |
| `making-sound-effects-sg6` | `$3184` |
| `making-sound-effects-sg6-basic` | `$3362` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê pergunta e cartões, confere que o cartão
  certo é a resposta sobre o som, move o cursor
  2×2 nos quatro sentidos, confirma o certo até
  fechar a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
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

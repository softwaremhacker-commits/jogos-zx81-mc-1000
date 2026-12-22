# High Noon at the Old Intergalactic — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 394 da frente ZX 81 - MC 1000. Duelo de saque
contra um alien: a tela apaga por um tempo aleatório,
volta mostrando o alien deslocado, e o jogador saqueia
antes que a janela de reação feche.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Haberdasher
and the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **High Noon at the Old Intergalactic**, de **Tim
  Hartnell**, no livro **Making the Most of Your ZX81**
  (Reston, **1981**), página **72**;
- o corpo da edição confere a mecânica: sacar mais
  rápido que o alien de dedos ágeis; a tela apaga por
  tempo aleatório, volta mostrando o alien (que se
  desloca durante o jogo) e o jogador aperta NEWLINE o
  mais rápido possível; são 6 tiros para salvar a base,
  e apertar cedo reinicia a espera (antitrapaça do
  livro).

Anti-duplicado: slug `high-noon-at-the-old-intergalactic`,
título completo e fonte livro+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e tudo
junto — livres. É distinto do `high-noon` já convertido
(duelo de cowboy, Sinclair Programs) e do
`intergalactic-games` (Usborne). Candidato descartado na
conferência: *Strings and Ladders*, do mesmo livro
(pp. 53–57), é seção e não programa — contém *Snakes and
Ladders*, *Roadrace* e *52 Bluff*, já convertidos. As
irmãs da 394 reivindicaram `arrays`,
`simple-decision-makers` e `magic-roundabout`, sem
colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 aliens), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada começa no escuro (`ESCURO`, espera de 1 a
  3 s). O alien surge numa das 6 posições (`O O` com
  marcador `V`) e abre a janela de reação (`AGORA!
  SAQUE!`).
- **M** (ou fogo do joystick 1) saqueia: dentro da janela
  acerta o alien. **Tiro cedo**, no escuro, não custa
  vida, mas reinicia a espera — a antitrapaça do livro.
  Se a janela fechar, o alien atira e custa uma vida.
- **Nível:** fácil tem janela de 50 quadros, normal 38,
  difícil 26; a janela encolhe um quadro a cada acerto
  (mínimo 14).
- Acerto vale 100 pontos, mais 2 por quadro restante da
  janela e 10 por acerto da sequência. **Cota:** 6 aliens
  (padrão, os 6 tiros do livro) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra o alien, a espera e a sequência
  (`ALIEN2 T0 SEQ1`).

## Adaptações declaradas

- O duelo do livro virou partida solo curta: espera
  aleatória no escuro, alien deslocado a cada rodada,
  janela de reação por nível, tiro cedo reiniciando a
  espera, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o saque contra o
  alien, a tela que apaga por tempo aleatório, o alien
  que se desloca, os 6 tiros para salvar a base e a
  antitrapaça de reiniciar a espera ao apertar cedo.
- Controles do MC-1000 (M ou joystick 1 para sacar).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/high-noon-at-the-old-intergalactic.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `high-noon-at-the-old-intergalactic.wav` / `.cas` | `high-noon-at-the-old-intergalactic-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `high-noon-at-the-old-intergalactic-mono.wav` / `.cas` | `high-noon-at-the-old-intergalactic-mono-basic.wav` / `.cas` |
| SG6 em blocos | `high-noon-at-the-old-intergalactic-sg6.wav` / `.cas` | `high-noon-at-the-old-intergalactic-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos, destaque vermelho.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (escuro/
  alien, marcador, estado e placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `high-noon-at-the-old-intergalactic` | `$2959` |
| `high-noon-at-the-old-intergalactic-basic` | `$2B37` |
| `high-noon-at-the-old-intergalactic-mono` | `$297F` |
| `high-noon-at-the-old-intergalactic-mono-basic` | `$2B5D` |
| `high-noon-at-the-old-intergalactic-sg6` | `$2A85` |
| `high-noon-at-the-old-intergalactic-sg6-basic` | `$2C63` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  espera o alien surgir e saqueia dentro da janela (ou
  deixa a janela fechar, para a derrota) — fecha a cota
  de 6 pelo teclado, acerta pelo joystick 1 e perde as
  3 vidas sem sacar, além de tiro cedo reiniciando a
  espera, Q inerte, pausa, cota 10 e níveis:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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

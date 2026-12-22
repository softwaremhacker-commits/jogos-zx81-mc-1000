# Build Your Own Spreadsheet — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 562 da frente ZX 81 - MC 1000. A janela da
planilha mostra as células B2, B3 e B4 e a fórmula
B5 = B2+B3+B4: escolha entre quatro cartões o total
certo, sem esquecer nenhuma célula.

## Origem e troca declarada

O cogitado reservado da sequência era **"Madrasmen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81/TS1000 confirmado ainda
não convertido:

- **Build Your Own Spreadsheet**, de **Gordon Young**;
- revista ***SYNC***, vol. 4 n. 1, **janeiro/fevereiro de
  1984**, página **24**;
- o sumário/corpo da edição confere o tema: programa em
  linguagem de máquina para criar e manipular uma janela
  móvel sobre os dados ("moving window across data"),
  introdução a planilhas para registros ("spreadsheets for
  record keeping").

Anti-duplicado: slug `build-your-own-spreadsheet`, título,
variantes (building/build your own) e fonte
revista+edição+página foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md` e
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/` — livres. Outros artigos da mesma edição
(Highway Robbery, Tax Shelter Time Bomb, Search and Replace
Routines etc.) já foram convertidos e não colidem com este.
A pasta reservada `cogitado-madrasmen-apprentice-rat/` foi
renomeada para `build-your-own-spreadsheet/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 planilhas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A janela mostra as **células B2, B3 e B4** e a fórmula
  **B5 = B2+B3+B4**; **O/P** muda a coluna do cartão,
  **A/Z** muda a fileira e **M** (ou fogo) confirma. No
  joystick 1, as direções e o fogo fazem o mesmo.
- **Níveis:** fácil com células de 5 a 45, de 5 em 5
  (45 s por planilha); normal de 12 a 99 (60 s); difícil
  de 105 a 999 (75 s).
- Os cartões errados são esquecer uma célula, a média das
  três e erros de ±10 ou ±1. Errar marca o cartão com X e
  gasta uma tentativa; **3 erros** ou o tempo esgotado
  custam uma vida e revelam o total certo.
- Acertar vale 80 pontos mais o tempo restante, menos 20
  por tentativa gasta (mínimo 40).
- **Cota:** 6 planilhas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, planilhas/cota e vidas; as
  linhas de informação mostram a pergunta e
  tempo/tentativas.

## Adaptações declaradas

- A janela móvel sobre os dados do original virou uma
  partida curta de fórmula: células sorteadas, 4 cartões,
  distratores de célula esquecida/média/±10/±1, níveis,
  tempo, tentativas, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm o tema
  (planilha com janela sobre os dados, para registros) e a
  soma das células da janela.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente. Na SG6, a janela é larga, com as células em
  blocos, para caber na tela de blocos.

## Versões e fitas

O mesmo fonte C (`src/build-your-own-spreadsheet.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `build-your-own-spreadsheet.wav` / `build-your-own-spreadsheet.cas` | `build-your-own-spreadsheet-basic.wav` / `build-your-own-spreadsheet-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `build-your-own-spreadsheet-mono.wav` / `build-your-own-spreadsheet-mono.cas` | `build-your-own-spreadsheet-mono-basic.wav` / `build-your-own-spreadsheet-mono-basic.cas` |
| SG6 em blocos | `build-your-own-spreadsheet-sg6.wav` / `build-your-own-spreadsheet-sg6.cas` | `build-your-own-spreadsheet-sg6-basic.wav` / `build-your-own-spreadsheet-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com painéis amarelos, janela
da planilha vermelha e amarela com as células B2/B3/B4,
cartões amarelos de moldura verde (vermelha no escolhido)
e textos vermelhos e amarelos. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `build-your-own-spreadsheet` | `$32D0` |
| `build-your-own-spreadsheet-basic` | `$34AE` |
| `build-your-own-spreadsheet-mono` | `$32E9` |
| `build-your-own-spreadsheet-mono-basic` | `$34C7` |
| `build-your-own-spreadsheet-sg6` | `$34FF` |
| `build-your-own-spreadsheet-sg6-basic` | `$36DD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere as 3 células e a faixa de valores de cada nível,
  recalcula o total da fórmula, erra cartões de propósito,
  acerta pelo único cartão do total, fecha a cota de 6 pelo
  teclado, joga uma rodada pelo joystick 1, acerta no
  difícil e perde as vidas errando cartões, além de cartão
  marcado, pausa, cota 10 e níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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
- Pasta completa com 40 itens.

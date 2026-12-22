# Talking to Computers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 402 da frente ZX 81 - MC 1000. Fale com
o micro: o jogador lê a listagem curta e escolhe a
resposta certa — bits no byte, K em bytes, ROM e
RAM, pacote de 16K, valores do binário, bits do
hexadecimal e total de entradas e saídas — entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Glaziers Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Talking to Computers**, capítulo 2 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **4–6**;
- o corpo da edição confere a mecânica: humanos
  contam em decimal e computadores em binário (bit
  valendo 0 ou 1), byte de 8 bits, 1K = 1024 bytes,
  ROM permanente com o BASIC do ZX81 em 8K, RAM
  volátil de 1K expansível a 16K com o pacote,
  linguagens FORTRAN, COBOL e BASIC, entrada pelo
  teclado, saída na TV/impressora e fita como
  memória de longo prazo.

Anti-duplicado: slug `talking-to-computers`, título
e fonte livro+páginas foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes sem hífen, com espaço e tudo
junto — livres (`talking-turkey` é outro jogo). As
irmãs da 402 reivindicaram em paralelo
`your-first-program`, `round-and-round-just-ten-times`
e `the-hardware`, sem colisão com este. A pasta
reservada `cogitado-glaziers-apprentice-rat/` foi
renomeada para `talking-to-computers/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 conversas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo,
  em ciclo, com a pergunta no topo e a listagem de 4
  linhas (10–40): **bits no byte** (bytes × 8), **K em
  bytes** (K × 1024), **ROM e RAM** (8K de ROM mais a
  RAM), **pacote 16K** (RAM mais o pacote), **binário**
  (valores de b bits, 2 elevado a b), **hexadecimal**
  (dígitos × 4 bits) e **entrada e saída** (total de
  entradas e saídas).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com as
  respostas embaralhadas; **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e mostra a
  resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante,
  10 por acerto da sequência e 50 extras nos temas ROM
  e RAM e pacote 16K. **Cota:** 6 conversas (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, conversas/cota e vidas; a
  linha de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina como falar com o ZX81;
  virou partida solo curta: responder entre 4 cartões,
  7 temas girando, limites sorteados, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do padrão
  da frente. Do original vêm o binário e o bit 0/1, o
  byte de 8 bits, o 1K de 1024 bytes, a ROM de 8K com
  o BASIC, a RAM volátil e o pacote de 16K, as
  linguagens e a entrada/saída com fita. As linhas de
  exemplo são novas e curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/talking-to-computers.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `talking-to-computers.wav` / `talking-to-computers.cas` | `talking-to-computers-basic.wav` / `talking-to-computers-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `talking-to-computers-mono.wav` / `talking-to-computers-mono.cas` | `talking-to-computers-mono-basic.wav` / `talking-to-computers-mono-basic.cas` |
| SG6 em blocos | `talking-to-computers-sg6.wav` / `talking-to-computers-sg6.cas` | `talking-to-computers-sg6-basic.wav` / `talking-to-computers-sg6-basic.cas` |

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
  (pergunta, listagem, cartões, placar) são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `talking-to-computers` | `$34A2` |
| `talking-to-computers-basic` | `$3680` |
| `talking-to-computers-mono` | `$34C5` |
| `talking-to-computers-mono-basic` | `$36A3` |
| `talking-to-computers-sg6` | `$3646` |
| `talking-to-computers-sg6-basic` | `$3824` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e parâmetros, calcula a resposta de
  forma independente, confere que o cartão certo é a
  resposta, move o cursor 2×2 nos quatro sentidos,
  confirma a resposta certa até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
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

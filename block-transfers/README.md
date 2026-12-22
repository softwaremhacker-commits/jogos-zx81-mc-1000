# Block Transfers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 546 da frente ZX 81 - MC 1000. A técnica de
transferência de bloco do ZX81 de 1K vira quiz: diante de uma
pergunta sobre o LDIR, os registradores BC/HL/DE, o RAMTOP, a
rolagem do LSCROLL e a frota de jatos do Rockets, escolhe-se,
entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Willaminamen Apprentice
Rat"** (série Apprentice Rat). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81
localizado com esse título. Pela regra de troca da frente, ele
foi substituído por um artigo/type-in ZX81 confirmado ainda não
convertido:

- **Block Transfers: Horizontal Scrolling on your 1K ZX81**,
  artigo/type-in **ZX81/TS1000**, revista ***SYNC***, **vol. 2
  nº 5**, **setembro/outubro de 1982**, **pp. 70-72**;
- o corpo da edição confere: é a técnica de transferência de
  bloco de memória (LDIR/LDDR, RAMTOP em 16388/16389, 17408 no
  1K) para adaptar a rotina LSCROLL a um ZX81 de 1K, com o
  programa de exemplo Rockets lançando uma frota de jatos em
  formação pela tela — não é Spectrum nem ZX80.

Anti-duplicado: slug `block-transfers`, título e fonte
revista+edição+página (SYNC, vol. 2 nº 5, set/out 1982,
pp. 70-72) foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
`block-transfer`/`blocktransfers`, `horizontal-scrolling`,
`lscroll` e `rockets`, e as pastas paralelas da sequência 546 —
livres. Candidatos descartados na mesma edição: Mouthful (já
convertido, SYNC vol. 2 nº 5, pp. 85-87) e House of Horrors
(classificado ZX80 no índice da edição). A pasta reservada
`cogitado-willaminamen-apprentice-rat/` foi renomeada para
`block-transfers/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B**
  alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7
  perguntas e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre
  a técnica: **LDIR?** (copia o bloco para o destino), **BC?**
  (guarda o número de bytes), **HL?** (aponta a origem), **DE?**
  (aponta o destino), **RAMTOP?** (17408 no 1K), **ROLAGEM?**
  (LSCROLL rola para a esquerda) e **JATOS?** (Rockets forma a
  frota de jatos).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>`
  entre os **4 cartões** em 2×2, com a resposta embaralhada e
  distratores vizinhos do próprio tema (origem/ROM/tela,
  destino/origem/retorno, destino/RAMTOP/pilha,
  origem/tela/ROM, 16384/16514/32768, direita/cima/baixo,
  naves/carros/trens); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil
  10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por
  acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o "baixo"
  do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um artigo de técnica com listagens; virou
  partida solo curta: quiz de 4 cartões sobre as 7 perguntas da
  transferência de bloco, com distratores vizinhos, níveis,
  tempo, vidas, cota, pontos e bônus do padrão da frente. Do
  original vêm o tema e o título; os fatos são os do artigo
  (LDIR copia para o destino; BC = número de bytes; HL =
  origem; DE = destino; RAMTOP do 1K = 17408; LSCROLL rola para
  a esquerda; Rockets forma a frota de jatos).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/block-transfers.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `block-transfers.wav` / `.cas` | `block-transfers-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `block-transfers-mono.wav` / `.cas` | `block-transfers-mono-basic.wav` / `.cas` |
| SG6 em blocos | `block-transfers-sg6.wav` / `.cas` | `block-transfers-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta,
  cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `block-transfers` | `$34E3` |
| `block-transfers-basic` | `$36C1` |
| `block-transfers-mono` | `$3506` |
| `block-transfers-mono-basic` | `$36E4` |
| `block-transfers-sg6` | `$3687` |
| `block-transfers-sg6-basic` | `$3865` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  pergunta da memória, confere a resposta certa da técnica,
  cartões distintos e resposta única, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a cota de 6 pelo
  teclado e um acerto pelo joystick 1, além de Q inerte, pausa,
  cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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

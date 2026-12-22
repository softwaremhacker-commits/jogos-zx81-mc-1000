# SPRF — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 569 da frente ZX 81 - MC 1000. Um número
(ou um fato do programa) aparece com 4 cartões:
acerte o menor fator primo — ou a resposta certa —
antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Mtvernonmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **SPRF** (*Single Precision Prime Factorisation*),
  de Frank O'Hara, no artigo *Delving Numerically
  Deeper*, revista ZX Computing, agosto/setembro de
  1982, p. 28;
- o corpo da edição foi conferido: são programas de
  teoria dos números para o ZX81, não Spectrum nem
  ZX80. O SPRF acha o menor fator primo de qualquer
  ímpar de 5 a 4294967255 (quase 2^32) em no máximo
  20 segundos, ou avisa que o número é primo; o
  crivo interno exclui múltiplos de 2, 3, 5 e 7.

Anti-duplicado: slug `sprf`, título, título por
extenso, variantes com e sem hífen e
fonte+edição+página foram conferidos nos três
catálogos, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência
569 — livres. *Prime Numbers*, *Primes*, *Factors*,
*Finding Factors of Numbers* e *Getting Primed*, já
convertidos, são outros títulos, de outras fontes.
A pasta reservada
`cogitado-mtvernonmen-apprentice-rat/` foi renomeada
para `sprf/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública do artigo, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo por rodada), **B**
  alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda com um exemplo (91 = 7 x 13, certo 7), e
  **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- Cada rodada mostra a pergunta e **4 cartões**; um
  só é a resposta certa. São 7 rodadas: o menor
  fator primo de 91 (7), 221 (13), 391 (17) e 899
  (29), o limite do SPRF (quase 2^32-1), o crivo que
  tira múltiplos de 2, 3, 5 e 7, e o teto de 20
  segundos. Mova o cursor com **O/P/A/Z** (ou as
  direções do joystick 1) e confirme com **M** (ou
  fogo). Acerto vale 100 pontos mais bônus de tempo
  e de sequência; erro ou tempo esgotado custa uma
  vida.
- São **3 vidas**; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência.

## Adaptações declaradas

- O utilitário de fatoração virou quiz de 4 cartões
  sobre o menor fator primo, com níveis, cota 6/10,
  vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm a
  função (menor fator primo), o limite quase 2^32,
  o crivo 2/3/5/7 e o teto de 20 segundos; os
  números 91, 221, 391 e 899 são exemplos novos.
- Perguntas e cartões são novos, em português e sem
  acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/sprf.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sprf.wav` / `sprf.cas` | `sprf-basic.wav` / `sprf-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sprf-mono.wav` / `sprf-mono.cas` | `sprf-mono-basic.wav` / `sprf-mono-basic.cas` |
| SG6 em blocos | `sprf-sg6.wav` / `sprf-sg6.cas` | `sprf-sg6-basic.wav` / `sprf-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sprf` | `$306E` |
| `sprf-basic` | `$324C` |
| `sprf-mono` | `$3091` |
| `sprf-mono-basic` | `$326F` |
| `sprf-sg6` | `$3212` |
| `sprf-sg6-basic` | `$33F0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere
  as 7 rodadas, os 4 cartões e a resposta certa de
  cada uma, joga pelo teclado até cumprir a cota de
  6 (com vida extra na metade), testa pausa/R/T,
  cota 10, Q inerte, e pelo joystick 1 acerta e
  depois erra até perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos.
  O EMU1000 não renderiza SG6; para essa versão, use
  o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

# RUNning with Reduced RAM — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 561 da frente ZX 81 - MC 1000 (placar
2.240/2.238). Uma pergunta sobre o RAMTOP reduzido do
ZX81 aparece com 4 cartões: acerte a resposta antes de
o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Ontariomen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81/TS1000 confirmado ainda não convertido:

- **RUNning with Reduced RAM**, de Robert Hartung,
  revista SYNC, vol. 3, n. 4, julho/agosto de 1983,
  pp. 74–75;
- o corpo da edição foi conferido: é ZX81/TS1000 de
  ROM 8K (mudar o RAMTOP em 16388/16389 sem tirar o
  pacote de 16K: 1K = 17408, 2K = 18432 e 3,1K =
  19710, com POKE 16388,254 e POKE 16389,76; a
  rotina em USR 32752, acima do RAMTOP, mostra
  3101 bytes restantes e sobrevive a RUN, CLEAR,
  NEW, SAVE e LOAD; voltar aos 16K é POKE
  16388,240 e POKE 16389,127), não Spectrum nem
  ZX80. Um candidato anterior, Space Warp (SYNC
  v2 n3, pp. 44–45), foi descartado na conferência
  do corpo: é ZX80, de ROM 4K.

Anti-duplicado: slug `running-with-reduced-ram`,
título, variantes com e sem hífen e fonte+edição+
páginas foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md` e
`catalogo-faixa-c.md`), em `repo/` e em todas as
pastas `sequencia-*/` — livres. A pasta reservada
`cogitado-ontariomen-apprentice-rat/` foi renomeada
para `running-with-reduced-ram/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública do artigo, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo por rodada), **B**
  alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda com um exemplo, e **ENTER** começa no
  teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra uma pergunta e **4 cartões**;
  um só é a resposta certa. São 7 perguntas do
  artigo: endereço do byte baixo do RAMTOP
  (16388), RAMTOP para 1K (17408), para 2K
  (18432) e para 3,1K (19710), bytes restantes que
  a rotina mostra (3101), endereço da rotina acima
  do RAMTOP (USR 32752) e valor para voltar aos
  16K (POKE 16389,127). Mova o cursor com
  **O/P/A/Z** (ou as direções do joystick 1) e
  confirme com **M** (ou fogo). Acerto vale 100
  pontos mais bônus de tempo e de sequência; erro
  ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência.

## Adaptações declaradas

- O artigo virou quiz de 4 cartões sobre o RAMTOP
  reduzido, com níveis, cota 6/10, vidas, pontos e
  bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm os fatos
  perguntados (16388, 17408, 18432, 19710, 3101
  bytes, USR 32752 e o retorno 240/127).
- Perguntas e cartões são novos, em português e
  sem acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/running-with-reduced-ram.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS,
com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `running-with-reduced-ram.wav` / `running-with-reduced-ram.cas` | `running-with-reduced-ram-basic.wav` / `running-with-reduced-ram-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `running-with-reduced-ram-mono.wav` / `running-with-reduced-ram-mono.cas` | `running-with-reduced-ram-mono-basic.wav` / `running-with-reduced-ram-mono-basic.cas` |
| SG6 em blocos | `running-with-reduced-ram-sg6.wav` / `running-with-reduced-ram-sg6.cas` | `running-with-reduced-ram-sg6-basic.wav` / `running-with-reduced-ram-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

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
| `running-with-reduced-ram` | `$30AE` |
| `running-with-reduced-ram-basic` | `$328C` |
| `running-with-reduced-ram-mono` | `$30D1` |
| `running-with-reduced-ram-mono-basic` | `$32AF` |
| `running-with-reduced-ram-sg6` | `$3252` |
| `running-with-reduced-ram-sg6-basic` | `$3430` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere
  as 7 perguntas, os 4 cartões e a resposta certa de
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
  Z80; não prova carga de fita, som, teclado/
  joystick físicos nem temporização em hardware
  real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos.
  O EMU1000 não renderiza SG6; para essa versão,
  use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

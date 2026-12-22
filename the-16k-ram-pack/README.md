# The 16K RAM Pack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 403 da frente ZX 81 - MC 1000. Expanda
o ZX81: o jogador lê a listagem curta e escolhe
o pack certo — a RAM padrão de 1K, o total de
16K, o ganho, o custo, o programa mais longo, os
dados e a regra de ligar — entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Gardeners Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **The 16K RAM Pack**, Apêndice 5 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **160–161**;
- o corpo da edição confere a mecânica: o ZX81
  padrão tem 1K de RAM para programa, dados e
  display file; a caixa de expansão da Sinclair
  encaixa no conector de borda atrás do ZX81/ZX80
  e dá um total de 16K de RAM, custando um pouco
  mais de dois terços do ZX81 montado; o ZX81
  expandido escreve programas mais longos (como o
  programa 13 do Apêndice 3) e guarda mais dados
  (programas 9 e 14, com os dados salvos na fita
  junto do programa); o pack se encaixa antes de
  ligar, nunca se põe nem se tira com o ZX81
  ligado, e programa curto salvo com o pack ocupa
  mais fita e pede o pack de volta ao carregar.

Anti-duplicado: slug `the-16k-ram-pack`, título e
fonte livro+páginas foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes sem hífen, com espaço e tudo
junto — livres. As irmãs da 403 reivindicaram em
paralelo `what-do-computers-do`,
`programming-in-basic` e `glossary-of-terms`, sem
colisão com este. A pasta reservada
`cogitado-gardeners-apprentice-rat/` foi renomeada
para `the-16k-ram-pack/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 packs),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do
  apêndice, em ciclo, com a pergunta no topo e a
  listagem de 4 linhas (10–40): **RAM padrão**
  (quantos K sem pack), **total com pack** (16K),
  **ganho de RAM** (15K), **custo do pack** (mais
  de 2/3 do ZX81 montado), **programa mais longo**
  (o 13 do Apêndice 3), **mais dados** (programas
  9 e 14) e **regra de ligar** (nunca trocar com o
  ZX81 ligado).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida
  e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas custo e mais dados. **Cota:** 6 packs
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, packs/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O apêndice do livro ensina a usar a expansão de
  RAM do ZX81; virou partida solo curta: escolher
  o pack entre 4 cartões, 7 temas girando, níveis,
  tempo, vidas, cota, pontos e bônus são acréscimos
  do padrão da frente. Do original vêm o 1K padrão,
  o total de 16K no conector de borda atrás, o
  custo de mais de dois terços, o programa 13 mais
  longo, os dados dos programas 9 e 14 salvos na
  fita e a regra de encaixar antes de ligar. As
  linhas de exemplo são novas e curtas para caber
  na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/the-16k-ram-pack.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-16k-ram-pack.wav` / `the-16k-ram-pack.cas` | `the-16k-ram-pack-basic.wav` / `the-16k-ram-pack-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-16k-ram-pack-mono.wav` / `the-16k-ram-pack-mono.cas` | `the-16k-ram-pack-mono-basic.wav` / `the-16k-ram-pack-mono-basic.cas` |
| SG6 em blocos | `the-16k-ram-pack-sg6.wav` / `the-16k-ram-pack-sg6.cas` | `the-16k-ram-pack-sg6-basic.wav` / `the-16k-ram-pack-sg6-basic.cas` |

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
| `the-16k-ram-pack` | `$3274` |
| `the-16k-ram-pack-basic` | `$3452` |
| `the-16k-ram-pack-mono` | `$3297` |
| `the-16k-ram-pack-mono-basic` | `$3475` |
| `the-16k-ram-pack-sg6` | `$3418` |
| `the-16k-ram-pack-sg6-basic` | `$35F6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e parâmetros, confere que o cartão
  certo é a resposta do tema, move o cursor 2×2 nos
  quatro sentidos, confirma a resposta certa até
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

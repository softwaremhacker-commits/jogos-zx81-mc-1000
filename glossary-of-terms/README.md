# Glossary of Terms — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 403 da frente ZX 81 - MC 1000. Ache o
termo: o jogador lê a pista curta do glossário e
escolhe a resposta certa — bits do byte, bytes do
K, largura do pixel, byte da keyword, string
vazia, mínimo da concatenação e símbolos
relacionais — entre quatro cartões, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Mechanics Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Glossary of Terms**, Appendix 2 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **118–120**;
- o corpo da edição confere a mecânica: glossário
  alfabético dos termos do ZX81 — address, back-up
  storage, BASIC, bit (0 ou 1), byte (8 bits), bug,
  character, command, concatenation (juntar duas
  ou mais strings), crash, debug, edit, empty/null
  string (sem caracteres), firmware em ROM,
  flowchart, hardware e software, integer, K de
  memória (1024 bytes), keyword (um byte, uma ou
  duas teclas), loop, machine code hexadecimal,
  nested loops, pixel do ZX81 (63 por 43),
  priority, program, pseudo-random, RAM, ROM,
  relational operators (`=`, `<`, `>`), report
  code, save, statement, subroutine e syntax
  error.

Anti-duplicado: slug `glossary-of-terms`, título e
fonte livro+páginas foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes sem hífen, com espaço e tudo
junto — livres. As irmãs da 403 reivindicaram em
paralelo `what-do-computers-do`,
`programming-in-basic` e `the-16k-ram-pack`, sem
colisão com este. A pasta reservada
`cogitado-mechanics-apprentice-rat/` foi renomeada
para `glossary-of-terms/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 termos),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do
  glossário, em ciclo, com a pergunta no topo e a
  listagem de 4 linhas (10–40): **bit e byte**
  (bits no byte), **K de memória** (bytes em 1K),
  **pixel ZX81** (largura da tela), **keyword**
  (bytes dela), **string vazia** (caracteres),
  **concatena** (mínimo de textos) e **relacionais**
  (símbolos que comparam).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida
  e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas keyword e concatena. **Cota:** 6 termos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, termos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O apêndice do livro é um glossário de consulta;
  virou partida solo curta: escolher a resposta
  entre 4 cartões, 7 temas girando, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm os termos e os
  valores: byte de 8 bits, 1K de 1024 bytes, pixel
  em tela de 63×43, keyword de um byte, string
  vazia sem caracteres, concatenação de duas ou
  mais strings e os três operadores relacionais.
  As linhas de pista são novas e curtas para caber
  na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/glossary-of-terms.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `glossary-of-terms.wav` / `glossary-of-terms.cas` | `glossary-of-terms-basic.wav` / `glossary-of-terms-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `glossary-of-terms-mono.wav` / `glossary-of-terms-mono.cas` | `glossary-of-terms-mono-basic.wav` / `glossary-of-terms-mono-basic.cas` |
| SG6 em blocos | `glossary-of-terms-sg6.wav` / `glossary-of-terms-sg6.cas` | `glossary-of-terms-sg6-basic.wav` / `glossary-of-terms-sg6-basic.cas` |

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
| `glossary-of-terms` | `$327A` |
| `glossary-of-terms-basic` | `$3458` |
| `glossary-of-terms-mono` | `$329D` |
| `glossary-of-terms-mono-basic` | `$347B` |
| `glossary-of-terms-sg6` | `$341E` |
| `glossary-of-terms-sg6-basic` | `$35FC` |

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

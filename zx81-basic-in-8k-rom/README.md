# ZX81 Basic in 8K ROM — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 404 da frente ZX 81 - MC 1000. O resumo
do BASIC de 8K ROM do ZX81: o jogador lê a
listagem curta e escolhe a resposta certa — ROM
8K, comandos, trigonometria, textos, tela, fita e
papel e RANDOMISE — entre quatro cartões, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Miners Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **ZX81 Basic in 8K ROM**, Apêndice 1 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **111–117**;
- o corpo da edição confere a mecânica: o sumário
  do livro lista o Apêndice 1 nessa faixa, após o
  capítulo 30 (Debugging your programs, p. 108) e
  antes do Apêndice 2 (Glossary of terms, p. 118);
  é o resumo do BASIC residente na ROM de 8K do
  ZX81, com seus comandos e funções — LIST, RUN,
  NEW, CONT, LOAD, SAVE, COPY, LLIST, LPRINT,
  PLOT, UNPLOT, SCROLL, RANDOMISE e funções como
  SIN, COS, TAN, ASN, ACS, ATN, STR$, CHR$, CODE,
  VAL e LEN.

Anti-duplicado: slug `zx81-basic-in-8k-rom`,
título e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes sem hífen, com
espaço e tudo junto — livres. As irmãs da 404
(cogitados Captains, Pilots e Drivers Apprentice
and the Rat) reivindicam em paralelo, sem colisão
com este substituto. A pasta reservada
`cogitado-miners-apprentice-rat/` foi renomeada
para `zx81-basic-in-8k-rom/` só após confirmar
que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 respostas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do
  apêndice, em ciclo, com a pergunta no topo e a
  listagem de 4 linhas (10–40): **ROM 8K**
  (tamanho em K), **comandos** (LIST, RUN, NEW,
  CONT), **trigonometria** (SIN, COS, TAN, ASN,
  ACS, ATN), **textos** (STR, CHR, CODE, VAL,
  LEN), **tela** (PLOT, UNPLOT, SCROLL, COPY),
  **fita e papel** (LOAD, SAVE, LLIST, LPRINT) e
  **RANDOMISE** (letras da palavra).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida
  e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas textos e fita e papel. **Cota:** 6
  respostas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, respostas/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O apêndice do livro é um resumo de referência;
  virou partida solo curta: escolher a resposta
  entre 4 cartões, 7 temas girando, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o tamanho da
  ROM e os comandos e funções do BASIC 8K listados
  acima. As linhas de exemplo são novas e curtas
  para caber na tela; STR$ e CHR$ aparecem sem o
  cifrão, que a fonte de blocos não tem.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/zx81-basic-in-8k-rom.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx81-basic-in-8k-rom.wav` / `zx81-basic-in-8k-rom.cas` | `zx81-basic-in-8k-rom-basic.wav` / `zx81-basic-in-8k-rom-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx81-basic-in-8k-rom-mono.wav` / `zx81-basic-in-8k-rom-mono.cas` | `zx81-basic-in-8k-rom-mono-basic.wav` / `zx81-basic-in-8k-rom-mono-basic.cas` |
| SG6 em blocos | `zx81-basic-in-8k-rom-sg6.wav` / `zx81-basic-in-8k-rom-sg6.cas` | `zx81-basic-in-8k-rom-sg6-basic.wav` / `zx81-basic-in-8k-rom-sg6-basic.cas` |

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
| `zx81-basic-in-8k-rom` | `$321D` |
| `zx81-basic-in-8k-rom-basic` | `$33FB` |
| `zx81-basic-in-8k-rom-mono` | `$3240` |
| `zx81-basic-in-8k-rom-mono-basic` | `$341E` |
| `zx81-basic-in-8k-rom-sg6` | `$33C1` |
| `zx81-basic-in-8k-rom-sg6-basic` | `$359F` |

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

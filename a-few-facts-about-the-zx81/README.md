# A Few Facts About the ZX81 — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 406 da frente ZX 81 - MC 1000. No quadro,
uma pergunta sobre a máquina: o ZX81 saiu em que
ano? 1979, 1980, 1981 ou 1982? O jogador escolhe o
cartão certo entre quatro, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Watchmans Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por um capítulo
ZX81 confirmado ainda não convertido:

- **A Few Facts About the ZX81**, capítulo final de
  **Making the Most of Your ZX81**, de **Tim
  Hartnell** (Reston, **1981**), página **100**;
- o sumário da edição confere título e página; o
  tema do capítulo é fatos sobre a máquina, e o quiz
  usa fatos clássicos do ZX81: lançamento em 1981,
  RAM base de 1K, ROM BASIC de 8K, CPU Z80, tela de
  texto de 32 colunas, teclado de membrana de 40
  teclas e o pacote de expansão de RAM de 16K.

Anti-duplicado: slug `a-few-facts-about-the-zx81`,
título e fonte livro+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres (outros
capítulos do mesmo livro já convertidos são
programas distintos, de outras páginas). As irmãs
da 406 (cogitados The Nurses Apprentice, The Clerks
Apprentice e The Porters Apprentice and the Rat)
reivindicam em paralelo, sem colisão com este
substituto. A pasta reservada
`cogitado-watchmans-apprentice-rat/` foi renomeada
para `a-few-facts-about-the-zx81/` só após confirmar
que o destino estava livre.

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
- Cada rodada gira por um dos **7 temas** de fatos
  da máquina, em ciclo, com a pergunta no quadro
  (linhas 10–40): **ano** (lançamento, 1981), **RAM**
  (base de 1K), **ROM** (BASIC de 8K), **CPU** (Z80),
  **tela** (32 colunas), **teclas** (40, de membrana)
  e **expansão** (pacote de 16K).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas e distratores de erro
  comum (anos vizinhos, tamanhos vizinhos, CPUs de
  outras máquinas); **M** (ou fogo) confirma. Erro ou
  tempo esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas tela e expansão. **Cota:** 6 acertos
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um capítulo explicativo de fatos
  sobre o ZX81; virou partida solo curta: quiz de 4
  cartões sobre os fatos da máquina, 7 temas
  girando, distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente.
  Do original vêm o tema — fatos sobre o ZX81 — e o
  espírito de quadro de aula.
- As respostas foram abreviadas para caber nos
  cartões (`1981`, `1K`, `Z80`, `16K`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/a-few-facts-about-the-zx81.c`)
gera três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-few-facts-about-the-zx81.wav` / `.cas` | `a-few-facts-about-the-zx81-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-few-facts-about-the-zx81-mono.wav` / `.cas` | `a-few-facts-about-the-zx81-mono-basic.wav` / `.cas` |
| SG6 em blocos | `a-few-facts-about-the-zx81-sg6.wav` / `.cas` | `a-few-facts-about-the-zx81-sg6-basic.wav` / `.cas` |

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
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `a-few-facts-about-the-zx81` | `$2FA4` |
| `a-few-facts-about-the-zx81-basic` | `$3182` |
| `a-few-facts-about-the-zx81-mono` | `$2FC7` |
| `a-few-facts-about-the-zx81-mono-basic` | `$31A5` |
| `a-few-facts-about-the-zx81-sg6` | `$3148` |
| `a-few-facts-about-the-zx81-sg6-basic` | `$3326` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e cartões, confere que o cartão certo
  é o fato do ZX81, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de
  Q inerte, pausa, cota 10 e derrota por erros:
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

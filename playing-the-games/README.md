# Playing the Games — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 409 da frente ZX 81 - MC 1000. Digitou o
programa inteiro: e agora, qual é a ação certa para
jogar, rever, corrigir ou recomeçar? O jogador escolhe
a ação certa entre quatro cartões, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Fullers Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por uma seção
ZX81 confirmada ainda não convertida:

- **Playing the Games**, seção de **Computer
  Spacegames**, de **Daniel Isaaman e Jenny Tyler**
  (Usborne, **1982**), páginas **2–3**;
- o sumário da edição confere a seção inicial
  *About this Book* na página 2 (o primeiro jogo,
  *Starship Takeoff*, vem na página 4); conferindo o
  corpo, *Playing the Games* aparece nessa abertura,
  entre as orientações de digitar e depurar os
  programas: a listagem principal de cada programa
  roda no ZX81 (muitos cabendo em 1K), com linhas de
  conversão marcadas pelo símbolo de cada máquina, e
  para começar o jogo digita-se `RUN`.

Anti-duplicado: slug `playing-the-games`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e
tudo junto — livres (*Playing with Strings* é outro
programa, de outra fonte). Candidatos descartados:
*About this Book* e *Typing in the Programs* foram
reivindicados por irmãs da 409 em paralelo (houve
colisão inicial com `typing-in-the-programs/`, pasta
abandonada de imediato), e *Debugging Programs*
colide em variante com *Debugging Your Programs* já
convertido. As irmãs da 409 reivindicaram
`about-this-book/`, `typing-in-the-programs/` e
`slot-fruit-machines/`, sem colisão com este
substituto. A pasta reservada
`cogitado-fullers-apprentice-rat/` foi renomeada
para `playing-the-games/` só após confirmar que o
destino estava livre.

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
- Cada rodada gira por uma das **7 situações**, em
  ciclo, descritas no quadro (linhas 10–40):
  começar o jogo (`RUN`), rever o que digitou se não
  funcionou (`LIST`), jogar de novo após o `BREAK`
  (`RUN`), trocar a linha errada pelo mesmo número
  (`TROCA`), usar a linha do símbolo da sua máquina
  (`USA`), não confundir a letra O com o zero
  (`OLHA`) e apertar `ENTER` no fim da linha.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as ações embaralhadas e distratores (`NEW`, `CLS`,
  `APAGA`, `CHUTA`); **M** (ou fogo) confirma. Erro
  ou tempo esgotado custa uma vida e mostra a ação
  certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nas situações símbolo e fim de linha. **Cota:** 6
  acertos (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é uma seção explicativa sobre como
  jogar os programas do livro; virou partida solo
  curta: quiz de 4 cartões sobre a ação certa em
  cada situação, 7 situações girando, distratores,
  níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm o
  tema — jogar os programas digitados — e o espírito
  de quadro de aula.
- As ações foram abreviadas para caber nos cartões
  (`RUN`, `LIST`, `TROCA`, `USA`, `OLHA`, `ENTER`).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/playing-the-games.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `playing-the-games.wav` / `.cas` | `playing-the-games-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `playing-the-games-mono.wav` / `.cas` | `playing-the-games-mono-basic.wav` / `.cas` |
| SG6 em blocos | `playing-the-games-sg6.wav` / `.cas` | `playing-the-games-sg6-basic.wav` / `.cas` |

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
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `playing-the-games` | `$2FB2` |
| `playing-the-games-basic` | `$3190` |
| `playing-the-games-mono` | `$2FD5` |
| `playing-the-games-mono-basic` | `$31B3` |
| `playing-the-games-sg6` | `$3156` |
| `playing-the-games-sg6-basic` | `$3334` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê situação e cartões, confere que o cartão
  certo é a ação da situação, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo joystick
  1, além de Q inerte, pausa, cota 10 e derrota por
  erros:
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

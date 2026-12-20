# Toying with the Muse — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 293 da frente ZX 81 - MC 1000. A musa dita um
verso-semente sob o céu estrelado: escolha, entre quatro
cartões de palavras, aquela que rima com o fim do verso, e
feche a cota de rimas antes de perder as três vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man and His Two
Wives”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Toying with the Muse**, de **Tim Hartnell**;
- publicado em ***Making the Most of Your ZX81*** (Reston,
  **1981**), **p. 36**: o gerador de poesia a partir de
  frases-semente, com um verso novo a cada tecla.

Anti-duplicado: slug `toying-with-the-muse`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. A pasta reservada
`the-man-and-his-two-wives/` foi renomeada para
`toying-with-the-muse/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 rimas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A musa, de coroa de louros, fica no centro entre pilhas de
  livros, com estrelas no céu e uma estrela passeando no
  topo. O verso-semente aparece no alto (por exemplo,
  “BRISA LEVE”) e os quatro cartões de palavras ficam
  embaixo, sobre o pergaminho. **O/P** circula os cartões
  (a moldura vermelha marca a escolha e a linha “ESCOLHA”
  mostra a palavra) e **M** (ou fogo) confirma a rima. No
  joystick 1, esquerda/direita e o fogo fazem o mesmo.
- São **16 versos-semente** (“BRILHA A LUA”, “BATE O
  CORACAO”, “MUSA INSPIRA”...), sem repetir o verso
  anterior; só um dos quatro cartões rima com o fim do
  verso. No **fácil** há **45 s** por verso e a dica mostra
  a terminação da rima (`-EVE`); no **normal**, **30 s** e
  só as duas últimas letras (`-VE`); no **difícil**, **20 s**
  e nenhuma dica.
- Acertar vale **50 + 25 por nível + 10 por acerto da
  sequência + segundos restantes**; a sequência de rimas
  seguidas (`SEQ` no placar) aumenta o bônus. O histórico
  dos últimos 10 versos fica na cena, estrela para acerto e
  X para erro.
- Errar ou deixar o tempo esgotar custa uma vida e zera a
  sequência.
- **Cota:** 6 rimas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, rimas/cota e vidas, o verso atual
  e o tempo com a sequência e a dica (`T44 SEQ3 -EVE`).

## Adaptações declaradas

- Do original vêm a musa geradora de poesia e as
  frases-semente que produzem versos novos.
- Escolher a palavra que rima entre quatro cartões, os 16
  versos em português, a dica da terminação por nível, o
  histórico dos últimos 10 versos, relógio por verso,
  sequência com bônus, pontos, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/toying-with-the-muse.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `toying-with-the-muse.wav` / `toying-with-the-muse.cas` | `toying-with-the-muse-basic.wav` / `toying-with-the-muse-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `toying-with-the-muse-mono.wav` / `toying-with-the-muse-mono.cas` | `toying-with-the-muse-mono-basic.wav` / `toying-with-the-muse-mono-basic.cas` |
| SG6 em blocos | `toying-with-the-muse-sg6.wav` / `toying-with-the-muse-sg6.cas` | `toying-with-the-muse-sg6-basic.wav` / `toying-with-the-muse-sg6-basic.cas` |

Na CG6, céu azul da noite, musa, livros e letras amarelas,
coroa de louros e destaques vermelhos, pergaminho verde. Na
RG6, musa e cena pretas sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar e os
cartões numerados também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas; escrita na grade por `set_cell()` em
  passos simples, evitando o padrão `grid[y*20+x]` direto,
  que miscompila neste conjunto.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `toying-with-the-muse` | `$38FB` |
| `toying-with-the-muse-basic` | `$3AD9` |
| `toying-with-the-muse-mono` | `$3885` |
| `toying-with-the-muse-mono-basic` | `$3A63` |
| `toying-with-the-muse-sg6` | `$3497` |
| `toying-with-the-muse-sg6-basic` | `$3675` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  cartão certo, erra uma rima conferindo vida e evento,
  fecha a cota de 6 rimas pelo teclado (com vida extra na
  metade e histórico na cena), deixa o tempo esgotar, além
  de pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.

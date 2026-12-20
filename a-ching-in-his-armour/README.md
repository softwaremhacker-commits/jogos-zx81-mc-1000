# A Ching in his Armour — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 294 da frente ZX 81 - MC 1000. O oráculo de
armadura mostra o hexagrama do dia por alguns segundos:
memorize as seis linhas e repita de baixo para cima,
escolhendo entre INTEIRA e PARTIDA, até fechar a cota de
hexagramas sem perder as três vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Prophet”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por uma listagem ZX81
confirmada ainda não convertida:

- **A Ching in his Armour**, de **Tim Hartnell**;
- publicado em ***Making the Most of Your ZX81*** (Reston,
  **1981**), **pp. 76–77** (sumário, p. 76): a partir do
  nome e do sobrenome do consulente, o programa lança o
  hexagrama do dia — seis linhas, inteiras ou partidas — e
  um número da sorte, para consultar o I Ching pela
  interpretação.

Anti-duplicado: slug `a-ching-in-his-armour`, título e fonte
livro+ano+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. O *I Ching* da sequência 36
(Cassette One, método das três moedas) é outro programa, sem
colisão de título, slug ou fonte. A pasta reservada
`the-prophet/` foi renomeada para `a-ching-in-his-armour/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 hexagramas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A armadura de pluma vermelha fica no centro do templo,
  entre o hexagrama à esquerda e as velas do altar à
  direita, com estrelas e o histórico das últimas linhas no
  topo. Cada rodada, o oráculo mostra o hexagrama inteiro
  (“MEMORIZE!”) e depois o esconde, deixando só as linhas
  já respondidas e a marca da linha atual.
- Repita as linhas **de baixo para cima** (linha 1 a 6):
  **O/P** circula entre os cartões **INTEIRA** e **PARTIDA**
  (a moldura vermelha marca a escolha e a linha “ESCOLHA”
  mostra o cartão) e **M** (ou fogo) confirma. No joystick
  1, esquerda/direita e o fogo fazem o mesmo.
- No **fácil**, o hexagrama fica **6 s** à vista e cada
  linha tem **20 s**; no **normal**, **4 s** e **15 s**; no
  **difícil**, **2,5 s** e **10 s**.
- Acertar uma linha vale **25 + 15 por nível + 5 por acerto
  da sequência + tempo restante/60**; a sequência (`SEQ` no
  placar) aumenta o bônus. Fechar as seis linhas fecha o
  hexagrama e rende **50 + o número da sorte** (1 a 64,
  mostrado na tela ao fechar), como no original.
- Errar uma linha ou deixar o tempo esgotar custa uma vida,
  zera a sequência e avança para a linha seguinte — o
  hexagrama ainda fecha ao fim das seis linhas, se restarem
  vidas.
- **Cota:** 4 hexagramas (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, hexagramas/cota e vidas, a linha
  atual e o tempo com a sequência (`T19 SEQ7`).

## Adaptações declaradas

- Do original vêm o hexagrama do dia de seis linhas
  inteiras/partidas e o número da sorte ao fim da consulta.
- Memorizar o hexagrama e repeti-lo linha a linha entre dois
  cartões, o tempo de exibição e o relógio por linha por
  nível, sequência com bônus, histórico das últimas 10
  linhas, pontos, vidas, cota e bônus são acréscimos do
  padrão da frente. O nome do consulente, que no original
  semeia o lançamento, não é pedido nesta versão.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/a-ching-in-his-armour.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-ching-in-his-armour.wav` / `a-ching-in-his-armour.cas` | `a-ching-in-his-armour-basic.wav` / `a-ching-in-his-armour-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-ching-in-his-armour-mono.wav` / `a-ching-in-his-armour-mono.cas` | `a-ching-in-his-armour-mono-basic.wav` / `a-ching-in-his-armour-mono-basic.cas` |
| SG6 em blocos | `a-ching-in-his-armour-sg6.wav` / `a-ching-in-his-armour-sg6.cas` | `a-ching-in-his-armour-sg6-basic.wav` / `a-ching-in-his-armour-sg6-basic.cas` |

Na CG6, céu azul da noite, hexagrama, armadura, velas e
cartões amarelos, pluma e destaques vermelhos, altar verde.
Na RG6, cena preta sobre fundo branco. Na SG6, os mesmos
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
| `a-ching-in-his-armour` | `$39B9` |
| `a-ching-in-his-armour-basic` | `$3B97` |
| `a-ching-in-his-armour-mono` | `$3938` |
| `a-ching-in-his-armour-mono-basic` | `$3B16` |
| `a-ching-in-his-armour-sg6` | `$3513` |
| `a-ching-in-his-armour-sg6-basic` | `$36F1` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  cartão certo, erra uma linha conferindo vida e evento,
  fecha a cota de 4 hexagramas pelo teclado (com vida extra
  na metade e histórico na cena), deixa o tempo esgotar,
  além de pausa, cota 6, nível difícil e derrota pelo
  joystick 1:
  - CG6: **126/126**;
  - RG6: **127/127** (checagem extra preto sobre branco);
  - SG6: **126/126**.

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

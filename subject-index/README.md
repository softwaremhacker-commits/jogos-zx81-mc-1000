# Subject Index — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 324 da frente ZX 81 - MC 1000. O fichário guarda
artigos de revistas: a busca mostra a chave — as primeiras
letras do título — e a revista; ache a ficha certa entre
quatro antes que o relógio acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bull and the
Calf”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Subject Index**, de **Julian Moss**, type-in **ZX81 16K**;
- revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **41**;
- o corpo da edição confere a mecânica: mini banco de dados
  ZX81 para índice de artigos de revistas e livros, com menu
  de adicionar, apagar a última entrada, listar, buscar e
  sair; cada registro pede título do artigo, nome da
  publicação, data e página; a busca é por palavra-chave e
  funciona também só pelas primeiras letras do título; até
  cerca de 350 itens em 16K.

Anti-duplicado: slug `subject-index`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Cover the Box (é o Shut the Box já convertido),
Clearance e Re-number (Spectrum no corpo da edição), Ol'
Faithful e Stopwatch (ZX80), Fire Brigade (é o Fire Escape
já convertido), Word Puzzler (caça-palavras já convertido),
Adding Machine (total corrido, colide com Bank Statement) e
Quadratic Equations/Renumber (reivindicados por outros
conversores da sequência 324). A pasta reservada
`cogitado-bull-calf/` foi renomeada para `subject-index/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fichas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada busca mostra **CHAVE** (as primeiras letras do título)
  e **REV** (a revista alvo: Sinclair, Compute, Jogos ou
  Ciência). Embaixo, **quatro fichas** com título de 4 letras
  colado no código de 2 letras da revista (ex.: `LUARJO` =
  título LUAR, revista Jogos; códigos SI/CO/JO/CI). Só uma
  ficha casa a chave **e** a revista. **O/P** e **A/Z** movem
  o cursor e **M** (ou fogo) confirma. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Nível fácil:** chave de 3 letras, 30 s por busca.
  **Normal:** chave de 2 letras, 25 s. **Difícil:** chave de
  1 letra só — a revista decide entre as parecidas —, 20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  ficha certa (“ERA …”).
- O **arquivista** cruza o topo de tempos em tempos (aviso
  “ARQUIVO VEM!”); se chegar à mesa antes da sua resposta,
  rouba **5 s** do relógio.
- **Cota:** 6 fichas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fichas/cota e vidas; as linhas de
  informação mostram a chave e a revista da busca.

## Adaptações declaradas

- O utilitário original vira jogo: o menu
  adicionar/apagar/listar/buscar/sair vira a busca cronometrada
  da ficha certa entre quatro, com títulos e revistas próprios
  em português. Do original vêm o índice de artigos, o registro
  com título e publicação e a busca pelas primeiras letras do
  título.
- Níveis pela largura da chave, cota, vidas, pontos, bônus e o
  arquivista que rouba tempo são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/subject-index.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `subject-index.wav` / `subject-index.cas` | `subject-index-basic.wav` / `subject-index-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `subject-index-mono.wav` / `subject-index-mono.cas` | `subject-index-mono-basic.wav` / `subject-index-mono-basic.cas` |
| SG6 em blocos | `subject-index-sg6.wav` / `subject-index-sg6.cas` | `subject-index-sg6-basic.wav` / `subject-index-sg6-basic.cas` |

Na CG6, sala azul, fichário e textos amarelos, gavetas e
destaques vermelhos, estante e chão verdes. Na RG6, desenhos
pretos sobre fundo branco, com as gavetas em branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `subject-index` | `$356B` |
| `subject-index-basic` | `$3749` |
| `subject-index-mono` | `$351C` |
| `subject-index-mono-basic` | `$36FA` |
| `subject-index-sg6` | `$34FE` |
| `subject-index-sg6-basic` | `$36DC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor e ficha certa, fecha a cota de 6 fichas pelo teclado
  (com erro, metade com vida extra e o arquivista roubando
  tempo), tempo esgotado, pausa, cota 10, nível difícil com
  chave de 1 letra e derrota pelo joystick 1:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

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

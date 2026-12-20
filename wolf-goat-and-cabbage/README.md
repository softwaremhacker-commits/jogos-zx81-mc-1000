# The Wolf, the Goat and the Cabbage — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 276 da frente ZX 81 - MC 1000. O enigma clássico do
rio: leve o lobo, a cabra e o repolho para a outra margem num
barco que só carrega um de cada vez — sem deixar o lobo sozinho
com a cabra, nem a cabra sozinha com o repolho.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolf and the
Goat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. O que existe
para o ZX81 é o enigma do rio, de título distinto. Pela regra
de troca da frente, o cogitado foi substituído por esse type-in
ZX81 confirmado ainda não convertido:

- **The Wolf, the Goat and the Cabbage**, de **Ian Stewart e
  Robin Jones**, type-in **ZX81** (4K ou mais);
- livro ***Computer Puzzles for Spectrum & ZX81*** (**Shiva
  Publishing, 1982**), capítulo 1, página **5** — a maioria dos
  programas do livro vem em duas versões, a primeira para o
  ZX81 e a segunda para o Spectrum; esta conversão segue a
  versão ZX81;
- a descrição pública confirma: o programa desenha o rio, o
  barco e o Lobo, a Cabra e o Repolho (pelas iniciais) na
  margem; a cada etapa o jogador diz o que tira e o que põe no
  barco, ele atravessa e logo se descobre se a escolha foi boa
  — quem fica sozinho com quem o come, é comido.

Anti-duplicado: slug `wolf-goat-and-cabbage`, título, variantes
com e sem hífen e a fonte livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/` —
livres. A pasta reservada `the-wolf-and-the-goat/` foi renomeada
para `wolf-goat-and-cabbage/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 travessias completas), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** (ou A/Z) move o cursor entre as quatro opções da
  fileira inferior — **lobo, cabra, repolho ou barco vazio** —
  e **M** (ou fogo) atravessa o rio com a escolha. No joystick
  1, esquerda/direita escolhem e o fogo atravessa. Escolher
  quem não está na margem do barco só avisa (“NAO ESTA AQUI!”)
  e não gasta viagem.
- O barco leva o barqueiro e **um** passageiro por viagem. Ao
  partir, a margem que fica sem o barqueiro é conferida: lobo
  com cabra come a cabra; cabra com repolho come o repolho —
  e isso custa uma vida. A solução mínima tem 7 viagens.
- As viagens são limitadas pelo nível: **fácil 12, normal 10,
  difícil 8**. Esgotar as viagens sem completar também custa
  uma vida. Cada viagem segura vale **+10**; completar a
  travessia vale **+100** mais **+10 por viagem restante**.
- Cada rodada alterna a margem de partida (ida e volta) e
  embaralha a ordem dos três nas margens.
- **Cota:** 4 travessias completas (padrão) ou 6. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, travessias/cota e vidas, com a barra
  e a linha `CABRA VIAG 5` indicando a escolha atual e as
  viagens restantes.

## Adaptações declaradas

- O cursor de opções, a animação da travessia, o limite de
  viagens por nível, a alternância de margem, a ordem
  embaralhada, níveis, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente; do original vêm o rio com as
  duas margens, o barco de um passageiro, a escolha do que
  levar (inclusive vazio) e a regra de quem come quem na
  margem sem o barqueiro.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/wolf-goat-and-cabbage.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `wolf-goat-and-cabbage.wav` / `wolf-goat-and-cabbage.cas` | `wolf-goat-and-cabbage-basic.wav` / `wolf-goat-and-cabbage-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `wolf-goat-and-cabbage-mono.wav` / `wolf-goat-and-cabbage-mono.cas` | `wolf-goat-and-cabbage-mono-basic.wav` / `wolf-goat-and-cabbage-mono-basic.cas` |
| SG6 em blocos | `wolf-goat-and-cabbage-sg6.wav` / `wolf-goat-and-cabbage-sg6.cas` | `wolf-goat-and-cabbage-sg6-basic.wav` / `wolf-goat-and-cabbage-sg6-basic.cas` |

Na CG6, rio azul, margens verdes, lobo vermelho, cabra e barco
amarelos e repolho verde com miolo amarelo. Na RG6, desenhos
pretos sobre fundo branco, com as margens marcadas por linhas e
ondinhas no rio. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `wolf-goat-and-cabbage` | `$3193` |
| `wolf-goat-and-cabbage-basic` | `$3371` |
| `wolf-goat-and-cabbage-mono` | `$3220` |
| `wolf-goat-and-cabbage-mono-basic` | `$33FE` |
| `wolf-goat-and-cabbage-sg6` | `$2F64` |
| `wolf-goat-and-cabbage-sg6-basic` | `$3142` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que resolve
  o enigma na sequência clássica (cabra, vazio, lobo, cabra
  volta, repolho, vazio, cabra), testa a morte levando o lobo
  primeiro, a escolha inválida, o esgotamento das viagens, a
  cota completa pelo teclado e uma travessia pelo joystick 1,
  além de pausa, cota 6 e derrota:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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

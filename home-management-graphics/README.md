# Home Management Graphics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 376 da frente ZX 81 - MC 1000. A casa fechou o
mês e o gráfico de barras mostra os gastos: aluguel,
mercado, luz e lazer, nesta ordem. Responda qual foi o
maior, o menor ou o segundo maior gasto antes que o
cobrador cruze o jardim e roube seu tempo. Acertar a cota
de meses deixa a casa em ordem.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Queen and the
Rat"** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Home Management Graphics**, type-in **ZX81** doméstico
  de A. G. Cameron;
- publicado na ***ZX Computing***, **fevereiro/março de
  1986**, **p. 79** (índice de type-ins da revista:
  doméstico, ZX81, BASIC).

Anti-duplicado: slug `home-management-graphics`, título e
fonte (revista + edição + página) foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen e tudo junto — livres
(**Personal Money Management**, de outra fonte, é jogo
distinto). Candidatos descartados: **Calculating VAT**
(ZX Computing, outubro/novembro de 1982, p. 113) colidiria
com **VAT** já convertido, **Circle** (agosto/setembro de
1984, p. 101) com **The Circle Game**, **Ghost Hunt** com
o já convertido de mesmo nome e **Getting Primed** com
**Prime Numbers**. A pasta reservada `cogitado-queen-rat/`
foi renomeada para `home-management-graphics/` só após
confirmar que o destino não existia; nenhum outro
conversor da sequência 376 reivindicou o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 meses), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra a casa, o **gráfico de 4 barras** dos
  gastos do mês — da esquerda para a direita: **aluguel,
  mercado, luz e lazer** —, o morador andando no jardim, a
  pergunta (**MAIOR GASTO?**, **MENOR GASTO?** ou **2O
  MAIOR GASTO?**) e o tempo, com **quatro cartões** embaixo
  na mesma ordem das barras (ALUG, MERC, LUZ, LAZER).
  **O/P** e **A/Z** movem o cursor entre os cartões e **M**
  (ou fogo) confirma. No joystick 1, as direções e o fogo
  fazem o mesmo.
- **Nível fácil:** barras bem diferentes (alturas 1, 3, 5
  e 7), só maior/menor, 30 s por mês. **Normal:** alturas
  2, 4, 5 e 7, entra o segundo maior, 25 s. **Difícil:**
  alturas vizinhas 4, 5, 6 e 7 e a pergunta piscando,
  20 s.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra a
  categoria certa ("ERA …").
- O **cobrador** cruza o topo de tempos em tempos (aviso
  "COBRADOR VEM!"); se chegar à casa antes da sua
  resposta, rouba **5 s** do relógio.
- **Cota:** 6 meses (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante — casa em ordem.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, meses/cota e vidas, a pergunta e
  o tempo.

## Adaptações declaradas

- Do original vêm o título, o tema doméstico e a ideia de
  gráficos da administração da casa na plataforma ZX81. O
  utilitário virou jogo de leitura de gráfico: barras de
  quatro categorias de gasto, pergunta de maior/menor/
  segundo maior, cartões de resposta, cobrador que rouba
  tempo, relógio por mês, pontos, vidas, cota e bônus são
  recriação/adaptação declarada no padrão da frente, com
  desenhos e textos próprios em pt-BR sem acentos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/home-management-graphics.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `home-management-graphics.wav` / `.cas` | `home-management-graphics-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `home-management-graphics-mono.wav` / `.cas` | `home-management-graphics-mono-basic.wav` / `.cas` |
| SG6 em blocos | `home-management-graphics-sg6.wav` / `.cas` | `home-management-graphics-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, casa e cartões amarelos, barras
coloridas, cobrador e cursor vermelhos, jardim verde. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos e os cartões em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `home-management-graphics` | `$3472` |
| `home-management-graphics-basic` | `$3650` |
| `home-management-graphics-mono` | `$3401` |
| `home-management-graphics-mono-basic` | `$35DF` |
| `home-management-graphics-sg6` | `$3405` |
| `home-management-graphics-sg6-basic` | `$35E3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere a faixa da pergunta em cada
  nível, espera o cobrador cruzar e roubar tempo, acerta e
  erra de propósito, fecha a cota de 6 meses pelo teclado,
  deixa o tempo esgotar, além de pausa, cota 10, nível
  difícil e derrota pelo joystick 1:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre branco);
  - SG6: **104/104**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

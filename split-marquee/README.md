# Split Marquee — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 608 da frente ZX 81 - MC 1000, fila A. A frase
vem dividida ao meio e fora do lugar: deslize as metades
até o centro e fixe o letreiro.

## Origem e troca declarada

O cogitado reservado da sequência era **“Montrosemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem
jogo localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81/TS1000 confirmado ainda
não convertido:

- **Split Marquee**, type-in da revista
  ***Synchro-Sette***, **vol. 2, nº 5, maio de 1983**,
  página **14** (revista de assinatura para Sinclair
  ZX-81 / TS-1000; no sumário, “Split Marquee — Special
  Effects”);
- o corpo da edição confere a mecânica: são **duas
  versões** de letreiro que desliza — a mensagem, de até
  32 caracteres por linha, é **dividida ao meio** e as
  duas metades se abrem a partir do **centro** da linha
  10 até formar a frase inteira centrada; a versão 2
  mostra “THE SPLIT MOVING MARQUEE” e aceita quantas
  linhas o usuário quiser, sem passar de 32 caracteres.
  Não é Spectrum nem ZX80.

Anti-duplicado: slug `split-marquee`, título, variantes
com e sem hífen (`splitmarquee`,
`the-split-moving-marquee`, `marquee`) e fonte
revista+edição+página foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidatos descartados por já
convertidos incluem The ZX Stock Exchange, ZX Maze, Alien
Treasure, Meteors, Brick Buster e Quick Draw. A pasta
reservada `cogitado-montrosemen-apprentice-rat/` foi
renomeada para `split-marquee/` logo após confirmar que o
destino não existia, com reconferência das sequências 607
e 608 antes de finalizar (a colisão `short-route/` entre
607/608 é de outros conversores; esta pasta não é nenhuma
das duas).

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 letreiros), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **frase de 10 letras** aparece dividida ao meio, com
  as metades deslizadas para fora do lugar entre duas
  fileiras de lâmpadas, e uma **dica** de categoria.
  **O/P** (ou esquerda/direita do joystick 1) desliza a
  metade escolhida, **A** escolhe a metade esquerda e
  **Z** a direita (cima/baixo no joystick; a escolhida
  vem sublinhada) e **M** (ou fogo) **fixa** o letreiro:
  só vale com as duas metades juntas no centro.
- Fixar fora do centro gasta uma **tentativa**; sem
  tentativas ou sem tempo, perde uma vida e o letreiro se
  monta revelado. Parado, o letreiro **deriva**: uma
  metade escorrega para longe do centro de tempos em
  tempos — mexer segura a deriva.
- Acerto vale **100** mais o **tempo restante** em
  segundos e mais **20 por tentativa** que sobrou.
- Nível (A): tentativas 4/3/3, tempo 60/45/30 s e deriva
  a cada 8/6/4 s conforme fácil/normal/difícil.
- **Cota:** 6 letreiros (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, letreiros/cota e vidas; as
  linhas de informação mostram letreiro e tempo
  (`LETREIRO 1 55S`), a metade escolhida, as tentativas
  (`TENTATIVAS XX--`) e a dica.

## Adaptações declaradas

- Do original vêm a frase dividida ao meio, as metades
  deslizando a partir do centro e o letreiro centrado na
  linha. O mostrador vira jogo: as metades começam fora
  do lugar e o jogador as desliza de volta e fixa; a
  mensagem digitada pelo usuário vira um banco de 24
  frases em português de 10 letras com dica de categoria;
  tentativas, tempo, deriva, níveis, vidas, cota, pontos
  e bônus são acréscimos do padrão da frente para partida
  solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/split-marquee.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `split-marquee.wav` / `split-marquee.cas` | `split-marquee-basic.wav` / `split-marquee-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `split-marquee-mono.wav` / `split-marquee-mono.cas` | `split-marquee-mono-basic.wav` / `split-marquee-mono-basic.cas` |
| SG6 em blocos | `split-marquee-sg6.wav` / `split-marquee-sg6.cas` | `split-marquee-sg6-basic.wav` / `split-marquee-sg6-basic.cas` |

Na CG6, fundo azul, letreiro e textos em amarelo, metade
escolhida e informações em vermelho, lâmpadas amarelas e
vermelhas piscando. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só a faixa do letreiro, as
  lâmpadas e as linhas alteradas são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `split-marquee` | `$3013` |
| `split-marquee-basic` | `$31F1` |
| `split-marquee-mono` | `$3028` |
| `split-marquee-mono-basic` | `$3206` |
| `split-marquee-sg6` | `$312F` |
| `split-marquee-sg6-basic` | `$330D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  os desvios das metades e as desliza até o centro —
  fecha a cota de 6 letreiros pelo teclado e um letreiro
  pelo joystick 1, além de fixar errado gastando
  tentativa, troca de metade, pausa, cota 10 e derrota
  zerando as tentativas:
  - CG6: **95/95**;
  - RG6: **96/96** (checagem extra preto sobre branco);
  - SG6: **95/95**.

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

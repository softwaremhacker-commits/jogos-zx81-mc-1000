# Mini Bingo — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 553 da frente ZX 81 - MC 1000. Quatro
cartelas de 10 números, chamadas embaralhadas: marque
o seu número antes da próxima chamada e feche a
cartela antes das três da CPU.

## Origem e troca declarada

O cogitado reservado da sequência era **“Woodburnmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Mini Bingo**, de **R. C. Luxton**, type-in ZX81
  na revista *ZX Computing*, dezembro de 1984/janeiro
  de 1985, p. 47;
- o corpo da edição foi conferido: os números são
  “chamados” pelo ZX81, são 4 cartelas com 10 números
  únicos de 1 a 99, o número chamado é apagado da
  cartela e a primeira cartela toda apagada vence,
  com a contagem das chamadas; programa de cerca de
  4K de RAM — não é Spectrum nem ZX80.

Anti-duplicado: slug `mini-bingo`, título, variantes
com e sem hífen (`minibingo`) e fonte+edição+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da
sequência 553 (Hubbardmen, Gervaismen e Mountangelmen
Apprentice Rat) — livres. O `Bingo` já convertido é
outro programa. A pasta reservada
`cogitado-woodburnmen-apprentice-rat/` foi renomeada
para `mini-bingo/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do type-in, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo de cada chamada: 8, 6 ou
  4 segundos), **B** alterna a cota (2 ou 3 cartelas
  vencidas), **H** abre a ajuda com um exemplo, e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle,
  sem misturar.
- Cada rodada sorteia **40 números únicos de 1 a 99**,
  10 para a sua cartela e 10 para cada uma das 3
  cartelas da CPU, e as chamadas saem embaralhadas. A
  tela mostra o número chamado e de quem ele é: se for
  seu (“SEU!”), mova o cursor com **O/P/A/Z** (ou as
  direções do joystick 1) até ele na sua cartela e
  marque com **M** (ou fogo) antes de o tempo da
  chamada acabar; marcado vira **XX** e vale 50 pontos
  mais bônus de tempo e de sequência. Se o número não
  for seu, **M** passa logo para a próxima chamada.
  Marcar número errado, ou deixar o seu passar sem
  marcar, custa uma vida (o número apaga mesmo assim).
  As cartelas da CPU apagam sozinhas, mas a CPU se
  distrai: em 1 de cada 4 chamadas ela não apaga o
  número dela. Fechar a sua cartela primeiro vence a
  rodada (200 pontos mais bônus pelas chamadas que
  sobraram); se uma CPU fechar antes, custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, cartelas vencidas/cota e
  vidas; a linha de informação mostra rodada, chamada
  e tempo restante da chamada.

## Adaptações declaradas

- No original, os 4 jogadores só olham: o computador
  chama e apaga tudo sozinho. Aqui você fica com 1
  cartela e marca o seu número com cursor e botão
  contra o relógio da chamada; as outras 3 viraram
  cartelas da CPU, resumidas pelo “FALTAM n”. Para a
  partida solo não ser decidida no sorteio (sem isso,
  alguma CPU fecharia primeiro em cerca de 3 de cada 4
  rodadas), a CPU distraída não apaga o número dela em
  1 de cada 4 chamadas.
- Níveis, cota 2/3, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo
  curta. Do original vêm as 4 cartelas de 10 números
  únicos de 1 a 99, as chamadas embaralhadas dos 40
  números, o apagar da cartela e a vitória de quem
  fecha primeiro.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/mini-bingo.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mini-bingo.wav` / `mini-bingo.cas` | `mini-bingo-basic.wav` / `mini-bingo-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mini-bingo-mono.wav` / `mini-bingo-mono.cas` | `mini-bingo-mono-basic.wav` / `mini-bingo-mono-basic.cas` |
| SG6 em blocos | `mini-bingo-sg6.wav` / `mini-bingo-sg6.cas` | `mini-bingo-sg6-basic.wav` / `mini-bingo-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `mini-bingo` | `$3485` |
| `mini-bingo-basic` | `$3663` |
| `mini-bingo-mono` | `$34A8` |
| `mini-bingo-mono-basic` | `$3686` |
| `mini-bingo-sg6` | `$3629` |
| `mini-bingo-sg6-basic` | `$3807` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere as
  4 cartelas de 10 números únicos de 1 a 99, as 40
  chamadas embaralhadas, o dono e a posição de cada
  número chamado e os “FALTAM” das CPUs, joga pelo
  teclado marcando e passando chamadas até cumprir a
  cota de 2 cartelas (com vida extra na metade), testa
  pausa/R/T, cota 3, Q inerte, e pelo joystick 1 marca
  um número e depois erra de propósito até perder as
  vidas:
  - CG6: **81/81**;
  - RG6: **82/82** (checagem extra preto sobre branco);
  - SG6: **81/81**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

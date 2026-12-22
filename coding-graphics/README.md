# Coding Graphics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 363 da frente ZX 81 - MC 1000. Um caractere
ampliado para pintar célula a célula, decodificando o
código numérico de cada linha antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bear and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Coding Graphics**, de **P Greenwood**, type-in
  **ZX81** (utilitário BASIC com código de máquina);
- revista ***ZX Computing***, edição de
  **dezembro de 1983/janeiro de 1984**, página **158**;
- o sumário da edição confere a proposta: com um toque de
  código de máquina, aumentar o tamanho do caractere com
  esse utilitário ZX81.

Anti-duplicado: slug `coding-graphics`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Graphics
Toolkit, já convertido, é outro programa, de outra fonte).
A pasta reservada `cogitado-bear-mouse/` foi renomeada para
`coding-graphics/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do sumário, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 glifos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada sorteia uma letra ou algarismo e mostra o
  **código das 5 linhas** do glifo 3×5 (ex.: `COD
  5-5-7-5-5`). O código de cada linha é a soma dos bits
  **4-2-1**: código 5 = 101, ou seja, células da esquerda e
  da direita pintadas e a do meio vazia.
- **O/P** e **A/Z** movem o cursor pela grade ampliada
  3×5 e **M** (ou fogo) pinta/apaga a célula. No joystick
  1, as direções e o fogo fazem o mesmo. A linha de
  mensagem mostra a linha e o código sob o cursor (ex.:
  `LINHA 2 COD 5`).
- **Fácil:** a letra é revelada, com prévia pequena do
  glifo à direita e os pinos do código à esquerda; 90
  segundos por glifo. **Normal:** só os códigos, com 2
  células de ruído já ligadas para corrigir; 75 segundos.
  **Difícil:** 4 células de ruído; 60 segundos.
- Ligar uma **célula errada custa 5 segundos**. A primeira
  pintura de cada célula certa vale 10 pontos; completar
  o glifo exatamente vale 100 mais 2 por segundo restante.
  Estourar o tempo custa uma vida.
- **Cota:** 6 glifos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, glifos/cota e vidas; as linhas
  de informação mostram o glifo e o tempo (`GLIFO H T89`,
  ou `GLIFO ?` no normal/difícil) e os códigos das linhas.

## Adaptações declaradas

- O original é um **utilitário** para aumentar o tamanho
  do caractere; aqui ele virou jogo de pintar o caractere
  ampliado a partir do código de cada linha, com níveis,
  ruído inicial, tempo, vidas, cota, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm o caractere grande em blocos e a ideia
  de codificar o desenho.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/coding-graphics.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `coding-graphics.wav` / `coding-graphics.cas` | `coding-graphics-basic.wav` / `coding-graphics-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `coding-graphics-mono.wav` / `coding-graphics-mono.cas` | `coding-graphics-mono-basic.wav` / `coding-graphics-mono-basic.cas` |
| SG6 em blocos | `coding-graphics-sg6.wav` / `coding-graphics-sg6.cas` | `coding-graphics-sg6-basic.wav` / `coding-graphics-sg6-basic.cas` |

Na CG6, fundo azul, moldura e prévia amarelas, células
pintadas e pinos vermelhos, pontos das células vazias
verdes. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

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
| `coding-graphics` | `$34E9` |
| `coding-graphics-basic` | `$36C7` |
| `coding-graphics-mono` | `$34A7` |
| `coding-graphics-mono-basic` | `$3685` |
| `coding-graphics-sg6` | `$358E` |
| `coding-graphics-sg6-basic` | `$376C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto pintor
  que lê alvo e grade, navega célula a célula e completa a
  cota de 6 glifos pelo teclado e um glifo pelo joystick 1,
  além de código 4-2-1 conferido bit a bit, célula errada
  custando 5s, ruído inicial do normal, pausa, cota 10 e
  derrota drenando o tempo com células erradas:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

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

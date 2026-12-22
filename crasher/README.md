# Crasher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 355 da frente ZX 81 - MC 1000 (conversões de jogos
do Sinclair ZX81 para o CCE MC-1000).

## Origem e troca declarada

O cogitado desta sequência era **"The Lamb and the Dog"**
(fábula de Esopo). A busca não encontrou edição ZX81/TS1000
confirmada desse título — é só a fábula. Pela regra de
troca, foi convertido um type-in ZX81 confirmado ainda não
convertido:

**Crasher**, de **Dilwyn Jones**, publicado na revista
**ZX Computing, edição de dezembro de 1982/janeiro de 1983,
páginas 91–92**, na seção "Starting off at the sharp end"
do corpo da edição (conferido no exemplar digitalizado,
sob o cabeçalho "ZX81 GAMES"). Na descrição da revista: a
nave "V" está à deriva no espaço e o objetivo é limpar o
máximo de detritos-caractere, sobretudo os de CODE alto —
as letras valem mais, depois os números e assim por
diante; os caracteres invertidos, mutados pela radiação
solar, não valem nada e devem ser ignorados; as teclas 5
e 8 dirigem para a esquerda e para a direita, a tela rola
para cima com um caractere novo na base (código de 1 a 63,
com cerca de 1 em 5 de chance de vir invertido) e
pontua-se ao bater no detrito logo à frente da nave,
numa partida de 100 unidades de tempo. A própria revista
sugere uma linha opcional que encerra o programa ao bater
num detrito mutado.

Nenhuma ROM, código, arte ou listagem do original foi
copiada: a mecânica foi recriada a partir do título e da
descrição pública da revista, com as adaptações declaradas
abaixo.

### Anti-duplicado

Título e slug `crasher` conferidos livres no catálogo do
conjunto, em `repo/` e em todas as `sequencia-*/`,
incluindo variantes de grafia e a fonte
revista+edição+página. **Crash** (Michael Orwin, Cassette
Two), já convertido, é outro jogo. Candidatos descartados
na conferência do corpo das edições: Earth Attack e
Leprechaun's Gold são Spectrum (ZX Computing, out/nov e
jun/jul 1983); Air Raid já estava convertido de outra
fonte; Three Dimensional Cubes, VAT e Checkbook Balance
já convertidos cobrem os candidatos vizinhos da mesma
lista de type-ins.

## Como jogar

A nave "V" fica no meio da tela, à deriva, e o espaço
passa rolando para cima: detritos-caractere nascem na base
e sobem em sua direção. Alinhe a nave com um detrito para
bater nele logo à frente e recolhê-lo, somando o valor do
seu CODE — letras valem 38–63, números 28–37 e símbolos
1–27. Os detritos invertidos (vermelhos, com o caractere
em amarelo) foram mutados pela radiação: bater num deles
custa uma vida.

- **O/P** (ou joystick 1: esquerda/direita) dirige a nave,
  como as teclas 5/8 do original.
- **M** (ou fogo do joystick) dispara o pulso: limpa os
  detritos das fileiras à frente da nave, 3 por tentativa.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- No título, **A** escolhe o nível (fácil/normal/difícil —
  muda o ritmo da rolagem e a frequência dos invertidos,
  de 1/6 a 1/4; no difícil às vezes nascem dois detritos
  de uma vez), **B** a cota (**25 ou 40 detritos**), **H**
  abre a ajuda. Quem começa escolhe o controle:
  **ENTER/M/espaço** joga no teclado, **9/Y/1/I/Q** no
  joystick 1, sem misturar.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, detritos/cota e vidas; as linhas
  de informação mostram o valor do último detrito e os
  passos da rolagem (`VALOR 22 PASSO 6`) e os pulsos e a
  frequência de mutados (`PULSO 2 MUT 1/6`).

## Adaptações declaradas

- Do original vêm a nave "V" à deriva, a rolagem para cima
  com caractere novo na base, o valor pelo CODE (letras
  valendo mais), os invertidos mutados por radiação, a
  direção por duas teclas e o ponto ao bater no detrito
  logo à frente.
- Bater no invertido custa uma vida: é a linha opcional
  sugerida na própria revista, adaptada ao padrão de vidas
  da frente. A duração de 100 unidades virou a cota de
  25/40 detritos.
- Pulso com M/fogo, níveis, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/crasher.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `crasher.wav` / `crasher.cas` | `crasher-basic.wav` / `crasher-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `crasher-mono.wav` / `crasher-mono.cas` | `crasher-mono-basic.wav` / `crasher-mono-basic.cas` |
| SG6 em blocos | `crasher-sg6.wav` / `crasher-sg6.cas` | `crasher-sg6-basic.wav` / `crasher-sg6-basic.cas` |

Na CG6, espaço azul, nave e letras amarelas, números e
estrelas verdes, símbolos e invertidos vermelhos (estes
com o caractere em amarelo sobre o bloco vermelho). Na
RG6, desenhos pretos sobre fundo branco, com o invertido
em bloco preto e caractere branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos; os detritos viram sinais por tipo (letra,
número, símbolo, invertido).

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas, e só nos quadros em que algo muda
  (rolagem, direção, batida, pulso).
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `crasher` | `$35BB` |
| `crasher-basic` | `$3799` |
| `crasher-mono` | `$355F` |
| `crasher-mono-basic` | `$373D` |
| `crasher-sg6` | `$36EC` |
| `crasher-sg6-basic` | `$38CA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição da nave e detritos na grade, escolhe a coluna do
  detrito normal alcançável desviando dos invertidos e
  fecha a cota de 25 detritos pelo teclado, além de
  direção, pulso, Q inerte, metade com vida extra, pausa/
  R/T, cota 40, joystick 1 (incluindo o "baixo", 3
  detritos e pulso) e derrota caçando os invertidos até
  zerar as vidas:
  - CG6: **85/85**;
  - RG6: **86/86** (checagem extra preto sobre branco);
  - SG6: **85/85**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

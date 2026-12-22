# Alien Gunner — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 565 da frente ZX 81 - MC 1000. Galeria de tiro:
a mira varre a base sozinha e você dispara na coluna do
alien — quanto mais alta a fileira dele, mais pontos.

## Origem e troca declarada

O cogitado reservado da sequência era **“Arlingtonmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Alien Gunner**, programa para **ZX81/TS1000** do acervo
  **Timex/Sinclair Computers** (data registrada como 198x);
- a descrição pública do acervo confere a mecânica: galeria
  de tiro de **15 tiros**, mira que varre a fileira de baixo
  e tecla que dispara a bala que sobe na coluna; o alien
  fica em posição aleatória numa de **quatro fileiras**,
  valendo **1000/500/250/100** pontos de cima para baixo;
  errar mantém o mesmo alien para o tiro seguinte e cada
  tiro apaga um ponto da barra de munição — não é Spectrum
  nem ZX80.

Anti-duplicado: slug `alien-gunner`, título, variante sem
hífen (`aliengunner`) e fonte foram conferidos no catálogo,
nos catálogos das faixas B e C, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo as paralelas da sequência
565 — livres (Gunner e Night Gunner, já convertidos, são
outros jogos, de outras fontes). A pasta reservada
`cogitado-arlingtonmen-apprentice-rat/` foi renomeada para
`alien-gunner/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 aliens), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O **canhão** fica na fileira de baixo da arena 20×10 e a
  **mira varre sozinha**, voltando nas bordas. **O/P** (ou
  esquerda/direita do joystick 1) ajusta a posição e o
  sentido da varredura; **M** (ou fogo) atira na coluna.
- O **alien** surge numa de quatro fileiras: acertar vale
  **1000** (fileira do topo), **500**, **250** ou **100**
  pontos e um novo alien aparece. **Errar mantém o mesmo
  alien** no lugar, como no original.
- São **15 tiros por vida**, mostrados na barra de pontos
  embaixo e na linha de informação. Ficar sem tiros custa
  uma vida e recarrega os 15.
- **Nível:** fácil/normal/difícil muda a velocidade da
  varredura da mira.
- **Cota:** 6 aliens (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, aliens/cota e vidas; as linhas de
  informação mostram aliens e tiros/perdas.

## Adaptações declaradas

- Da descrição pública vêm o título, os 15 tiros, a mira que
  varre, o tiro que sobe na coluna, as quatro fileiras com
  1000/500/250/100, o alien que fica após o erro e a barra
  de munição em pontos. A arena 20×10 com as quatro linhas
  de fileira, o canhão desenhado, o ajuste fino com O/P, os
  15 tiros por vida com recarga ao perder vida, a cota de
  6/10, os níveis de velocidade da varredura, as vidas e o
  bônus são acréscimos do padrão da frente para partida
  solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/alien-gunner.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alien-gunner.wav` / `alien-gunner.cas` | `alien-gunner-basic.wav` / `alien-gunner-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `alien-gunner-mono.wav` / `alien-gunner-mono.cas` | `alien-gunner-mono-basic.wav` / `alien-gunner-mono-basic.cas` |
| SG6 em blocos | `alien-gunner-sg6.wav` / `alien-gunner-sg6.cas` | `alien-gunner-sg6-basic.wav` / `alien-gunner-sg6-basic.cas` |

Na CG6, céu azul com linhas de fileira amarelas, alien
amarelo de olhos vermelhos e canhão vermelho. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: a cena 20×10 só é redesenhada
  quando algo muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `alien-gunner` | `$2A68` |
| `alien-gunner-basic` | `$2C46` |
| `alien-gunner-mono` | `$2A8B` |
| `alien-gunner-mono-basic` | `$2C69` |
| `alien-gunner-sg6` | `$2B00` |
| `alien-gunner-sg6-basic` | `$2CDE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  canhão/alien e atira quando a mira alinha na coluna —
  erra de propósito conferindo que o alien fica e o tiro
  gasta, fecha a cota de 6 pelo teclado e acerta alien pelo
  joystick 1, além de mira varrendo sozinha, Q inerte,
  pausa, cota 10 e derrota por vidas zeradas gastando os
  tiros:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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

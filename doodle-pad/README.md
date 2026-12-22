# Doodle Pad — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 601 da frente ZX 81 - MC 1000, fila A. Com o
lápis, rabisque a folha pintando as casas por onde passar
até bater a meta de casas pintadas, sem deixar a borracha
pegar você.

## Origem e troca declarada

O cogitado reservado da sequência era **“Rivertonmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Doodle Pad**, type-in **ZX81** de **Nick Godwin**;
- revista ***Home Computing Weekly***, **edição 35, 1 de
  novembro de 1983**, página **25**, conforme a lista de
  type-ins da revista compilada a partir do corpo das
  edições (registro `831101,035,25,Doodle Pad,Nick
  Godwin,ZX81`): é ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `doodle-pad`, título, variantes com e
sem hífen e fonte revista+edição+página foram conferidos nos
três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as sequências 601 e 602
reconferidas antes de finalizar — livres. **Doodle**
(Sinclair Programs, nov/dez 1982, p. 25), **Doodle-Bug**
(ZX Computing, out/nov 1982, p. 69), Sketch Pad e
Etch-a-Sketch são outros programas, já convertidos; este é
outro type-in, de outra fonte, e não uma reconversão deles.
A pasta reservada `cogitado-rivertonmen-apprentice-rat/` foi
renomeada para `doodle-pad/` logo após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: do
original vêm título, autor e fonte; a mecânica foi recriada
a partir do título, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 folhas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o lápis pela folha 20×10 (ou as direções
  do joystick 1). Cada casa visitada fica **pintada** (+2
  pontos); a folha fecha ao atingir a **meta** de casas
  pintadas. A **borracha** parte do canto superior direito e
  persegue você, um passo de cada vez na sua direção: se ela
  pegar o lápis, a folha é apagada e custa uma vida. **M**
  (ou fogo) **risca** 2 casas na última direção, pintando o
  caminho, se estiver livre.
- **Manchas** bloqueiam o lápis e a borracha; **estrelas de
  tinta** valem +20 e +5 segundos ao passar por elas.
  Fechar a folha vale +100 mais 5 por segundo restante.
  Ficar **sem tempo** também custa uma vida, e a folha
  recomeça.
- Nível (A): meta 40/50/60 casas, tempo 60/50/40, manchas
  3/5/7, estrelas 6/7/8 e borracha a cada 34/25/17 quadros
  conforme fácil/normal/difícil, acelerando 1 quadro por
  folha feita (piso 7).
- **Cota:** 6 folhas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, folhas/cota e vidas; as linhas de
  informação mostram folha e tempo (`FOLHA 1 T57`) e a
  pintura da folha (`TINTA 18/40`).

## Adaptações declaradas

- Do original vêm título, autor e fonte. Folha 20×10,
  pintura por cobertura, borracha perseguidora, manchas,
  estrelas de tinta, risco de 2 casas, tempo por folha,
  níveis, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/doodle-pad.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `doodle-pad.wav` / `doodle-pad.cas` | `doodle-pad-basic.wav` / `doodle-pad-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `doodle-pad-mono.wav` / `doodle-pad-mono.cas` | `doodle-pad-mono-basic.wav` / `doodle-pad-mono-basic.cas` |
| SG6 em blocos | `doodle-pad-sg6.wav` / `doodle-pad-sg6.cas` | `doodle-pad-sg6-basic.wav` / `doodle-pad-sg6-basic.cas` |

Na CG6, folha azul, casas pintadas e borracha vermelhas,
lápis, estrelas e textos amarelos, manchas e bordas verdes.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da folha
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `doodle-pad` | `$3788` |
| `doodle-pad-basic` | `$3966` |
| `doodle-pad-mono` | `$3736` |
| `doodle-pad-mono-basic` | `$3914` |
| `doodle-pad-sg6` | `$3742` |
| `doodle-pad-sg6-basic` | `$3920` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade da folha e navega por busca em largura até a casa
  não pintada mais próxima, desviando das manchas e fugindo
  da borracha — risco de 2 casas, fecha a cota de 6 folhas
  pelo teclado e uma folha pelo joystick 1, além de pausa,
  cota 10 e derrota sendo pego pela borracha:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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

# Machine Code Plotter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 391 da frente ZX 81 - MC 1000. O utilitário de
plotagem em código de máquina vira jogo: guie a caneta
pela folha e plote os seis pontos do desenho na ordem
certa, sem gastar a tinta à toa e sem deixar o borrão
encostar na caneta.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Gilder and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Machine Code Plotter**, de **Simon A Rapley**,
  utilitário **ZX81** em código de máquina na revista
  ***ZX Computing***, edição de **agosto/setembro de
  1984**, página **28**;
- o corpo da edição confere o sistema: cabeçalho “ZX81
  UTILITY” e a plotagem direta no arquivo de tela do
  ZX81 (D.FILE), com os dados do desenho embutidos
  (código U/1/C na lista de type-ins da revista:
  utilitário, ZX81, código de máquina) — não é Spectrum
  nem ZX80.

Anti-duplicado: slug `machine-code-plotter`, título e
fonte revista+edição+página foram conferidos no catálogo,
em `repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen e tudo junto — livres.
Candidatos descartados por colidirem com variantes ou
fontes já convertidas: Missile Launcher (divide as
páginas 92–93 de ZX Computing, abril/maio de 1983, com
On Target, já convertido), 3-Dimensional Cubes (já
convertido como Three-Dimensional Cubes), House Name
File (mesma matéria de House Names), Lissajous Sketchpad
(mesma página de Auto-Lissajous), Four in a Row (Connect
Four), Maths Maze (Math Maze), Pit with Monsters
(Monster Pit, mesmo autor e página) e Pontoons
(Pontoon). A pasta reservada `cogitado-gilder-rat/` foi
renomeada para `machine-code-plotter/` só após confirmar
que o destino não existia; as irmãs da sequência 391
reivindicaram `maths-demonstration`, `number-juggle` e
`shuffler`, sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do utilitário, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 folhas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A caneta **P** anda numa folha 16×8 com **O/P** e
  **A/Z** (ou joystick 1). Os 6 pontos do desenho estão
  marcados: o próximo a plotar é **+**, os que ainda vêm
  são **.** e os já plotados viram **X**. Leve a caneta
  ao **+** e plote com **M** (ou fogo): vale **50
  pontos**.
- Plotar fora do ponto gasta **1 de tinta**. Tinta
  zerada, borrão **O** encostando na caneta ou tempo da
  folha esgotado custa uma vida e a folha recomeça com
  tinta cheia (os pontos já plotados ficam).
- **Nível (A):** fácil tem 1 borrão, 8 de tinta e 50
  segundos por folha; normal, 2 borrões, 6 de tinta e 45
  segundos; difícil, 3 borrões mais rápidos, 4 de tinta
  e 40 segundos.
- **Cota:** 3 folhas (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante. Fechar uma
  folha vale 100 mais 2 por segundo restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, folhas/cota e vidas; a linha
  de informação mostra folha, tempo, pontos plotados e
  tinta (ex.: `F1 T46 P2/6 I8`).

## Adaptações declaradas

- Do original vêm a ideia de plotar pontos de um desenho
  direto na tela do ZX81 e o espírito de utilitário em
  código de máquina. A folha 16×8, a ordem dos pontos, a
  tinta, os borrões que perseguem a caneta, o tempo por
  folha, a cota de 3/5 folhas, os níveis, as vidas, os
  pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/machine-code-plotter.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `machine-code-plotter.wav` / `machine-code-plotter.cas` | `machine-code-plotter-basic.wav` / `machine-code-plotter-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `machine-code-plotter-mono.wav` / `machine-code-plotter-mono.cas` | `machine-code-plotter-mono-basic.wav` / `machine-code-plotter-mono-basic.cas` |
| SG6 em blocos | `machine-code-plotter-sg6.wav` / `machine-code-plotter-sg6.cas` | `machine-code-plotter-sg6-basic.wav` / `machine-code-plotter-sg6-basic.cas` |

Na CG6, papel azul, caneta, pontos e textos amarelos,
linha de informação e mensagens em vermelho. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas da folha
  16×8 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `machine-code-plotter` | `$3588` |
| `machine-code-plotter-basic` | `$3766` |
| `machine-code-plotter-mono` | `$35AB` |
| `machine-code-plotter-mono-basic` | `$3789` |
| `machine-code-plotter-sg6` | `$36B4` |
| `machine-code-plotter-sg6-basic` | `$3892` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  plotter que leva a caneta ao próximo ponto e plota
  desviando do borrão — fecha a cota de 3 folhas pelo
  teclado e uma folha pelo joystick 1, além de pausa,
  cota 5 e derrota por tinta zerada:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

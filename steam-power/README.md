# Steam Power — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 380 da frente ZX 81 - MC 1000. Conduza a
locomotiva a vapor até a estação: alimente a fornalha com
carvão sem explodir a caldeira, cuide da água, acelere no
trecho livre e freie para chegar devagar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Glazier and
the Rat”** (fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Steam Power**, de **D. A. Stanford**, type-in
  **ZX81 1K** da seção *Train entries steam in*;
- revista ***ZX Computing***, edição de
  **dezembro de 1982/janeiro de 1983**, página **87**;
- o corpo da edição confere: concurso de programas de
  trem em BASIC de 1K para o ZX81, e a descrição fala em
  alimentar a caldeira com carvão sem explodi-la.

Anti-duplicado: slug `steam-power`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com hífen, com espaço e tudo junto
(`steam`, `steampower`) — livres. Candidatos livres
descartados por tema próximo já convertido: Weather
Records (Weather Forecast/Predictor já cobertos). A pasta
reservada `cogitado-glazier-rat/` foi renomeada para
`steam-power/` só após confirmar que o destino não
existia e que nenhum irmão da sequência 380 o reivindicou.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 chegadas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** escolhem a ação nos quatro cartões e
  **M** (ou fogo) executa. No joystick 1, as direções e o
  fogo fazem o mesmo.
- Ações: **CARVAO** sobe a pressão em 18 e gasta 1 de
  carvão; **AGUA** enche a caldeira (+25, até 100) e
  alivia a pressão em 6; **ACELERA** gasta 10 de pressão
  e sobe a velocidade em 15 (máximo 75); **FREIA** reduz
  a velocidade em 20.
- Cada ação avança o trem pela velocidade (distância cai
  velocidade/10), consome pressão e água e gasta 1 minuto
  do relógio da viagem. No trecho de **subida** (sinal
  aceso), pressão e velocidade caem mais.
- Chegar à estação com velocidade **até 35** fecha a
  viagem: vale 100 pontos, mais 5 por carvão restante,
  metade da água e os minutos restantes, além dos pontos
  da distância percorrida. Chegar acima de 35 bate na
  estação e custa uma vida.
- Pressão **acima de 110** explode a caldeira; ficar sem
  carvão, sem pressão e parado deixa o trem sem vapor;
  estourar o tempo da viagem também custa uma vida.
  Caldeira seca (água zero) derruba a pressão.
- **Nível A:** fácil distância 60, carvão 14, 50 minutos;
  normal 80, 12, 45 minutos; difícil 100, 10, 40 minutos.
  A pressão começa em 55, a água em 70 e a velocidade em 0.
- **Cota:** 6 chegadas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, chegadas/cota e vidas; as linhas
  de informação mostram pressão e velocidade (`PRESS 70
  VEL 28`) e distância, carvão e água (`DIST 22 C8 A52`).
  A barra no topo é o medidor de pressão, com a zona
  vermelha no fim.

## Adaptações declaradas

- Do original vêm o tema ferroviário, a caldeira alimentada
  com carvão e o risco de explodi-la. As quatro ações em
  cartões, pressão/velocidade/distância numéricas, água,
  subida, estação com limite de chegada, níveis, tempo por
  viagem, pontos, vidas e cota são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/steam-power.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `steam-power.wav` / `steam-power.cas` | `steam-power-basic.wav` / `steam-power-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `steam-power-mono.wav` / `steam-power-mono.cas` | `steam-power-mono-basic.wav` / `steam-power-mono-basic.cas` |
| SG6 em blocos | `steam-power-sg6.wav` / `steam-power-sg6.cas` | `steam-power-sg6-basic.wav` / `steam-power-sg6-basic.cas` |

Na CG6, céu azul, caldeira vermelha, cabine e trilhos
verdes, estação, fumaça e textos amarelos, medidor de
pressão verde/amarelo/vermelho. Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `steam-power` | `$3670` |
| `steam-power-basic` | `$384E` |
| `steam-power-mono` | `$3601` |
| `steam-power-mono-basic` | `$37DF` |
| `steam-power-sg6` | `$3619` |
| `steam-power-sg6-basic` | `$37F7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  pressão/velocidade/distância/carvão/água e decide a ação
  — fecha a cota de 6 chegadas pelo teclado (com uma
  explosão de caldeira no caminho e vida extra na metade),
  uma chegada pelo joystick 1, além de tempo esgotado,
  pausa, cota 10, nível difícil e derrota por explosões:
  - CG6: **100/100**;
  - RG6: **101/101** (checagem extra preto sobre branco);
  - SG6: **100/100**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

# Physics — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 282 da frente ZX 81 - MC 1000. Teste de física
elétrica: calcule resistência em série, lei de Ohm, potência
e custo da eletricidade e escolha a resposta certa entre
quatro cartões, antes que a faísca de curto roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fir and the
Bramble”** (fábula de Esopo, Perry 304). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Physics**, de **Michael Coombes**, de Newport, Gwent,
  type-in **ZX81 16K**;
- revista ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, páginas **14–15**;
- o corpo da edição confere a mecânica: programa que testa
  os cálculos necessários em física elétrica básica, com
  quatro tópicos, dois deles divididos em subseções, num
  total de **sete tipos de problema** — resistência total em
  série, custo de funcionamento de aparelho, lei de Ohm
  (tensão, corrente e resistência), potência e corrente de
  aparelho em 240 V —, dizendo após cada pergunta se a
  resposta está certa, errada ou perto o bastante, com o
  placar ao fim de cada seção.

Anti-duplicado: slug `physics`, título, autor e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados pelo corpo da mesma edição: Spacman (Spectrum
16K, apesar do sumário), Long or Short (ZX80 sem expansão),
Spirograph (Spectrum) e City Bomber (Spectrum). A pasta
reservada `the-fir-and-the-bramble/` foi renomeada para
`physics/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública da revista, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A pergunta aparece no topo (ex.: `SERIE 5+4+7`,
  `V=R.I R=6 I=3`, `2000W 3H 10C/KWH`) e quatro cartões de
  resposta embaixo, com unidade (OHM, V, A, W ou CENT).
  **O/P** e **A/Z** movem o cursor entre os cartões e **M**
  (ou fogo) confirma. No joystick 1, as direções e o fogo
  fazem o mesmo.
- **Níveis:** fácil só resistência em série e `V=R.I`
  (30 s por pergunta); normal soma potência `P=V.I` e custo
  da eletricidade (25 s); difícil traz os **sete tipos** do
  original, somando `I=V/R`, `R=V/I` e a corrente de um
  aparelho em **240 V** (20 s). Os tipos giram em ciclo.
- O circuito no centro tem bateria à esquerda, resistores no
  topo, lâmpada à direita e um elétron correndo pelo fio.
  De tempos em tempos uma **faísca de curto** cruza o topo e,
  ao chegar à lâmpada, **rouba 5 s** do relógio.
- Acerto vale **50 + 25 por nível + segundos restantes**.
  Erro ou tempo esgotado custa uma vida e mostra a resposta
  certa (`ERA 16 OHM`). São 3 vidas; na metade da cota
  ganha-se uma vida extra.
- **Cota:** 6 acertos (padrão) ou 10. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; as linhas de
  informação mostram a pergunta e `TEMPO`/`OK`.

## Adaptações declaradas

- O original pedia a resposta digitada e aceitava “perto o
  bastante”; aqui são **quatro cartões** (uma resposta certa
  e três distratores próximos, sempre positivos e distintos),
  para caber nos controles O/P/A/Z/M e no joystick 1.
- Valores sempre inteiros: o custo usa aparelhos de 1–3 kW,
  horas e preço em centavos por kWh, e a corrente em 240 V
  usa potências múltiplas de 240 W.
- Circuito desenhado, elétron, faísca de curto que rouba 5 s,
  tempo por pergunta, níveis por conjunto de tipos, pontos,
  vidas, cota 6/10 e bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm o tema, os sete
  tipos de problema e o placar por acertos.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/physics.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `physics.wav` / `physics.cas` | `physics-basic.wav` / `physics-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `physics-mono.wav` / `physics-mono.cas` | `physics-mono-basic.wav` / `physics-mono-basic.cas` |
| SG6 em blocos | `physics-sg6.wav` / `physics-sg6.cas` | `physics-sg6-basic.wav` / `physics-sg6-basic.cas` |

Na CG6, fundo azul, fio, bateria, lâmpada e cartões amarelos,
resistores, elétron e faísca vermelhos, chão verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `physics` | `$36FC` |
| `physics-basic` | `$38DA` |
| `physics-mono` | `$368B` |
| `physics-mono-basic` | `$3869` |
| `physics-sg6` | `$368F` |
| `physics-sg6-basic` | `$386D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo/opções da memória, confere opções
  distintas e positivas, bateria/resistores/lâmpada na grade,
  faísca que cruza e rouba tempo, acertos até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1, além de
  erro, metade com vida extra, tempo esgotado, pausa, cota
  10, nível difícil e derrota por vidas:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre branco);
  - SG6: **104/104**.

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

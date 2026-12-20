# Grand Prix Driver — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 282 da frente ZX 81 - MC 1000. Pilote um carro de
Fórmula 1 por 10 voltas: ultrapasse os rivais, administre o
combustível e use os boxes antes que o tanque ou o tempo
acabem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Farmer and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Grand Prix Driver**, de **Steve Windsor**, type-in
  **ZX81 16K**;
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1983**, página **13**;
- o corpo da edição confere a mecânica: programa de quase
  15K que simula uma corrida de **10 voltas** num circuito de
  Grand Prix, com seções de **reabastecimento** (refuelling)
  e de **batida grave** (major crash) no sumário da listagem.

Anti-duplicado: slug `grand-prix-driver`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. É distinto de
**Grand Prix** (PSS) e de **3D Grand Prix** (DK'Tronics), já
convertidos. Candidato descartado: Knight Fight, da mesma
revista, é de Spectrum 16K no corpo da edição, apesar do
sumário. A pasta reservada `the-farmer-and-the-fox/` foi
renomeada para `grand-prix-driver/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 corridas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** troca de faixa (4 faixas de pista mais a faixa dos
  boxes, à direita), **A/Z** sobe/desce a velocidade (0 a 3)
  e **M** (ou fogo) buzina na pista — espanta o rival da
  mesma faixa, gastando 1 de combustível — ou faz o **pit
  stop** nos boxes: tanque cheio, com perda de tempo. No
  joystick 1, as direções e o fogo fazem o mesmo.
- A corrida tem **10 voltas** de 10 trechos. Cada trecho vale
  5 pontos, ultrapassar um rival vale 25 e fechar uma volta
  vale 50. Velocidade maior avança mais rápido, mas os
  rivais descem na sua direção e o combustível drena mais:
  1/1/2/3 por trecho nas velocidades 0/1/2/3. Começa com
  **60** de combustível, tanque de **100**.
- Na **faixa dos boxes** o carro anda devagar e reabastece
  8 por trecho, sem risco de batida; o pit stop no **M**
  enche o tanque de uma vez, custando tempo.
- **Batida grave** num rival, **tanque vazio** ou **tempo
  esgotado** custa uma vida. O tempo por corrida é
  2500/2100/1700 conforme o nível, que também muda o número
  de rivais simultâneos (2/3/4). Completar as 10 voltas
  fecha a corrida (+500 mais o tempo restante dividido por
  10).
- **Cota:** 2 corridas vencidas (padrão) ou 3. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, corridas/cota e vidas; as linhas
  de informação mostram volta e velocidade (`VOLTA 2/10
  VEL2`) e combustível e tempo (`COMB 70 T220`).

## Adaptações declaradas

- A simulação do original virou corrida arcade de pista
  vertical com 4 faixas mais boxes, velocidade 0–3, rivais
  para ultrapassar, buzina que espanta rival, reabastecimento
  lento nos boxes e pit stop com perda de tempo — acréscimos
  do padrão da frente para partida solo curta. Do original
  vêm as **10 voltas** de Grand Prix, o **reabastecimento** e
  a **batida grave** como fim de corrida.
- Cota de 2/3 corridas, níveis, vidas, pontos e bônus são do
  padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/grand-prix-driver.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `grand-prix-driver.wav` / `grand-prix-driver.cas` | `grand-prix-driver-basic.wav` / `grand-prix-driver-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `grand-prix-driver-mono.wav` / `grand-prix-driver-mono.cas` | `grand-prix-driver-mono-basic.wav` / `grand-prix-driver-mono-basic.cas` |
| SG6 em blocos | `grand-prix-driver-sg6.wav` / `grand-prix-driver-sg6.cas` | `grand-prix-driver-sg6-basic.wav` / `grand-prix-driver-sg6-basic.cas` |

Na CG6, grama verde, asfalto azul, faixas e carro do jogador
amarelos, rivais e textos de destaque vermelhos, boxes
verdes. Na RG6, desenhos pretos sobre fundo branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `grand-prix-driver` | `$3626` |
| `grand-prix-driver-basic` | `$3804` |
| `grand-prix-driver-mono` | `$35D7` |
| `grand-prix-driver-mono-basic` | `$37B5` |
| `grand-prix-driver-sg6` | `$361F` |
| `grand-prix-driver-sg6-basic` | `$37FD` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  faixa/velocidade/combustível/rivais, desvia, buzina no
  rival iminente e entra nos boxes para o pit stop — fecha a
  cota de 2 corridas pelo teclado e uma corrida pelo
  joystick 1, além de buzina, pit stop, pausa, cota 3 e
  derrota por batidas repetidas:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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

# Shuttle — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 314 da frente ZX 81 - MC 1000. O ônibus
espacial volta planando, sem motor: cabre, pique e
freie na medida para tocar na pista sem queimar o casco
na reentrada e sem estolar.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Mischievous Dog”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 distinta confirmada desse título — só
a fábula. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Shuttle**, type-in **ZX81** (autor não consta no
  índice da edição);
- revista ***Sinclair User***, nº **5**, edição de
  **agosto de 1982**, página **37**, na seção Program
  Printout;
- o índice da edição lista os type-ins como programas
  para o ZX81 salvo indicação em contrário, e Shuttle
  aparece entre Interest Calculation (p. 37) e Limerick
  Writer (p. 38), ambos já convertidos desta mesma
  seção — o corpo da edição confere a seção e a ordem.

Anti-duplicado: slug `shuttle`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres;
`space-shuttle/` (sequência 14) é outro jogo, comercial
de 1983, com lançamento, encontro e pouso. Nota de
frente: Helicopter Landing e Ammeter & Voltmeter
Conversion, candidatos desta mesma sequência 314,
foram reivindicados por outros conversores e
abandonados por este, que ficou com Shuttle em pasta
própria criada após confirmar o destino livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 pousos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O ônibus vem planando da esquerda, sem motor, e a
  pista vermelha entra pela direita. **A** (ou cima)
  cabra: freia a descida, perde velocidade e esfria o
  casco. **Z** (ou baixo) pica: desce e ganha
  velocidade. **O/P** (ou esquerda/direita) ajusta a
  velocidade e **M** (ou fogo) abre o freio
  aerodinâmico.
- Descer **rápido e baixo esquenta o casco**: o calor
  (linha de informação, escala de 0 a 10) em 100 queima
  o ônibus. Velocidade baixa demais **estola** e ele
  despenca. Pouso bom é tocar **na pista, devagar e sem
  afundar**; pouso duro quica, perde 20 pontos e dá
  outra chance; fora da pista, rápido demais, queimado
  ou passar da pista custa uma vida.
- O nível muda pista e vento: **fácil pista larga e sem
  vento**, **normal pista média e vento de -1 a 1**,
  **difícil pista estreita, vento de -2 a 2 e calor
  subindo mais rápido**. O vento empurra o planeio para
  cima ou para baixo e aparece na linha de informação.
- Cada pouso vale **100 pontos mais o que faltou para o
  casco queimar**; pouso suave ganha **+50** extras.
- **Cota:** 4 pousos (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas; as
  linhas de informação mostram distância da pista,
  velocidade, calor e vento.

## Adaptações declaradas

- Do título vêm o ônibus espacial e o pouso; a
  reentrada planando com arfagem, freio aerodinâmico,
  calor do casco, estol, pista que entra pela direita,
  vento e largura da pista por nível, cota de pousos,
  vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/shuttle.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `shuttle.wav` / `shuttle.cas` | `shuttle-basic.wav` / `shuttle-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `shuttle-mono.wav` / `shuttle-mono.cas` | `shuttle-mono-basic.wav` / `shuttle-mono-basic.cas` |
| SG6 em blocos | `shuttle-sg6.wav` / `shuttle-sg6.cas` | `shuttle-sg6-basic.wav` / `shuttle-sg6-basic.cas` |

Na CG6, céu azul, ônibus e nuvens amarelos, asa e pista
vermelhas, solo verde e textos amarelos/vermelhos. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, ônibus
vermelho, nuvens azuis, pista amarela e solo verde
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só a faixa do ônibus, as nuvens
  que andam e a pista que se aproxima são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `shuttle` | `$2F86` |
| `shuttle-basic` | `$3164` |
| `shuttle-mono` | `$2FAD` |
| `shuttle-mono-basic` | `$318B` |
| `shuttle-sg6` | `$30D8` |
| `shuttle-sg6-basic` | `$32B6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê posição, velocidade, calor e distância da memória
  e pilota o planeio pelas teclas — fecha a cota de 4
  pousos pelo teclado e pousa pelo joystick 1, além de
  cabrar, ajustar velocidade, freio, pausa, cota 6,
  nível normal com vento e derrota caindo fora da
  pista:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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

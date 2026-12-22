# The Ings of Threek — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 372 da frente ZX 81 - MC 1000. Nos brejos
(ings) de Threek, uma ovelha se perdeu entre a lama e
os juncos: cruze o campo, pegue a ovelha e leve-a ao
curral à direita antes que o relógio acabe — e sem
deixar a garça roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Stag and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula
clássica. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **The Ings of Threek**, de **Norman Brooks**, type-in
  ZX81;
- revista ***ZX Computing***, edição de
  **abril/maio de 1985**, página **68**;
- o sumário de type-ins da revista marca o programa
  como jogo ZX81 em BASIC (código G/1/B: jogo, ZX81,
  BASIC), distinto de Spectrum/ZX80 na mesma lista.

Anti-duplicado: slug `ings-of-threek`, título, variantes
(`ings of threek`, `ings-of-threek`, `ingsofthreek`,
`threek`, com/sem hífen) e fonte revista+edição+página
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/` — livres (candidatos descartados
na conferência: Tourist Trap e Shift são ZX80 no corpo
da edição; Ganeymede II, Sheepdog Trial, On Target,
Number Tumbler, Rat Race e demais títulos do sumário
já convertidos). A pasta reservada `cogitado-stag-rat/`
foi renomeada para `ings-of-threek/` só após confirmar
que o destino não existia e que nenhum outro conversor
da sequência 372 reivindicava o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 entregas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- O pastor anda pelo campo 20×10 com **O/P** e **A/Z**
  (no joystick 1, as direções fazem o mesmo). A ovelha
  perdida passeia pelo campo; encoste nela para pegá-la
  no colo e entre no **curral** cercado à direita para
  entregar. **M** (ou fogo) assobia: a ovelha dá um
  passo rumo ao pastor, mas o assobio precisa de fôlego
  entre um uso e outro.
- Pisar num **brejo** (lama azul) rouba 3 s e prende o
  passo por um instante. A **garça** cruza o topo da
  cena de tempos em tempos e rouba mais 5 s; um pato
  nada na fileira de baixo. Entrega vale 50 pontos,
  mais 25 por nível, mais os segundos restantes. Tempo
  esgotado custa uma vida e a ovelha foge.
- **Níveis:** fácil, 14 brejos e 50 s; normal, 22
  brejos e 45 s; difícil, 32 brejos, 40 s e a ovelha
  foge do pastor quando ele se aproxima.
- **Cota:** 6 entregas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, entregas/cota e vidas; as
  linhas de informação mostram o objetivo, a lama da
  rodada e o tempo.

## Adaptações declaradas

- Do original vêm o título, o autor e a fonte. O pastor
  resgatando ovelhas nos brejos, o curral à direita, o
  assobio que chama a ovelha, o brejo e a garça
  roubando tempo, o pato, os níveis por quantidade de
  brejos e tempo, vidas, pontos e cota de 6/10 entregas
  são acréscimos do padrão da frente para partida solo
  curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/ings-of-threek.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ings-of-threek.wav` / `ings-of-threek.cas` | `ings-of-threek-basic.wav` / `ings-of-threek-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ings-of-threek-mono.wav` / `ings-of-threek-mono.cas` | `ings-of-threek-mono-basic.wav` / `ings-of-threek-mono-basic.cas` |
| SG6 em blocos | `ings-of-threek-sg6.wav` / `ings-of-threek-sg6.cas` | `ings-of-threek-sg6-basic.wav` / `ings-of-threek-sg6-basic.cas` |

Na CG6, campo verde, brejos azuis, ovelha, juncos e
cerca amarelos, pastor e garça vermelhos e destaques
em vermelho. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ings-of-threek` | `$39DE` |
| `ings-of-threek-basic` | `$3BBC` |
| `ings-of-threek-mono` | `$3973` |
| `ings-of-threek-mono-basic` | `$3B51` |
| `ings-of-threek-sg6` | `$37D0` |
| `ings-of-threek-sg6-basic` | `$39AE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  assobia, pisa num brejo, espera a garça roubar 5 s,
  entrega 6 ovelhas pelo teclado e uma pelo joystick 1,
  além de tempo esgotado, pausa, cota 10, nível difícil
  e derrota:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre
    branco);
  - SG6: **101/101**.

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

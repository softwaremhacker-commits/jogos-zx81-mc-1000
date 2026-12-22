# Docking — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 312 da frente ZX 81 - MC 1000. A estação
espacial foi infestada por um vírus, saiu de controle e
vagueia ao acaso: manobre a nave, acople no centro dela
antes que a energia acabe e repita até cumprir a cota.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Man and the
Lion”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Docking**, de **J Smith** (Coulsdon, Surrey);
- revista ***Sinclair Programs***, edição de
  **julho/agosto de 1982**, página **31**;
- o corpo da edição confere a mecânica: a estação está
  infestada de “vírus espacial”, fora de controle e se
  movendo ao acaso pela tela; o jogador manobra a nave com
  as teclas de cursor e faz o acoplamento com combustível
  limitado, e o número de movimentos fica registrado.

Anti-duplicado: slug `docking`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Docking
the Spaceship** (fita ICL Super Programs 7) e **Space
Docker** (livro de Tim Hartnell) são outros programas, já
convertidos; este é o type-in da revista. Candidatos
descartados na varredura: Clearance e Generate (o corpo
da edição de setembro/outubro de 1982 prova que são de
Spectrum, apesar do sumário). A pasta reservada
`the-man-and-the-lion/` foi renomeada para `docking/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 acoplagens), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **A/Z** sobe/desce e **O/P** vai para a esquerda/direita
  na grade 20×10 — ou as direções do joystick 1. **M**
  (ou fogo) é o **sonar**: diz a distância até a estação
  e custa 1 de energia.
- A **estação** ocupa 3 células e vagueia ao acaso, com a
  faísca do vírus piscando ao redor dela. O acoplamento é
  no **centro** dela: chegar ao centro — ou ela vagar até
  a sua célula — fecha a rodada.
- Cada movimento custa **1 de energia** e ficar parado
  também drena, devagar. Energia inicial por nível:
  **140** (fácil), **110** (normal) e **85** (difícil); a
  estação também vagueia mais rápido nos níveis altos.
  Sem energia, perde-se uma vida.
- Chegar a 1 célula da estação vale **+10** (“QUASE!”),
  uma vez por rodada. Acoplar vale **100 + a energia que
  sobrou**; os movimentos da rodada ficam contados na
  linha de informação (`ENERGIA 130 M10`).
- **Cota:** 4 acoplagens (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acoplagens/cota e vidas; as
  linhas de informação mostram posição da estação e
  distância (`EST 18,6 D16`) e energia/movimentos.

## Adaptações declaradas

- Do original vêm a estação fora de controle vagando ao
  acaso por causa do vírus, a nave manobrada pelas teclas
  de direção, o combustível/energia limitado e a contagem
  de movimentos. A grade 20×10, a estação de 3 células
  com centro de acoplagem, a faísca do vírus, o sonar, o
  “quase” de +10, a drenagem parado, os níveis, a cota de
  4/6 acoplagens, vidas, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (A/Z, O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/docking.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `docking.wav` / `docking.cas` | `docking-basic.wav` / `docking-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `docking-mono.wav` / `docking-mono.cas` | `docking-mono-basic.wav` / `docking-mono-basic.cas` |
| SG6 em blocos | `docking-sg6.wav` / `docking-sg6.cas` | `docking-sg6-basic.wav` / `docking-sg6-basic.cas` |

Na CG6, espaço azul, estação, estrelas e textos amarelos,
nave e faíscas vermelhas, planetas verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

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
| `docking` | `$3678` |
| `docking-basic` | `$3856` |
| `docking-mono` | `$3626` |
| `docking-mono-basic` | `$3804` |
| `docking-sg6` | `$3636` |
| `docking-sg6-basic` | `$3814` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  persegue o centro da estação que vagueia até acoplar —
  fecha a cota de 4 acoplagens pelo teclado e acopla pelo
  joystick 1, além de sonar, custo de energia por
  movimento, pausa, cota 6 e derrota por energia zerada:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

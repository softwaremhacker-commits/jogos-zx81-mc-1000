# Jolly Roger — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 578 da frente ZX 81 - MC 1000. Vida de pirata:
afunde navios a canhonaço, junte ouro e tripulação, e
enterre o tesouro na ilha antes de perder todos os membros.

## Origem e troca declarada

O cogitado reservado da sequência era **"Otismen
Apprentice Rat"**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Jolly Roger**, type-in **ZX81 16K** de **Ron Wood**
  (Weston-super-Mare, Avon);
- revista ***Sinclair User***, n. **27**, **junho de
  1984**, páginas **80–82**, na seção de programas;
- o corpo da edição confere a mecânica: escrito para o
  ZX-81 16K; começa-se com 1000 dobras a bordo e 10
  piratas de tripulação; navegar pode avistar um navio,
  que se pode atacar com o canhão ou deixar seguir;
  afundar rende 500 dobras e parte da tripulação inimiga
  junta-se à sua; perder custa um membro, todo o tesouro
  de bordo e 2 tripulantes; tripulação acima de 20 adoece
  de febre amarela; na Ilha do Tesouro enterra-se o ouro
  em segurança, se a tripulação passar de 10.

Anti-duplicado: slug `jolly-roger`, variante sem hífen,
título e fonte revista+edição+página foram conferidos nos
três catálogos (principal, faixa B e faixa C), em `repo/` e
em todas as pastas `sequencia-*/` das três faixas — livres,
inclusive nas pastas paralelas das sequências 577 e 578
antes de finalizar. Gold Rush (Thorn EMI, ZX Spectrum) e
Serra Pelada, já convertidos, são outros jogos. A pasta
reservada `cogitado-otismen-apprentice-rat/` foi renomeada
para `jolly-roger/` logo ao decidir o substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3000 ou 5000 dobras enterradas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- **O/P** navega (no joystick 1, esquerda/direita).
  **M** (ou fogo) dispara o **canhão**: 3 acertos afundam
  o navio inimigo (4 no difícil), rendendo **+500 dobras**
  a bordo e **2 a 5 tripulantes** novos. Se a tripulação
  passar de **20**, a febre amarela leva 10.
- O navio inimigo navega no alto do mar e atira de volta:
  bala que acerta seu navio custa **um membro**, todo o
  ouro de bordo e 2 tripulantes. São 3 membros.
- **A** (ou cima no joystick) navega à **Ilha do Tesouro**
  e enterra o ouro de bordo — só com tripulação **acima
  de 10**, como no original.
- **Cota:** 3000 dobras enterradas (padrão) ou 5000. Na
  metade da cota ganha-se um membro extra. Cumprir a cota
  dá bônus de 300, mais 100 por membro restante. O nível
  muda a velocidade do inimigo, o ritmo dos tiros dele e
  a velocidade das balas; cada navio afundado acelera o
  próximo.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos e membros; as linhas de
  informação mostram ouro a bordo, tripulação (`T`) e o
  enterrado sobre a cota.

## Adaptações declaradas

- O original é por turnos e menus (navegar/atacar/atirar,
  telescópio); aqui virou cena 20×10 em tempo real, com
  seu navio embaixo, o inimigo navegando no alto, balas
  dos dois lados e a ilha desenhada no canto. Do original
  vêm as 1000 dobras e 10 tripulantes iniciais, as 500
  dobras por navio afundado, tripulação que cresce e
  adoece acima de 20, perda de membro/tesouro/2
  tripulantes ao perder e enterrar na ilha só com
  tripulação acima de 10.
- Cota de 3000/5000 enterradas, níveis, pontos (50 por
  acerto, 100 por navio, 50 por enterro), membro extra na
  metade e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P, M, A ou joystick 1), no lugar
  das teclas S/A/F do original.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/jolly-roger.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `jolly-roger.wav` / `jolly-roger.cas` | `jolly-roger-basic.wav` / `jolly-roger-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `jolly-roger-mono.wav` / `jolly-roger-mono.cas` | `jolly-roger-mono-basic.wav` / `jolly-roger-mono-basic.cas` |
| SG6 em blocos | `jolly-roger-sg6.wav` / `jolly-roger-sg6.cas` | `jolly-roger-sg6-basic.wav` / `jolly-roger-sg6-basic.cas` |

Na CG6, mar azul, moldura verde, navio inimigo e ilha
amarelos, seu navio e explosões vermelhos. Na RG6,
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
| `jolly-roger` | `$3210` |
| `jolly-roger-basic` | `$33EE` |
| `jolly-roger-mono` | `$31B0` |
| `jolly-roger-mono-basic` | `$338E` |
| `jolly-roger-sg6` | `$31D6` |
| `jolly-roger-sg6-basic` | `$33B4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  navio, inimigo e balas, desvia dos tiros, alinha o
  canhão, afunda navios e enterra o ouro — fecha a cota de
  3000 pelo teclado e afunda um pelo joystick 1, além de
  tripulação curta que não enterra, pausa, cota 5000 e
  derrota ficando sob a bala inimiga:
  - CG6: **82/82**;
  - RG6: **83/83** (checagem extra preto sobre branco);
  - SG6: **82/82**.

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

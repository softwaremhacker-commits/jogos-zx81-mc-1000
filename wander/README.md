# Wander — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 305 da frente ZX 81 - MC 1000. Perdido num
labirinto circular de salas interligadas, junte o ouro das
salas alternadas guiando-se pela pista do ouro vizinho e
ache a saída antes que a comida acabe — cavando parede,
se for preciso.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Hen and the
Fox”** (conto). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto; o programa educacional
de lógica “Fox and Hen”, de nome invertido, é outro título e
outro tema, não uma edição do conto. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Wander**, type-in **ZX81 1K** de **Michael Orwin**;
- revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **40**;
- o corpo da edição confere a mecânica: aventura num
  labirinto circular de salas quadradas interligadas, com só
  a sala atual mostrada; salas alternadas contêm ouro e a
  posição se estima pela quantidade de ouro das salas
  vizinhas; o objetivo é juntar o máximo de ouro e achar a
  saída com apenas **60 unidades de comida** (60 movimentos);
  em desespero, pode-se cavar através das paredes, ao custo
  de **10** unidades; o movimento é por **L/R/F/B**
  (esquerda/direita/frente/trás) e os indicadores são **G**
  (ouro da sala), **W** (riqueza) e **F** (comida restante).

Anti-duplicado: slug `wander`, título, variante `wonder` e
fonte revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Candidatos descartados da mesma edição: Wizard Wiz (o corpo
da edição prova que foi escrito para ZX80, com alterações
para rodar no ZX81) e Spaceshootdown (já convertido como
Space Shootdown, da mesma edição, p. 49). A pasta reservada
`the-hen-and-the-fox/` foi renomeada para `wander/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 fugas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** anda para esquerda/direita e **A/Z** para
  frente/trás (o L/R/F/B do original); no joystick 1, as
  direções fazem o mesmo. Só a sala atual aparece: as
  aberturas nas paredes são os caminhos, e o labirinto é
  **circular** — sair por uma borda entra pelo lado oposto.
- **Salas alternadas têm ouro** (5–20), coletado ao entrar.
  A pista **PERTO** soma o ouro ainda presente nas quatro
  salas vizinhas: é por ela que se estima onde está o ouro
  — e onde se está no labirinto.
- Cada movimento gasta **1 de comida**. Parede barra a
  passagem; **M** (ou fogo) arma a escavação e a direção
  seguinte **cava a parede por 10 de comida**, abrindo
  caminho permanente. Comida zerada antes da saída custa
  uma vida.
- A **saída** só abre com a **meta de ouro** da rodada:
  chegar sem a meta mostra “SAIDA: FALTA OURO” e é preciso
  voltar a juntar. Fugir vale 300 pontos mais 5 por comida
  restante; cada ouro vale seus pontos.
- **Nível (A):** fácil 75 de comida e meta 60, **normal 60
  de comida** (o original) e meta 80, difícil 45 e meta 100;
  o nível também muda as aberturas extras do labirinto.
- **Cota:** 2 fugas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; as linhas de
  informação mostram ouro/meta (`OURO 42/60`) e
  comida/pista (`COMIDA 62 P0`), e a mensagem mostra a pista
  (`PERTO 17`), o ouro coletado ou o aviso da parede.

## Adaptações declaradas

- O labirinto virou uma grade **8×6 de salas** com volta
  circular nas bordas, gerada a cada rodada com todas as
  salas alcançáveis sem cavar; cavar continua sendo o atalho
  caro do original.
- A **meta de ouro para abrir a saída**, a cota de 2/3
  fugas, os níveis (comida/meta/aberturas), o armar a
  escavação com M/fogo, os pontos, as 3 vidas, a vida extra
  da metade e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm o labirinto
  circular de salas interligadas, só a sala atual na tela, o
  ouro nas salas alternadas, a pista do ouro vizinho, as 60
  unidades de comida do nível normal, o cavar por 10 e o
  movimento em quatro direções.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/wander.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `wander.wav` / `wander.cas` | `wander-basic.wav` / `wander-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `wander-mono.wav` / `wander-mono.cas` | `wander-mono-basic.wav` / `wander-mono-basic.cas` |
| SG6 em blocos | `wander-sg6.wav` / `wander-sg6.cas` | `wander-sg6-basic.wav` / `wander-sg6-basic.cas` |

Na CG6, sala azul, paredes vermelhas, herói, ouro, aberturas
e textos amarelos, piso e porta verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `wander` | `$3AFB` |
| `wander-basic` | `$3CD9` |
| `wander-mono` | `$3A8F` |
| `wander-mono-basic` | `$3C6D` |
| `wander-sg6` | `$3AC8` |
| `wander-sg6-basic` | `$3CA6` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  paredes, ouro e posição da memória, busca o ouro mais
  próximo por caminho sem cavar até a meta e depois a saída
  — fecha a cota de 2 fugas pelo teclado e uma fuga pelo
  joystick 1, além de parede que barra sem gastar comida,
  escavação por 10, ouro só nas salas alternadas, pista
  PERTO conferida, pausa, cota 3 e derrota por fome cavando
  até a comida acabar:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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

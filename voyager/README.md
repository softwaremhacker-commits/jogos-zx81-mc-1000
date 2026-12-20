# Voyager — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 277 da frente ZX 81 - MC 1000. Voltando de uma
patrulha com amostras minerais valiosas, pilote a nave de
volta à nave-mãe: desvie dos asteroides, cruze os caminhos
tortuosos das Cavernas do Inferno e acople no porto.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Woman and the
Hen”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, o cogitado foi substituído por um type-in
ZX81 confirmado ainda não convertido:

- **Voyager**, de **Stuart Green**, type-in **ZX81** de
  **16K**;
- revista ***Sinclair Programs***, edição de **março de
  1985**, página **40**;
- a descrição pública da edição confirma: voltando de uma
  patrulha com amostras minerais valiosas, o jogador deve
  retornar à nave-mãe desviando dos asteroides, negociando os
  caminhos tortuosos das Cavernas do Inferno e só então
  acoplar; as teclas 5 e 8 movem para a esquerda e para a
  direita.

Anti-duplicado: slug `voyager`, título, variantes com e sem
hífen e a fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/` —
livres. A pasta reservada `the-woman-and-the-hen/` foi
renomeada para `voyager/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 acoplagens), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** pilota a nave para a esquerda e para a direita (no
  joystick 1, esquerda/direita) e **M** (ou fogo) atira, com
  munição limitada por rodada. O campo rola sem parar em três
  etapas:
  1. **Asteroides** — desvie das rochas e recolha as amostras
     minerais (+25 cada); atirar num asteroide vale +10.
  2. **Cavernas** — as paredes fecham o campo e só uma
     passagem serpenteante fica aberta; amostras aparecem no
     meio da passagem.
  3. **Acoplagem** — o porto da nave-mãe aparece no topo;
     termine a distância alinhado ao porto (tolerância de
     duas colunas) para acoplar (+100). Errar o porto custa
     uma vida.
- Bater num asteroide ou numa parede custa uma vida; encostar
  de lado só bloqueia o movimento.
- A distância da rodada depende do nível: **fácil 45, normal
  60, difícil 75**, com rolagem e densidade de asteroides
  maiores nos níveis altos.
- **Cota:** 4 acoplagens (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, acoplagens/cota e vidas, com a
  barra de progresso e a linha da etapa atual (por exemplo,
  `CAVERNAS 23/45`).

## Adaptações declaradas

- O campo rolando em grade, as três etapas com distâncias
  fixas, a passagem serpenteante da caverna, as amostras
  colecionáveis, o tiro com munição, a tolerância do porto,
  níveis, vidas, cota, pontos e bônus são acréscimos do
  padrão da frente; do original vêm o retorno à nave-mãe com
  amostras minerais, os asteroides, as Cavernas do Inferno, a
  acoplagem final e o piloto só para esquerda/direita.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/voyager.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `voyager.wav` / `voyager.cas` | `voyager-basic.wav` / `voyager-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `voyager-mono.wav` / `voyager-mono.cas` | `voyager-mono-basic.wav` / `voyager-mono-basic.cas` |
| SG6 em blocos | `voyager-sg6.wav` / `voyager-sg6.cas` | `voyager-sg6-basic.wav` / `voyager-sg6-basic.cas` |

Na CG6, espaço azul, asteroides vermelhos, paredes da caverna
verdes com pontos vermelhos, amostras verdes e nave amarela.
Na RG6, desenhos pretos sobre fundo branco, com estrelas. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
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
| `voyager` | `$3085` |
| `voyager-basic` | `$3263` |
| `voyager-mono` | `$30AE` |
| `voyager-mono-basic` | `$328C` |
| `voyager-sg6` | `$2FA0` |
| `voyager-sg6-basic` | `$317E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade e desvia dos asteroides, segue a passagem da caverna
  e alinha ao porto, completando a cota pelo teclado e uma
  acoplagem pelo joystick 1, além de tiro, batida de
  propósito, pausa, cota 6 e derrota:
  - CG6: **77/77**;
  - RG6: **78/78** (checagem extra preto sobre branco);
  - SG6: **77/77**.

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

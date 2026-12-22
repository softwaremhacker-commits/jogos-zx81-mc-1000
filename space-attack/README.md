# Space Attack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 362 da frente ZX 81 - MC 1000. A nave fica no
topo da tela e os aliens em X sobem com o scroll: desvie
deles linha a linha, feche o setor de 500 pontos e entre
no território alien, onde o fundo muda e o ataque aperta.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Dog and the
Mouse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Space Attack**, type-in **ZX81 1K** de **Anthony
  Dibble**, seção *The 1K Corral*;
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1983**, página **47**;
- o corpo da edição confere a mecânica: o jogador é o
  gráfico H e desvia dos aliens representados por X
  inverso, que sobem com o scroll da tela; os controles
  originais são T para a esquerda e M para a direita; a
  tela começa preta e, aos 500 pontos, o fundo vira
  gráficos R com o letreiro ALIEN TERRITORY, ficando mais
  difícil enxergar os aliens; bater num alien mostra a
  explosão e o placar.

Anti-duplicado: slug `space-attack`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen (`spaceattack`,
`space attack` sem ocorrência; os demais `space-*` do
catálogo são jogos distintos já convertidos) — livres.
A pasta reservada `cogitado-dog-mouse/` foi renomeada
para `space-attack/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 setores), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** move a nave para a esquerda/direita pelo campo
  de 20 colunas, **A/Z** muda a altura da nave (linhas
  0 a 2 do topo) e **M** (ou fogo) aciona o escudo. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Os aliens X nascem na linha de baixo e **sobem uma
  linha a cada rolagem** do campo de 10 linhas. Cada
  linha rolada vale **10 pontos do setor** e cada alien
  que sai pelo topo sem bater vale **5 pontos** no
  placar. Bater num alien é explosão e custa uma vida.
- **Setor:** 500 pontos de rolagem (50 linhas) fecham um
  setor (+200 pontos). Do **2º setor** em diante é o
  **território alien**: fundo em xadrez, mais aliens por
  linha e rolagem mais rápida — como o fundo de gráficos
  R do original aos 500 pontos.
- **Escudo de emergência:** 3 por setor; limpa os aliens
  das duas linhas logo abaixo da nave, +25 pontos por
  alien removido.
- **Nível:** fácil rola mais devagar com 1 alien por
  linha; normal acelera e às vezes traz 2; difícil traz
  sempre 2 e rola mais rápido. O território alien
  acelera qualquer nível.
- **Cota:** 2 setores (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, setores/cota e vidas; as
  linhas de informação mostram o setor ou o território
  alien e o progresso (`P170/500 A12 E2`: pontos do
  setor, aliens desviados e escudos restantes).

## Adaptações declaradas

- O campo virou uma grade de 20×10 células com estrelas
  rolando; a nave ganhou altura ajustável (A/Z) e o
  escudo de emergência (M/fogo), acréscimos do padrão da
  frente — no original só há o desvio lateral com T/M,
  aqui O/P no padrão de controles do MC-1000.
- Os 500 pontos do original, que trocavam o fundo,
  viraram o fechamento de um **setor**, com cota de 2/3
  setores, território alien do 2º setor em diante,
  níveis, vidas, pontos por desvio e por escudo e bônus
  — acréscimos para partida solo curta. Do original vêm
  a nave no topo, os aliens X subindo com o scroll, o
  fundo que muda aos 500 pontos com o território alien
  e a explosão ao bater.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/space-attack.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-attack.wav` / `space-attack.cas` | `space-attack-basic.wav` / `space-attack-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `space-attack-mono.wav` / `space-attack-mono.cas` | `space-attack-mono-basic.wav` / `space-attack-mono-basic.cas` |
| SG6 em blocos | `space-attack-sg6.wav` / `space-attack-sg6.cas` | `space-attack-sg6-basic.wav` / `space-attack-sg6-basic.cas` |

Na CG6, espaço azul, nave e estrelas grandes amarelas,
aliens X vermelhos, estrelas e escudo verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `space-attack` | `$356A` |
| `space-attack-basic` | `$3748` |
| `space-attack-mono` | `$3537` |
| `space-attack-mono-basic` | `$3715` |
| `space-attack-sg6` | `$3519` |
| `space-attack-sg6-basic` | `$36F7` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê as colunas dos aliens das linhas do topo e desvia
  para a coluna segura mais próxima — fecha os 2 setores
  da cota pelo teclado (o segundo já em território
  alien) e um setor pelo joystick 1, além de movimento,
  altura, escudo, pausa, cota 3 e derrota batendo nos
  aliens de propósito:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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

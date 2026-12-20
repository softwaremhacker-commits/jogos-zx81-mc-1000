# Spider Domain — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 275 da frente ZX 81 - MC 1000. O chefe aranha,
exilado, precisa voltar ao domínio das aranhas cruzando
dois tapetes persas da sala, cheios de armadilhas letais
postas pelos donos da casa — e levando o seu povo: cada
aranha que alcança o portão à direita é resgatada e a
próxima começa a travessia.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wild Asses
and the Lions”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a fábula.
Pela regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Spider Domain**, de **Paul Arthwell** e **Simon
  Hodgkins**;
- revista ***Sinclair Programs***, edição de **maio de
  1985** (página não localizada no texto digitalizado);
- o corpo da edição foi conferido: “Spider Domain is
  based on a program written for the 16K ZX-81 by Paul
  Arthwell and Simon Hodgkins of Wolverhampton”, com a
  descrição do chefe aranha exilado cruzando os dois
  tapetes persas com armadilhas letais rumo ao domínio.
  Não é type-in de Spectrum.

Anti-duplicado: slug `spider-domain`, título, autores e
fonte foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livre (Spider Attack, de outra edição,
é outro jogo). A pasta reservada
`the-wild-asses-and-the-lions/` foi renomeada para
`spider-domain/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  o número de armadilhas nos tapetes: 8/14/22), **B**
  alterna a cota (6 ou 10 aranhas resgatadas), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **O/P** e **A/Z** (ou as direções do joystick 1) andam
  um passo pela grade 12×8 dos dois tapetes. O portão do
  domínio fica na coluna da direita: chegar lá resgata a
  aranha (**+100**) e a próxima começa à esquerda. Passo
  para a direita vale **+2**.
- Pisar numa armadilha custa uma vida e a aranha recomeça
  a travessia. As armadilhas são sorteadas a cada aranha,
  sempre com um caminho livre até o portão.
- **Cota:** 6 aranhas resgatadas (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, resgatadas/cota, vidas e número
  de armadilhas, além da aranha atual e das resgatadas.

## Adaptações declaradas

- Grade 12×8 com os dois tapetes lado a lado e portão à
  direita, no lugar do desenho da listagem; as
  armadilhas são visíveis como manchas nos tapetes (no
  original são armadilhas letais no tapete, sem que a
  descrição pública detalhe a visibilidade).
- Sorteio das armadilhas com caminho sempre existente,
  conferido por busca em largura a cada travessia.
- Vidas, cota, pontos, bônus e níveis por número de
  armadilhas são acréscimos do padrão da frente.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/spider-domain.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `spider-domain.wav` / `spider-domain.cas` | `spider-domain-basic.wav` / `spider-domain-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `spider-domain-mono.wav` / `spider-domain-mono.cas` | `spider-domain-mono-basic.wav` / `spider-domain-mono-basic.cas` |
| SG6 em blocos | `spider-domain-sg6.wav` / `spider-domain-sg6.cas` | `spider-domain-sg6-basic.wav` / `spider-domain-sg6-basic.cas` |

Na CG6, primeiro tapete amarelo e segundo vermelho sobre
fundo azul, aranha amarela de pernas vermelhas,
armadilhas vermelhas e portão verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, tapetes vermelho e
azul em blocos sobre fundo preto, portão verde, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  12×8 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `spider-domain` | `$306F` |
| `spider-domain-basic` | `$324D` |
| `spider-domain-mono` | `$303B` |
| `spider-domain-mono-basic` | `$3219` |
| `spider-domain-sg6` | `$30AA` |
| `spider-domain-sg6-basic` | `$3288` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade, acha o caminho por busca em largura e resgata
  a cota de 6 aranhas no fácil pelo teclado, resgata pelo
  joystick 1 no normal e perde as 3 vidas pisando em
  armadilhas no difícil, além de pausa, cota 10 e Q
  inerte:
  - CG6: **81/81**;
  - RG6: **82/82** (checagem extra preto sobre branco);
  - SG6: **81/81**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

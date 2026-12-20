# Spaceys — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Hen and the Golden
Eggs"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido:

- **Spaceys**, de **Mark Charlton**, trecho de *The Gateway Guide
  to the ZX-81 and ZX-80* (Interface, Londres);
- type-in **ZX81 1K** publicado em *Sinclair Programs*,
  **maio/junho de 1982, p. 9**.

Na descrição pública da revista, uma nave cruza o topo da tela e o
jogador dispara um míssil que pode ser guiado para a esquerda e
para a direita em voo; acertar o meio da nave vale **25 pontos** e
raspar as pontas vale **10 pontos**; depois de 200 naves passarem,
o placar e o recorde são exibidos.

O slug `spaceys` estava livre no catálogo, no `repo/` e em todas as
pastas `sequencia-*/` (conferido antes de fixar, com e sem hífen,
variantes de grafia e a fonte revista + edição + página). A pasta
reservada `the-hen-and-the-golden-eggs/` foi renomeada para
`spaceys/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você comanda o **lançador** na base da tela. Uma **nave** de três
células cruza o topo, entrando por um dos lados; a faixa do topo
mostra a marca na coluna do centro da nave e o entalhe na coluna do
seu lançador. Lance o **míssil** e **guie-o em voo** para os lados
até a fileira da nave: acertar o **centro vale 25 pontos** e as
**pontas valem 10**. Se a nave escapar pelo outro lado, você perde
uma das **3 vidas**.

Adaptações declaradas em relação ao original: as 200 naves viram
cota de acertos (abaixo); há **30 mísseis** no total, um a menos a
cada lançamento, e ficar sem mísseis sem cumprir a cota encerra a
partida; sem míssil na tela, esquerda/direita movem o lançador, e
com míssil em voo as mesmas teclas guiam o míssil; na **metade da
cota** a nave acelera e passa a mudar de fileira (a mudança de
fileira também vale no nível difícil).

- **Cota: 8 ou 12 acertos** (tecla **B** no título). Cumprir a cota
  dá bônus de 100 pontos por vida restante e 2 por míssil restante.
- **A** no título muda o nível (fácil / normal / difícil — muda a
  velocidade da nave); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao
  título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** movem o lançador e guiam o míssil para
  esquerda/direita, **M** lança o míssil. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita movem o lançador e guiam o míssil
  e o botão de fogo lança o míssil.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/spaceys.c`) gera três versões de vídeo, cada
uma com a fita principal em modo de jogo (TLOAD) e a fita reserva
em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `spaceys.wav` / `spaceys.cas` | `spaceys-basic.wav` / `spaceys-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `spaceys-mono.wav` / `spaceys-mono.cas` | `spaceys-mono-basic.wav` / `spaceys-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `spaceys-sg6.wav` / `spaceys-sg6.cas` | `spaceys-sg6-basic.wav` / `spaceys-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na pasta.
Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `spaceys` (CG6 gaming) | `$2D83` |
| `spaceys-basic` (CG6 BASIC) | `$2F61` |
| `spaceys-mono` (RG6 gaming) | `$2DE4` |
| `spaceys-mono-basic` (RG6 BASIC) | `$2FC2` |
| `spaceys-sg6` (SG6 gaming) | `$2E5D` |
| `spaceys-sg6-basic` (SG6 BASIC) | `$303B` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta via
AY-3-8910 com o registrador 7 reescrito a cada varredura e desenho
incremental (sem redesenhar a tela inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três versões,
tudo verde:

- CG6: **82/82**
- RG6: **83/83** (checagem extra de preto sobre branco)
- SG6: **82/82**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q inerte
no teclado, lançador preso à sua linha (A/Z não o tiram dela),
movimento O/P, lançamento com consumo de míssil, piloto automático
mirando à frente da nave, guiando o míssil em voo e acertando até
cumprir a cota, metade da cota, bônus, derrota por naves escapando
sucessivamente no difícil, pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo nem
leitura real no MAME4droid ou em hardware. Ressalvas do modo SG6:
no MC-1000 o SG6 é global (tela inteira em blocos, sem mistura
célula a célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast` (carregamento
rápido em emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/spaceys.c`, `tests/smoke_z80.py`, os 6 previews e, para cada
um dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo, `repo/`
ou anexos — o fechamento é do coordenador.

# Bomb Run — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Woodman and
the Serpent"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Bomb Run**, de **Andrew Kelcey** (de Bewdley,
  Worcestershire);
- type-in para **ZX81** em *Sinclair Programs*,
  **setembro/outubro de 1982**, **p. 23** (índice da edição e
  texto da página conferidos; o texto diz: voar à altura das
  ondas, lançar a bomba no submarino escondido numa caverna e
  depois subir forte para evitar os penhascos, sem subir cedo
  demais por causa da estação de radar no topo do penhasco).

O slug `bomb-run` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página; `bomb-disposal`,
`bomber`, `bouncing-bombs` e `supersonic-bomber` são outros
jogos). A pasta reservada `the-woodman-and-the-serpent/` foi
renomeada para `bomb-run/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Voe **baixo, à altura das ondas**, solte a bomba no
**submarino escondido na caverna** do penhasco e só então
**suba forte** para passar por cima dos penhascos. Subir cedo
demais, com o submarino ainda vivo e o **radar** à frente,
derruba o avião.

- Cada rolamento da costa vale **5 pontos**; afundar o
  submarino vale **+50** e completar a **missão** (26
  rolamentos com o submarino afundado) vale **100 pontos** e
  repõe **3 de tempo**.
- São **3 bombas por missão**; a bomba voa para a frente e
  desce até a fileira das ondas.
- Bater no penhasco, no submarino, ser derrubado pelo radar
  ou zerar o tempo custa uma das 3 vidas. Se o submarino
  escapar, a missão não conta e a próxima começa.
- **Cota: 4 ou 6 missões** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** o penhasco fica mais alto.
- **A** no título muda o nível (fácil / normal / difícil —
  rolamento mais rápido e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: costa que rola com mar, caverna e
penhasco, controle de velocidade em três marchas, 3 bombas
por missão, missões de 26 rolamentos com pontos e reposição
de tempo, radar que derruba quem sobe à fileira dele antes de
afundar o submarino, penhasco mais alto na metade da cota e a
cota são acréscimos do molde sobre a descrição pública (voar
baixo, bombardear o submarino na caverna, subir depois sem
subir cedo demais por causa do radar).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A** sobe, **Z** desce, **O/P** muda a
  velocidade e **M** solta a bomba. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** sobe e desce,
  **esquerda/direita** muda a velocidade e o botão de fogo
  solta a bomba.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/bomb-run.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `bomb-run.wav` / `bomb-run.cas` | `bomb-run-basic.wav` / `bomb-run-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `bomb-run-mono.wav` / `bomb-run-mono.cas` | `bomb-run-mono-basic.wav` / `bomb-run-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `bomb-run-sg6.wav` / `bomb-run-sg6.cas` | `bomb-run-sg6-basic.wav` / `bomb-run-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `bomb-run` (CG6 gaming) | `$33D3` |
| `bomb-run-basic` (CG6 BASIC) | `$35B1` |
| `bomb-run-mono` (RG6 gaming) | `$33F4` |
| `bomb-run-mono-basic` (RG6 BASIC) | `$35D2` |
| `bomb-run-sg6` (SG6 gaming) | `$34DA` |
| `bomb-run-sg6-basic` (SG6 BASIC) | `$36B8` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito a cada varredura e
desenho incremental (sem redesenhar a tela inteira a cada
quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **88/88**
- RG6: **89/89** (checagem extra de preto sobre branco)
- SG6: **88/88**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, subir/descer, mudar a velocidade, soltar a
bomba, piloto automático voando baixo, bombardeando o
submarino e subindo depois do impacto até cumprir a cota,
metade da cota, submarino e radar surgindo, bônus, radar
derrubando quem sobe cedo demais, ficar baixo sem bomba
perdendo vidas até a derrota no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/bomb-run.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

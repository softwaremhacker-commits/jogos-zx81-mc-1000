# Dambusters — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Eagle and the
Arrow"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Dambusters**, de **R Larham**;
- type-in para **ZX81 2K** em *Sinclair Programs*,
  **novembro/dezembro de 1982, p. 27**: o Lancaster sobrevoa
  Hamburgo sob fogo antiaéreo, são **10 barragens** para
  destruir, a bomba **quica** pela rotina do cosseno, a
  posição da barragem é **sorteada** e a bomba é solta com
  qualquer tecla (descrição pública da revista).

O slug `dambusters` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen, variantes `dam-*` e a fonte revista + edição +
página). A pasta reservada `the-eagle-and-the-arrow/` foi
renomeada para `dambusters/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

O **Lancaster** avança sozinho da esquerda para a direita
sobre a água. Ajuste a **velocidade** (O/P) e a **altitude**
(A/Z) e solte a **bomba** (M): ela cai e **quica na água**
em picos de cosseno (fileiras 7-6-5-6-7...). Acertar a
**barragem** na altura da água vale **100 pontos** e repõe
**5 de tempo**; um **salpico** ao lado dela vale **25**. A
cada cinco barragens, uma é **dourada** e vale **+50**
extras. Explosões de **flak** surgem na rota — voar através
delas custa uma das 3 vidas.

- Só **3 passadas** por barragem: erro da bomba, passadas
  esgotadas, flak ou **tempo** (90 / 75 / 60 conforme o
  nível) esgotado custam vida.
- **Cota: 4 ou 6 barragens** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e
  2 por unidade de tempo restante.
- Na **metade da cota** o avião acelera.
- **A** no título muda o nível (fácil / normal / difícil —
  avião mais rápido e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: no original são 10 barragens com a
bomba solta por qualquer tecla; aqui a cota é 4/6 com 3
vidas, o avião avança sozinho com velocidade e altitude
ajustáveis, o flak vira obstáculo na rota, há limite de 3
passadas, salpico, barragem dourada, reposição de tempo e
aceleração na metade da cota — acréscimos do molde.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** freia/acelera, **A/Z** sobe/desce,
  **M** solta a bomba. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** direções ajustam velocidade e altitude e o
  botão de fogo solta a bomba.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/dambusters.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `dambusters.wav` / `dambusters.cas` | `dambusters-basic.wav` / `dambusters-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `dambusters-mono.wav` / `dambusters-mono.cas` | `dambusters-mono-basic.wav` / `dambusters-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `dambusters-sg6.wav` / `dambusters-sg6.cas` | `dambusters-sg6-basic.wav` / `dambusters-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `dambusters` (CG6 gaming) | `$30D3` |
| `dambusters-basic` (CG6 BASIC) | `$32B1` |
| `dambusters-mono` (RG6 gaming) | `$30F8` |
| `dambusters-mono-basic` (RG6 BASIC) | `$32D6` |
| `dambusters-sg6` (SG6 gaming) | `$31D8` |
| `dambusters-sg6-basic` (SG6 BASIC) | `$33B6` |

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

- CG6: **85/85**
- RG6: **86/86** (checagem extra de preto sobre branco)
- SG6: **85/85**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, velocidade por O/P, altitude por A/Z,
soltura contada, piloto automático fugindo do flak e soltando
a bomba na janela do quique até cumprir a cota, metade da
cota, bônus, derrota parado no difícil (passadas esgotadas /
flak), pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/dambusters.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

# Flycatcher — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Raven and the
Swan"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Flycatcher** (autor não consta no índice consultado);
- type-in para **ZX81** em *Sinclair User*, **setembro de
  1982**, **p. 27** (índice de type-ins The Type Fantastic
  conferido: seção ZX80/81, computador 81, gênero jogo,
  BASIC; na mesma edição, Helicopter Landing consta como
  ZX80 e não foi usado).

O slug `flycatcher` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página). A pasta
reservada `the-raven-and-the-swan/` foi renomeada para
`flycatcher/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

Você é o **papa-moscas** no **galho** da fileira de baixo de
uma grade de **16×9**. Ande na horizontal até ficar sob uma
mosca e estique a **língua** na coluna para pegá-la.

- Mosca pega vale **+50 pontos**; de vez em quando surge uma
  **mosca dourada**, que vale **+150**.
- **4 moscas** voam nas fileiras e **descem aos poucos**;
  mosca que chega ao galho **escapa**, e **3 fugas** custam
  uma das **3 vidas**.
- A **vespa** cruza a tela: se a língua a alcança (ela fica
  na frente da mosca da mesma coluna), a **picada** custa uma
  vida.
- **Cota: 10 ou 20 moscas** (tecla **B** no título). Cumprir
  a cota dá bônus de 300 pontos, 100 por vida restante e 2
  por segundo restante.
- Relógio por rodada conforme o nível: **90/60/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Tempo
  esgotado custa uma vida e as moscas já pegas ficam. Na
  **metade da cota** o relógio drena o dobro e as moscas voam
  mais depressa ("METADE TEMPO X2"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o papa-moscas no galho, a língua na
coluna pegando a mosca mais baixa dela, as 4 moscas que
descem e escapam, a vespa que pica, os pontos, o relógio com
3 vidas, a aceleração na metade da cota e a cota são
acréscimos do molde sobre o título do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move o papa-moscas no galho e **M**
  estica a língua. A tecla **Q** é inerte no teclado, porque
  é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** movem no galho e o
  botão de fogo estica a língua.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/flycatcher.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `flycatcher.wav` / `flycatcher.cas` | `flycatcher-basic.wav` / `flycatcher-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `flycatcher-mono.wav` / `flycatcher-mono.cas` | `flycatcher-mono-basic.wav` / `flycatcher-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `flycatcher-sg6.wav` / `flycatcher-sg6.cas` | `flycatcher-sg6-basic.wav` / `flycatcher-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `flycatcher` (CG6 gaming) | `$300D` |
| `flycatcher-basic` (CG6 BASIC) | `$31EB` |
| `flycatcher-mono` (RG6 gaming) | `$3025` |
| `flycatcher-mono-basic` (RG6 BASIC) | `$3203` |
| `flycatcher-sg6` (SG6 gaming) | `$3002` |
| `flycatcher-sg6-basic` (SG6 BASIC) | `$31E0` |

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

O smoke cobre título, A nível, B cota (10 e 20), H ajuda, Q
inerte no teclado, mover o papa-moscas com O/P sem sair do
galho, linguada que erra, moscas e vespa na grade, tempo por
nível, piloto automático alinhando sob a mosca mais perto e
pegando com a língua (desviando da vespa) até cumprir a cota,
metade da cota, cena surgindo, bônus, relógio esgotando até
perder as vidas no difícil, pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/flycatcher.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

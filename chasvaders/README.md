# Chasvaders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Stag and the
Vine"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e
materiais literários —, por isso ele foi substituído,
conforme a regra da frente, por um type-in ZX81 confirmado
ainda não convertido.

- **Chasvaders**, de **Charles King Cox**, de Appleby;
- type-in **ZX80/ZX81** de *Sinclair Programs*,
  **maio/junho de 1982, p. 7** (descrição pública da revista:
  versão de Space Invaders para 1K; cinco Chasvaders pousando
  na Terra e você, com duas bases de mísseis, deve detê-los;
  impossível vencer, pois ao destruir todos surgem outros
  cinco, até você ser explodido ou eles pousarem).

O slug `chasvaders` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen, variantes de grafia e a fonte revista + edição +
página). A pasta reservada `the-stag-and-the-vine/` foi
renomeada para `chasvaders/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

**Cinco invasores** descem balançando em direção ao solo.
Mova a **base** pelas duas fileiras do solo, alinhe a coluna
com um invasor e lance o **míssil** (um por vez). Invasor
derrubado vale **100 pontos**; o **dourado** de cada onda
vale **+50** extras, e interceptar a **bomba** inimiga com o
míssil vale **+25**. Limpar a onda traz **outra cinco**, como
no original.

- Invasor que **pousa** ou **bomba que acerta a base** custa
  uma das 3 vidas.
- O **relógio da missão** (120 / 100 / 80 segundos conforme o
  nível) esgotado também custa uma vida.
- **Cota: 15 ou 25 invasores** (tecla **B** no título), no
  lugar do "impossível vencer" do original. Cumprir a cota dá
  bônus de 100 pontos por vida restante e 2 por segundo
  restante.
- Na **metade da cota** os invasores descem mais rápido.
- **A** no título muda o nível (fácil / normal / difícil —
  descida mais rápida e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: as duas bases de mísseis do original
viraram uma base móvel de dois canos; os invasores soltam
bomba; invasor dourado, cota e relógio da missão substituem a
sobrevivência sem fim.

### Controles

Quem começa a partida escolhe o controle; não misture teclado
e joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** cima/baixo
  (entre as duas fileiras do solo), **M** lança o míssil. A
  tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** direções movem e o botão de fogo lança o
  míssil.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/chasvaders.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `chasvaders.wav` / `chasvaders.cas` | `chasvaders-basic.wav` / `chasvaders-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `chasvaders-mono.wav` / `chasvaders-mono.cas` | `chasvaders-mono-basic.wav` / `chasvaders-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `chasvaders-sg6.wav` / `chasvaders-sg6.cas` | `chasvaders-sg6-basic.wav` / `chasvaders-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `chasvaders` (CG6 gaming) | `$317D` |
| `chasvaders-basic` (CG6 BASIC) | `$335B` |
| `chasvaders-mono` (RG6 gaming) | `$31A3` |
| `chasvaders-mono-basic` (RG6 BASIC) | `$3381` |
| `chasvaders-sg6` (SG6 gaming) | `$3288` |
| `chasvaders-sg6-basic` (SG6 BASIC) | `$3466` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **85/85**
- RG6: **86/86** (checagem extra de preto sobre branco)
- SG6: **85/85**

O smoke cobre título, A nível, B cota (15 e 25), H ajuda, Q
inerte no teclado, movimento por O/P/A/Z, tiro contado,
piloto automático alinhando a base com o invasor mais baixo,
fugindo da bomba e lançando mísseis até cumprir a cota,
metade da cota, bônus, derrota parado no difícil (invasores
pousando), pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas,
ritmo nem leitura real no MAME4droid ou em hardware.
Ressalvas do modo SG6: no MC-1000 o SG6 é global (tela
inteira em blocos, sem mistura célula a célula de texto e
blocos), sem teste em hardware, e o EMU1000 não renderiza
SG6. As fitas usam `-Cz--fast` (carregamento rápido em
emulador); para hardware real pode ser preciso recompilar sem
essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/chasvaders.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

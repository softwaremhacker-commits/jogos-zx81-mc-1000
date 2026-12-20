# Paranoid — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Camel and
Jupiter"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e
materiais literários —, por isso ele foi substituído, conforme
a regra da frente, por um type-in ZX81 confirmado ainda não
convertido.

- **Paranoid**, de **Henry**, de Newcastle-on-Tyne (a inicial
  do autor não está legível no OCR da edição consultada);
- type-in **ZX81 16K** da seção ZX-81 de *Sinclair Programs*,
  **junho de 1983, p. 53** (descrição pública da revista:
  alguém no topo da tela não gosta de você e está atirando
  mísseis; se apanhá-los, você sobrevive por um tempo, mas se
  errar, uma grande linha preta desce lentamente do céu e
  esmaga você).

O slug `paranoid` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com e
sem hífen, variantes de grafia e a fonte revista + edição +
página). A pasta reservada `the-camel-and-jupiter/` foi
renomeada para `paranoid/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O **arremessador** anda no topo da tela soltando **mísseis**
que caem em colunas sorteadas perto dele. Você anda no **chão**
e apanha cada míssil ficando na **mesma coluna** quando ele
chega. Míssil apanhado vale **100 pontos**; a cada cinco
surgidos, um pode ser **dourado** e vale **+50** extras.

- Míssil que **bate no chão** faz a **linha** (preta no RG6,
  vermelha no CG6/SG6, onde a paleta não tem preto) descer uma
  fileira; com **seis fileiras** ela esmaga você e custa uma
  das 3 vidas.
- O **relógio** (90 / 75 / 60 segundos conforme o nível)
  esgotado também custa uma vida.
- **Cota: 12 ou 18 mísseis apanhados** (tecla **B** no
  título). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por segundo restante.
- Na **metade da cota** os mísseis aceleram.
- **A** no título muda o nível (fácil / normal / difícil —
  mísseis mais rápidos e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: até quatro mísseis por vez, com
surgimento escalonado a partir do arremessador; a linha desce
uma fileira por erro e esmaga na sexta (no original ela desce
lentamente até esmagar); míssil dourado, cota, relógio e o
**impulso** (salto de três colunas na direção olhada, com
recarga) são acréscimos desta conversão.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita no chão, **M** impulso.
  A tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** esquerda/direita movem e o botão de fogo dá o
  impulso.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/paranoid.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `paranoid.wav` / `paranoid.cas` | `paranoid-basic.wav` / `paranoid-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `paranoid-mono.wav` / `paranoid-mono.cas` | `paranoid-mono-basic.wav` / `paranoid-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `paranoid-sg6.wav` / `paranoid-sg6.cas` | `paranoid-sg6-basic.wav` / `paranoid-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `paranoid` (CG6 gaming) | `$2D3F` |
| `paranoid-basic` (CG6 BASIC) | `$2F1D` |
| `paranoid-mono` (RG6 gaming) | `$2D62` |
| `paranoid-mono-basic` (RG6 BASIC) | `$2F40` |
| `paranoid-sg6` (SG6 gaming) | `$2E4A` |
| `paranoid-sg6-basic` (SG6 BASIC) | `$3028` |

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

O smoke cobre título, A nível, B cota (12 e 18), H ajuda, Q
inerte no teclado, movimento por O/P no chão (A/Z não tiram do
chão), impulso contado, piloto automático alinhando o jogador
com o míssil mais baixo e apanhando até cumprir a cota, metade
da cota, bônus, derrota parado no difícil (erros descem a
linha até esmagar e zerar as vidas), pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1 (inclusive
o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/paranoid.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

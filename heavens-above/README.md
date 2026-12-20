# Heavens Above — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Bald Man and
the Fly"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Heavens Above**, de **Richard Copper**;
- type-in para **ZX81 16K** em *Sinclair Programs*, **junho de
  1983**, **p. 14** (o índice da edição lista o título na seção
  ZX-81 e a descrição da página confirma título, autor e
  máquina).

O slug `heavens-above` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen, variantes de grafia e a fonte revista +
edição + página). A pasta reservada
`the-bald-man-and-the-fly/` foi renomeada para
`heavens-above/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

**Tijolos chovem do céu** e você, o homem no meio da tela com
a **cesta**, deve **apará-los** — não desviá-los. Os tijolos
caem por **quatro colunas** (a sombra marca a fileira de
pouso); fique sob o tijolo, a até uma coluna de distância,
para aparar. Tijolo perdido **empilha na coluna**; se uma
pilha chegar a **7 tijolos**, à sua altura, você perde uma
das 3 vidas (as pilhas são limpas).

- Aparada vale **100 pontos** e repõe **2 de tempo**; a cada
  cinco tijolos, um é **dourado** e vale **+50** extras.
- **Cota: 15 ou 25 tijolos aparados** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e 2
  por unidade de tempo restante.
- Na **metade da cota** os tijolos caem mais rápido.
- O **tempo esgotado** (90 / 75 / 60 conforme o nível) também
  custa uma vida.
- **A** no título muda o nível (fácil / normal / difícil —
  queda e tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: quatro colunas de queda, aparada a até
1 coluna, pilha de 7 custando vida com limpeza das pilhas,
pontos por aparada, reposição de tempo, tijolo dourado,
aceleração na metade da cota, salto entre colunas, derrubar
pilha com o fogo, cota e bônus são acréscimos do molde sobre
a descrição pública (tijolos que chovem, homem que os apara
com as teclas de cursor e derrota se empilharem até a altura
dele).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** andam com a cesta, **A/Z** saltam para a
  coluna de queda vizinha e **M** derruba um tijolo da pilha
  mais alta, por 5 de tempo. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** andam, **cima/baixo**
  saltam entre colunas e o botão de fogo derruba um tijolo da
  pilha mais alta.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/heavens-above.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD) e
a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `heavens-above.wav` / `heavens-above.cas` | `heavens-above-basic.wav` / `heavens-above-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `heavens-above-mono.wav` / `heavens-above-mono.cas` | `heavens-above-mono-basic.wav` / `heavens-above-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `heavens-above-sg6.wav` / `heavens-above-sg6.cas` | `heavens-above-sg6-basic.wav` / `heavens-above-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `heavens-above` (CG6 gaming) | `$3400` |
| `heavens-above-basic` (CG6 BASIC) | `$35DE` |
| `heavens-above-mono` (RG6 gaming) | `$3423` |
| `heavens-above-mono-basic` (RG6 BASIC) | `$3601` |
| `heavens-above-sg6` (SG6 gaming) | `$34F9` |
| `heavens-above-sg6-basic` (SG6 BASIC) | `$36D7` |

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

- CG6: **91/91**
- RG6: **92/92** (checagem extra de preto sobre branco)
- SG6: **91/91**

O smoke cobre título, A nível, B cota (15 e 25), H ajuda, Q
inerte no teclado, cesta andando e saltando entre colunas,
tijolo perdido empilhando, fogo derrubando a pilha, piloto
automático aparando os tijolos até cumprir a cota, metade da
cota com aceleração, tijolo dourado, bônus, derrota parado no
difícil (pilha cheia ou tempo, até zerar as vidas), pausa com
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
`src/heavens-above.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

# Alien Descender — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Lamp and the
Sun"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Alien Descender**, de **Robert Speel**;
- type-in para **ZX81** (2,5K) em *ZX Computing*,
  **abril/maio de 1983**, **pp. 15–16**, na prévia do livro
  *Better Programming For Your Spectrum And ZX81* (texto da
  edição conferido; a descrição pública diz, em substância:
  o único alien sobrevivente do ataque à Terra caiu no
  Pacífico e afunda por um desfiladeiro estreito no fundo do
  mar; a arma dele destrói o que está diretamente sob os pés,
  mas não protege as asas; trilhas de bombas vêm de baixo e
  há cargas de profundidade maiores, que só quebram com o
  alien centrado exatamente sobre elas; o objetivo é
  sobreviver o máximo possível, com reações lentas debaixo
  d'água e o desfiladeiro estreitando aos poucos).

O slug `alien-descender` estava livre no catálogo, no `repo/`
e em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen e a fonte revista + edição + página).
A pasta reservada `the-lamp-and-the-sun/` foi renomeada para
`alien-descender/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

O alien afunda pelo desfiladeiro, que rola para cima,
serpenteia e **estreita aos poucos**. Guie-o entre as paredes
de rocha sem bater nelas — as **asas** também contam — e sem
deixar as **bombas** (asteriscos) e as **cargas de
profundidade** (largas) que sobem do fundo atingi-lo.

- **M** (ou fogo) atira **diretamente sob os pés**: destrói a
  bomba ou a carga na coluna do alien. A carga só quebra com
  o alien **centrado** sobre ela; tiro fora do centro não a
  destrói ("CENTRE NA CARGA").
- A reação debaixo d'água é lenta: há uma pequena espera
  entre um movimento lateral e o próximo.
- Pontos: **+5 por metro** descido, **+30 por bomba** e
  **+80 por carga** destruída.
- Parede ou impacto custa uma das **3 vidas** e recomeça a
  descida com breve invulnerabilidade.
- **Cota: 60 ou 100 metros** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante.
- Na **metade da cota** o desfiladeiro estreita mais e as
  bombas vêm com mais frequência.
- **A** no título muda o nível (fácil / normal / difícil:
  velocidade de descida e largura inicial do desfiladeiro);
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a cota de profundidade em metros (em
vez de sobreviver sem fim), as 3 vidas com nova descida, os
pontos por metro/bomba/carga, o bônus por vida, o nível A, o
estreitamento extra e as bombas mais frequentes na metade da
cota são acréscimos do molde sobre a descrição pública
(afundar pelo desfiladeiro que estreita, arma sob os pés sem
proteger as asas, bombas de baixo, carga só no centro e
reação lenta).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move o alien para a esquerda/direita e
  **M** atira sob os pés. A tecla **Q** é inerte no teclado,
  porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** move o alien e o botão
  de fogo atira (cima/baixo não têm uso na descida).

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/alien-descender.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `alien-descender.wav` / `alien-descender.cas` | `alien-descender-basic.wav` / `alien-descender-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `alien-descender-mono.wav` / `alien-descender-mono.cas` | `alien-descender-mono-basic.wav` / `alien-descender-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `alien-descender-sg6.wav` / `alien-descender-sg6.cas` | `alien-descender-sg6-basic.wav` / `alien-descender-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `alien-descender` (CG6 gaming) | `$2E0B` |
| `alien-descender-basic` (CG6 BASIC) | `$2FE9` |
| `alien-descender-mono` (RG6 gaming) | `$2E2B` |
| `alien-descender-mono-basic` (RG6 BASIC) | `$3009` |
| `alien-descender-sg6` (SG6 gaming) | `$2EEC` |
| `alien-descender-sg6-basic` (SG6 BASIC) | `$30CA` |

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

- CG6: **82/82**
- RG6: **83/83** (checagem extra de preto sobre branco)
- SG6: **82/82**

O smoke cobre título, A nível, B cota (60 e 100 m), H ajuda,
Q inerte no teclado, mover com O/P, atirar sob os pés, piloto
automático descendo desviando de paredes/bombas e atirando
até cumprir a cota, metade da cota, objetos gerados, bônus,
bater na parede de propósito até perder as vidas no difícil,
pausa com ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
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
`src/alien-descender.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

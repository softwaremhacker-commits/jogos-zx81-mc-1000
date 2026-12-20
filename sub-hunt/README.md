# Sub Hunt — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Ass and the
Grasshopper"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido:

- **Sub Hunt**, type-in **ZX81** publicado em *Home Computing
  Weekly*, **número 4, 29 de março de 1983, pp. 26–27** (o índice
  de type-ins da revista lista *Sub Hunt* para ZX81 nessa edição e
  nessas páginas; o autor não está registrado no índice).

O slug `sub-hunt` estava livre no catálogo, no `repo/` e em todas
as pastas `sequencia-*/` (conferido antes de fixar, com e sem
hífen, a variante `subhunt` e a fonte revista + edição + página).
A pasta reservada `the-ass-and-the-grasshopper/` foi renomeada
para `sub-hunt/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título, com as adaptações declaradas abaixo.

## Como jogar

Você comanda o navio na superfície e caça o submarino que patrulha
embaixo d'água, em profundidade variada (mostrada no placar como
`D`). Ande com o navio até ficar sobre o submarino e solte a
**carga de profundidade**: ela afunda e explode na profundidade do
submarino, acertando se estiver a até uma casa dele. Acerto vale
50 pontos + 1 por segundo restante + 5 por nível de profundidade.

- Carga que erra não custa vida, mas o relógio da rodada continua.
- O **tempo esgotado custa uma das 3 vidas** (o submarino escapa).
- **Cota: 8 ou 12 submarinos afundados** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e 2 por
  segundo restante.
- Na **metade da cota** o submarino acelera, passa a mudar de
  profundidade de vez em quando e o tempo da rodada aperta.
- **A** no título muda o nível (fácil / normal / difícil — tempo
  da rodada de 45 / 30 / 20 segundos e submarino mais rápido);
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta
  ao título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** andam com o navio (A/Z também andam),
  **M** solta a carga. A tecla **Q** é inerte no teclado, porque
  é o "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita (e cima/baixo) andam com o
  navio e o botão de fogo solta a carga.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/sub-hunt.c`) gera três versões de vídeo, cada
uma com a fita principal em modo de jogo (TLOAD) e a fita reserva
em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `sub-hunt.wav` / `sub-hunt.cas` | `sub-hunt-basic.wav` / `sub-hunt-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `sub-hunt-mono.wav` / `sub-hunt-mono.cas` | `sub-hunt-mono-basic.wav` / `sub-hunt-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `sub-hunt-sg6.wav` / `sub-hunt-sg6.cas` | `sub-hunt-sg6-basic.wav` / `sub-hunt-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `sub-hunt` (CG6 gaming) | `$28D7` |
| `sub-hunt-basic` (CG6 BASIC) | `$2AB5` |
| `sub-hunt-mono` (RG6 gaming) | `$28FA` |
| `sub-hunt-mono-basic` (RG6 BASIC) | `$2AD8` |
| `sub-hunt-sg6` (SG6 gaming) | `$296E` |
| `sub-hunt-sg6-basic` (SG6 BASIC) | `$2B4C` |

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

- CG6: **83/83**
- RG6: **84/84** (checagem extra de preto sobre branco)
- SG6: **83/83**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q inerte
no teclado, movimento do navio por O/P e A/Z, carga soltada e
errada de propósito, piloto automático alinhando o navio e
afundando submarinos até cumprir a cota, metade da cota, bônus,
derrota por tempos esgotados sucessivos no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1 (inclusive o
"baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do modo
SG6: no MC-1000 o SG6 é global (tela inteira em blocos, sem
mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/sub-hunt.c`, `tests/smoke_z80.py`, os 6 previews e, para cada
um dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

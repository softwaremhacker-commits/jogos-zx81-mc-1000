# Alien Lure — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Miller, His Son and
the Ass"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários/educacionais —, por isso ele foi substituído, conforme a
regra da frente, por um type-in ZX81 confirmado ainda não convertido:

- **Alien Lure**, de **Sanath Yogasundrum**;
- type-in para o **ZX81/TS1000** publicado em *Sinclair Programs*,
  **julho/agosto de 1982, p. 21**.

Descrição pública do programa, em substância: um jogo que liga a
isca de insetos à batalha contra invasores alienígenas; ao começar,
o jogador escolhe o nível de habilidade **A** ou **P** (amador ou
profissional); é um jogo de armadilha em grade, com o alien se
movendo por inteligência probabilística e uma arma de dois modos.

O slug `alien-lure` estava livre no catálogo, no `repo/` e em todas
as pastas `sequencia-*/` (conferido antes de fixar, com e sem hífen,
e a fonte revista + edição + página). A pasta reservada
`the-miller-his-son-and-the-ass/` foi renomeada para `alien-lure/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você é o caçador num campo de 16×8, com uma faixa de **sensor** no
topo que mostra o blip na coluna do alien. Solte a **isca** no
campo e afaste-se: o alien anda passo a passo, de forma
probabilística, rumo à isca e, ao pisar nela, cai na armadilha
(100 pontos). A arma tem dois modos: o mesmo botão que **solta**
a isca também a **recolhe** (recolher não devolve a isca gasta).
Sem isca no campo, o alien caça **você** — se ele encostar, você
perde uma das **3 vidas**.

- **Iscas: 20** no total, uma a menos a cada isca solta.
- **Cota: 6 ou 10 aliens capturados** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e 5 por
  isca restante.
- Na **metade da cota** o alien anda mais rápido e erra menos o
  rumo (a mira mais certeira também vale no nível difícil).
- **A** no título muda o nível (fácil / normal / difícil — muda a
  velocidade do alien); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao
  título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** andam para esquerda/direita, **A/Z** sobem e
  descem, **M** solta/recolhe a isca. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções andam e o botão de fogo solta/recolhe a
  isca.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/alien-lure.c`) gera três versões de vídeo, cada
uma com a fita principal em modo de jogo (TLOAD) e a fita reserva
em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `alien-lure.wav` / `alien-lure.cas` | `alien-lure-basic.wav` / `alien-lure-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `alien-lure-mono.wav` / `alien-lure-mono.cas` | `alien-lure-mono-basic.wav` / `alien-lure-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `alien-lure-sg6.wav` / `alien-lure-sg6.cas` | `alien-lure-sg6-basic.wav` / `alien-lure-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na pasta.
Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `alien-lure` (CG6 gaming) | `$2E22` |
| `alien-lure-basic` (CG6 BASIC) | `$3000` |
| `alien-lure-mono` (RG6 gaming) | `$2E68` |
| `alien-lure-mono-basic` (RG6 BASIC) | `$3046` |
| `alien-lure-sg6` (SG6 gaming) | `$2E97` |
| `alien-lure-sg6-basic` (SG6 BASIC) | `$3075` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta via
AY-3-8910 com o registrador 7 reescrito a cada varredura e desenho
incremental (sem redesenhar a tela inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três versões,
tudo verde:

- CG6: **83/83**
- RG6: **84/84** (checagem extra de preto sobre branco)
- SG6: **83/83**

O smoke cobre título, A nível, B cota (6 e 10), H ajuda, Q inerte
no teclado, movimento do caçador nas quatro direções, soltar e
recolher a isca com gasto sem devolução, piloto automático soltando
a isca, fugindo para a borda e capturando aliens até cumprir a cota,
metade da cota, bônus, derrota por caçadas sucessivas no difícil,
pausa com ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo nem
leitura real no MAME4droid ou em hardware. Ressalvas do modo SG6:
no MC-1000 o SG6 é global (tela inteira em blocos, sem mistura
célula a célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast` (carregamento
rápido em emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/alien-lure.c`, `tests/smoke_z80.py`, os 6 previews e, para cada
um dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo, `repo/`
ou anexos — o fechamento é do coordenador.

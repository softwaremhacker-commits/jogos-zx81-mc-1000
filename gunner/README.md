# Gunner — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Travelers and the
Bear"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários/educacionais —, por isso ele foi substituído, conforme a
regra da frente, por um type-in ZX81 confirmado ainda não convertido:

- **Gunner**, de **Ian Mylrea**, de Burnham-on-Sea, Essex;
- type-in para o **ZX81 de 16K** publicado em *Sinclair Programs*,
  **maio de 1984, p. 18**.

Descrição pública da página da revista, em substância: o jogador
manobra a mira e a alinha com as aeronaves inimigas que se aproximam
e devem ser destruídas; no original, as teclas **5** e **8** alinham
a mira com o ponto do radar que serve de guia, a tecla **0** atira,
há **100 cartuchos** de munição (um a menos a cada tiro) e, se o
inimigo pousar, ele explode a base do jogador e depois decola.

O slug `gunner` estava livre no catálogo, no `repo/` e em todas as
pastas `sequencia-*/` (conferido antes de fixar, com e sem hífen, e
a fonte revista + edição + página). *Night Gunner* e *Galactic
Gunner*, já convertidos, são outros títulos. A pasta reservada
`the-travelers-and-the-bear/` foi renomeada para `gunner/` só depois
de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você é o artilheiro da base. Um avião inimigo surge no topo do céu
e desce linha a linha em direção à base; a faixa de **radar** no
topo da tela mostra o **blip** na coluna do avião e a marca da sua
mira. Alinhe a mira na mesma coluna do avião e atire: o tiro só
acerta com a mira alinhada, e derrubar o avião ainda alto vale mais
pontos (50 + 10 por linha de altura restante). Se o avião pousar,
ele atinge a base e você perde uma das **3 vidas**.

- **Munição: 100 tiros** no total, um a menos a cada tiro (como no
  original). Ficar sem munição encerra o jogo.
- **Cota: 6 ou 10 aviões derrubados** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e 2 por
  tiro restante.
- Na **metade da cota** o avião desce mais rápido e passa a derivar
  de lado ao descer (a deriva também vale no nível difícil).
- **A** no título muda o nível (fácil / normal / difícil — muda a
  velocidade de descida do avião); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao
  título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** movem a mira para esquerda/direita, **A/Z**
  sobem/descem a mira nas linhas baixas, **M** atira. A tecla **Q**
  é inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem a mira e o botão de fogo atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/gunner.c`) gera três versões de vídeo, cada
uma com a fita principal em modo de jogo (TLOAD) e a fita reserva
em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `gunner.wav` / `gunner.cas` | `gunner-basic.wav` / `gunner-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `gunner-mono.wav` / `gunner-mono.cas` | `gunner-mono-basic.wav` / `gunner-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `gunner-sg6.wav` / `gunner-sg6.cas` | `gunner-sg6-basic.wav` / `gunner-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na pasta.
Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `gunner` (CG6 gaming) | `$2BD9` |
| `gunner-basic` (CG6 BASIC) | `$2DB7` |
| `gunner-mono` (RG6 gaming) | `$2C1B` |
| `gunner-mono-basic` (RG6 BASIC) | `$2DF9` |
| `gunner-sg6` (SG6 gaming) | `$2CE8` |
| `gunner-sg6-basic` (SG6 BASIC) | `$2EC6` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta via
AY-3-8910 com o registrador 7 reescrito a cada varredura e desenho
incremental (sem redesenhar a tela inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três versões,
tudo verde:

- CG6: **81/81**
- RG6: **82/82** (checagem extra de preto sobre branco)
- SG6: **81/81**

O smoke cobre título, A nível, B cota (6 e 10), H ajuda, Q inerte
no teclado, movimento da mira nas quatro direções, tiro errado com
consumo de munição, piloto automático alinhando a mira no blip e
derrubando aviões até cumprir a cota, metade da cota, bônus, derrota
por pousos sucessivos no difícil, pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo nem
leitura real no MAME4droid ou em hardware. Ressalvas do modo SG6:
no MC-1000 o SG6 é global (tela inteira em blocos, sem mistura
célula a célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast` (carregamento
rápido em emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/gunner.c`, `tests/smoke_z80.py`, os 6 previews e, para cada um
dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo, `repo/`
ou anexos — o fechamento é do coordenador.

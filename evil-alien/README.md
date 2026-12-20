# Evil Alien — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Dog and
the Wolf"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Evil Alien**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Spacegames*
  (Usborne, **1982**), **p. 8** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `evil-alien` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen, variantes de grafia e a fonte livro + ano +
página). A pasta reservada `the-dog-and-the-wolf/` foi
renomeada para `evil-alien/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

**Elron**, o alien maligno, está invisível numa **grade
tridimensional** (X, Y e distância/profundidade, de 0 a 9 no
original). Você tem **quatro bombas espaciais** por alien:
mire a posição X/Y, escolha a profundidade e exploda a bomba
antes que Elron capture você.

- A grade útil é **6×6×6 / 8×8×8 / 10×10×10** conforme o
  nível (a faixa 0 a 9 do original é o nível difícil),
  desenhada sobre a grade 10×10 numerada.
- Erro dá **dicas de direção**: **E** leste, **O** oeste,
  **N** norte, **S** sul, **FUNDO** ou **RASO** (e `X=`,
  `Y=`, `D=` quando o eixo já está certo), e a bomba errada
  fica marcada com um X na grade.
- Acerto vale **100 pontos + 25 por bomba restante**; a cada
  três aliens, um é **raro** e vale **+50** extras.
- Gastar as 4 bombas ou o **tempo** (75 / 60 / 45 conforme
  o nível) custa uma das 3 vidas e revela Elron.
- **Cota: 3 ou 5 aliens explodidos** (tecla **B** no
  título). Cumprir a cota dá bônus de 100 pontos por vida
  restante e 2 por unidade de tempo restante.
- Na **metade da cota**, Elron **se move** uma casa após
  cada bomba errada.
- **A** no título muda o nível (fácil / normal / difícil —
  grade maior e tempo menor); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: grade 6/8/10 conforme o nível, mira
com cursor em X/Y e escolha separada da profundidade, dicas
de direção após cada erro, tempo por alien, 3 vidas, alien
raro e o movimento na metade da cota são acréscimos do molde
sobre a descrição pública (Elron invisível na grade 3D 0 a 9
e quatro bombas para explodi-lo antes da captura).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** movem a mira em X, **A/Z** em Y;
  **M** confirma e passa à profundidade, **A/Z** (ou os
  dígitos **0–9**) escolhem a profundidade, **O** volta à
  mira e **M** explode a bomba. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem a mira (e a profundidade,
  na segunda etapa; esquerda volta à mira) e o botão de
  fogo confirma/explode.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/evil-alien.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds
e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `evil-alien.wav` / `evil-alien.cas` | `evil-alien-basic.wav` / `evil-alien-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `evil-alien-mono.wav` / `evil-alien-mono.cas` | `evil-alien-mono-basic.wav` / `evil-alien-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `evil-alien-sg6.wav` / `evil-alien-sg6.cas` | `evil-alien-sg6-basic.wav` / `evil-alien-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `evil-alien` (CG6 gaming) | `$33DE` |
| `evil-alien-basic` (CG6 BASIC) | `$35BC` |
| `evil-alien-mono` (RG6 gaming) | `$3403` |
| `evil-alien-mono-basic` (RG6 BASIC) | `$35E1` |
| `evil-alien-sg6` (SG6 gaming) | `$3483` |
| `evil-alien-sg6-basic` (SG6 BASIC) | `$3661` |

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

- CG6: **97/97**
- RG6: **98/98** (checagem extra de preto sobre branco)
- SG6: **97/97**

O smoke cobre título, A nível, B cota (3 e 5), H ajuda, Q
inerte no teclado, grade 6/8/10 e tempos por nível, bomba
errada com marca na grade e dicas coerentes, profundidade
por dígito e volta à mira, piloto automático explodindo os
aliens até cumprir a cota, metade da cota com Elron se
movendo após o erro, bônus, derrota parado no difícil e sem
bombas, pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/evil-alien.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

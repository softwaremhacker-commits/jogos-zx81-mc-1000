# Wormy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Sick Lion"**
(fábula de Esopo). Nas buscas não foi confirmada nenhuma edição
ZX81/TS1000 desse título — só a fábula —, por isso ele foi
substituído, conforme a regra da frente, por um type-in ZX81
confirmado ainda não convertido.

- **Wormy**, de **John Taylor** (de Stafford);
- type-in para **ZX81 16K** em *Sinclair Programs*, **março de
  1984**, **p. 47** (seção ZX-81 da edição, na mesma página de
  Zap-Zap; o texto da edição confirma máquina, autor e a
  descrição: minhoca hiperativa presa numa caixa eletrificada,
  bater nas paredes ou na própria cauda mata, sobreviver o
  máximo possível, com as teclas de cursor 5 a 8 no original).

Candidatos cogitados antes e descartados na conferência: Tree
Eaters e Flite (*Sinclair Programs*, janeiro de 1984) são para
o Spectrum 16K, não ZX81; Duckshoot/Duckpond (dezembro de 1983)
e Jail Break (fevereiro de 1984) já estavam convertidos com
grafia variante (Duck Shoot, Duck Pond e Jailbreak). O slug
`wormy` estava livre no catálogo, no `repo/` e em todas as
pastas `sequencia-*/` (conferido antes de fixar, com e sem
hífen, variantes de grafia e a fonte revista + edição +
página; Death Worm, já convertido, é outro jogo, de outra
fonte). A pasta reservada `the-sick-lion/` foi renomeada para
`wormy/` só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

A **minhoca** anda sem parar dentro da **caixa eletrificada**.
Vire com as teclas de direção (a ré é ignorada: virar de volta
sobre a própria cauda não vale) e coma as **maçãs**: cada uma
vale **10 pontos**, faz a minhoca **crescer** um segmento e
repõe **3 de tempo**; a cada cinco, uma é **dourada** e vale
**+50** extras.

- Bater na **parede eletrificada**, numa **faísca** ou na
  **própria cauda**, ou ficar **sem tempo** (90 / 75 / 60
  conforme o nível), custa uma das 3 vidas.
- **Cota: 8 ou 12 maçãs** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** surgem **faíscas elétricas** dentro da
  caixa e a minhoca acelera.
- **A** no título muda o nível (fácil / normal / difícil —
  mais rápida e com menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: maçãs que fazem crescer e valem
pontos, maçã dourada a cada cinco, comer repõe tempo, cota e
bônus, faíscas dentro da caixa na metade da cota, tempo limite
e 3 vidas são acréscimos do molde sobre a descrição pública
(minhoca hiperativa na caixa eletrificada; parede ou cauda
mata; sobreviver o máximo possível).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** esquerda/direita, **A/Z** sobe/desce. A
  tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** esquerda/direita/cima/baixo viram a minhoca.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/wormy.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `wormy.wav` / `wormy.cas` | `wormy-basic.wav` / `wormy-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `wormy-mono.wav` / `wormy-mono.cas` | `wormy-mono-basic.wav` / `wormy-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `wormy-sg6.wav` / `wormy-sg6.cas` | `wormy-sg6-basic.wav` / `wormy-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `wormy` (CG6 gaming) | `$3050` |
| `wormy-basic` (CG6 BASIC) | `$322E` |
| `wormy-mono` (RG6 gaming) | `$3070` |
| `wormy-mono-basic` (RG6 BASIC) | `$324E` |
| `wormy-sg6` (SG6 gaming) | `$3158` |
| `wormy-sg6-basic` (SG6 BASIC) | `$3336` |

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

- CG6: **81/81**
- RG6: **82/82** (checagem extra de preto sobre branco)
- SG6: **81/81**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, viradas por O/P/A/Z com ré ignorada, piloto
automático (busca em largura até a maçã, desviando de paredes,
faíscas e da própria cauda) comendo até cumprir a cota,
metade da cota com faíscas, bônus, derrota batendo na parede
no difícil até zerar as vidas, pausa com ESPAÇO/ENTER/R/T e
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
`src/wormy.c`, `tests/smoke_z80.py`, os 6 previews e, para cada
um dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

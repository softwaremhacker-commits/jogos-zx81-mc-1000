# Evasion — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The
Tortoise and the Birds"** (fábula de Esopo). Nas buscas
não foi confirmada nenhuma edição ZX81/TS1000 desse
título — só a fábula —, por isso ele foi substituído,
conforme a regra da frente, por um type-in ZX81
confirmado ainda não convertido.

- **Evasion**, de **Peter Hawkin**;
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **maio de 1983**, **p. 24** (seção ZX-81 do sumário,
  conferido no corpo da edição: "16K ZX-81"). A
  descrição pública da revista diz que o homem come as
  cápsulas de pontos, as paredes mortais surgem ao
  redor dele e a pílula de fuga leva a um nível mais
  difícil, com bônus de 300 pontos. Um candidato
  anterior, Applejack (*Sinclair Programs*, abril de
  1984, p. 50), foi descartado por já estar convertido
  como Apple Jack.

O slug `evasion` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen, e a fonte revista + edição +
página). A pasta reservada
`the-tortoise-and-the-birds/` foi renomeada para
`evasion/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

Você é o **homem** numa arena **16×9**. Coma as
**cápsulas de pontos** enquanto **paredes mortais**
surgem ao seu redor, tentando cercá-lo. Depois de 4
cápsulas da rodada surge a **pílula de fuga**: pegue-a
para fugir para a rodada seguinte, mais difícil.

- Cápsula vale **+10 pontos** e **+3 segundos** de
  relógio; a pílula de fuga vale **+300 pontos** e
  conta uma fuga, como o bônus do original.
- Bater numa parede custa uma das **3 vidas**; ficar
  cercado sem saída sufoca em 5 segundos ("CERCADO!
  SOPRE!"); tempo esgotado também custa vida.
- **M** (ou fogo) é o **sopro**: quebra as paredes
  vizinhas, **+5 pontos** cada, com recarga de 3
  segundos.
- **Cota: 3 ou 5 fugas** (tecla **B** no título).
  Cumprir a cota dá bônus de 300 pontos, 100 por vida
  restante e 2 por segundo restante.
- Relógio por rodada conforme o nível: **90/60/35
  segundos** (fácil / normal / difícil, tecla **A** no
  título); o nível também acelera o surgimento das
  paredes. Na **metade da cota** as paredes surgem no
  dobro do ritmo ("METADE PAREDES X2"). **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título.

Adaptações declaradas: a arena 16×9, a cápsula valer
tempo, a pílula surgir após 4 cápsulas, o sufoco por
cerco, o sopro que quebra paredes vizinhas, o relógio
com 3 vidas, a aceleração na metade da cota e a cota
são acréscimos do molde sobre a descrição do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** move o homem na horizontal,
  **A/Z** na vertical e **M** sopra. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** as **quatro direções** movem o homem
  e o botão de fogo sopra.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/evasion.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `evasion.wav` / `evasion.cas` | `evasion-basic.wav` / `evasion-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `evasion-mono.wav` / `evasion-mono.cas` | `evasion-mono-basic.wav` / `evasion-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `evasion-sg6.wav` / `evasion-sg6.cas` | `evasion-sg6-basic.wav` / `evasion-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o
`.map` na pasta. Compilação com o z88dk `+mc1000` local
do projeto Freeway, `-Cz--audio -Cz--fast`, pelo
`./build.sh`, que confere **BSS_END < $4000** nos seis
builds:

| Build | BSS_END |
| --- | --- |
| `evasion` (CG6 gaming) | `$312C` |
| `evasion-basic` (CG6 BASIC) | `$330A` |
| `evasion-mono` (RG6 gaming) | `$314E` |
| `evasion-mono-basic` (RG6 BASIC) | `$332C` |
| `evasion-sg6` (SG6 gaming) | `$31CB` |
| `evasion-sg6-basic` (SG6 BASIC) | `$33A9` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a
cada varredura e desenho incremental (sem redesenhar a
tela inteira a cada quadro). Na CG6 o fundo é azul, as
paredes vermelhas, as cápsulas e o homem amarelos e a
pílula verde. Na SG6, como cada bloco 2×3 tem uma cor
só, a arena vira blocos coloridos e o placar é
desenhado em blocos.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas
três versões, tudo verde:

- CG6: **89/89**
- RG6: **90/90** (checagem extra de preto sobre branco)
- SG6: **89/89**

O smoke cobre título, A nível, B cota (3 e 5), H ajuda,
Q inerte no teclado, mover o homem com O/P/A/Z, sopro
com M, tempo por nível, piloto automático que come as
cápsulas e pega a pílula com busca BFS fugindo das
paredes até cumprir a cota, metade da cota, cena
surgindo, bônus, cercado/tempo esgotando até perder as
vidas no difícil, pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q
descendo o homem).

O smoke **não** prova carregamento de fita, cores
exatas, ritmo nem leitura real no MAME4droid ou em
hardware. Ressalvas do modo SG6: no MC-1000 o SG6 é
global (tela inteira em blocos, sem mistura célula a
célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast`
(carregamento rápido em emulador); para hardware real
pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/evasion.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos — o fechamento é do
coordenador.

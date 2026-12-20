# Rifle Range — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Swan and
the Goose"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula —, por isso ele foi substituído, conforme a regra
da frente, por um type-in ZX81 confirmado ainda não
convertido.

- **Rifle Range**, de **Eve Gorton**;
- type-in para **ZX81** em *Sinclair User*, **setembro de
  1982**, **p. 31** (índice de type-ins The Type Fantastic
  conferido: seção ZX80/81, computador 81, gênero jogo,
  BASIC; no corpo da edição, a descrição fala de atirar
  numa fileira móvel de patos de feira, 16 patos, balas
  sem limite e classe de atirador; na mesma edição,
  Helicopter Landing consta como ZX80 e não foi usado).

O slug `rifle-range` estava livre no catálogo, no `repo/`
e em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen e a fonte revista + edição +
página). A pasta reservada `the-swan-and-the-goose/` foi
renomeada para `rifle-range/` só depois de confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Você move a **mira** do rifle numa grade de **16×9** sobre
o **balcão** da barraca de feira, atrás dos **patos** que
atravessam as fileiras.

- **4 patos** atravessam as fileiras e mudam de fileira.
  Atirar com a mira sobre o pato vale **+50 pontos**; de
  vez em quando surge um pato **dourado**, que vale
  **+150**.
- **3 tiros errados** na rodada custam uma das **3
  vidas**. A **garrafa verde** passeia em diagonal pela
  barraca: atirar nela também custa uma vida.
- **Cota: 12 ou 24 patos** (tecla **B** no título).
  Cumprir a cota dá bônus de 300 pontos, 100 por vida
  restante e 2 por segundo restante, e a tela final dá a
  **classe de atirador** (1, 2 ou 3) conforme os tiros
  gastos.
- Relógio por rodada conforme o nível: **90/60/30
  segundos** (fácil / normal / difícil, tecla **A** no
  título). Tempo esgotado custa uma vida e os patos já
  acertados ficam. Na **metade da cota** o relógio drena
  o dobro e os patos aceleram ("METADE TEMPO X2"). **H**
  mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a mira que anda nas quatro
direções sobre o balcão, os 4 patos que atravessam e
mudam de fileira, o pato dourado, os 3 erros que custam
vida, a garrafa verde proibida, os pontos, o relógio com
3 vidas, a aceleração na metade da cota, a cota e a
classe de atirador por tiros gastos são acréscimos do
molde sobre o título e a descrição do type-in (fileira
móvel de patos de feira, balas sem limite e classe de
atirador).

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** move a mira na horizontal, **A/Z**
  sobe e desce a mira e **M** atira. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** as **quatro direções** movem a mira e o
  botão de fogo atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/rifle-range.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `rifle-range.wav` / `rifle-range.cas` | `rifle-range-basic.wav` / `rifle-range-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `rifle-range-mono.wav` / `rifle-range-mono.cas` | `rifle-range-mono-basic.wav` / `rifle-range-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `rifle-range-sg6.wav` / `rifle-range-sg6.cas` | `rifle-range-sg6-basic.wav` / `rifle-range-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do
projeto Freeway, `-Cz--audio -Cz--fast`, pelo
`./build.sh`, que confere **BSS_END < $4000** nos seis
builds:

| Build | BSS_END |
| --- | --- |
| `rifle-range` (CG6 gaming) | `$3168` |
| `rifle-range-basic` (CG6 BASIC) | `$3346` |
| `rifle-range-mono` (RG6 gaming) | `$3180` |
| `rifle-range-mono-basic` (RG6 BASIC) | `$335E` |
| `rifle-range-sg6` (SG6 gaming) | `$319D` |
| `rifle-range-sg6-basic` (SG6 BASIC) | `$337B` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro). Na CG6 o fundo é azul, os patos e
textos são amarelos, o dourado e a mira são vermelhos e a
garrafa e o balcão são verdes; na SG6, como cada bloco
2×3 tem uma cor só, a garrafa sai azul e o balcão verde.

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

O smoke cobre título, A nível, B cota (12 e 24), H ajuda,
Q inerte no teclado, mover a mira com O/P/A/Z, atirar com
M, patos e garrafa na grade, tempo por nível, piloto
automático perseguindo o pato mais perto com a mira e
atirando (sem atirar na garrafa) até cumprir a cota,
metade da cota, cena surgindo, bônus, relógio esgotando
até perder as vidas no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q descendo a mira).

O smoke **não** prova carregamento de fita, cores exatas,
ritmo nem leitura real no MAME4droid ou em hardware.
Ressalvas do modo SG6: no MC-1000 o SG6 é global (tela
inteira em blocos, sem mistura célula a célula de texto e
blocos), sem teste em hardware, e o EMU1000 não renderiza
SG6. As fitas usam `-Cz--fast` (carregamento rápido em
emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/rifle-range.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos — o fechamento é do
coordenador.

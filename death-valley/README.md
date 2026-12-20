# Death Valley — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Serpent and
the Eagle"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido. (Um primeiro
substituto cogitado, *Alien Snipers*, colidiu com a pasta de
outro conversor da mesma sequência e foi abandonado.)

- **Death Valley**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Spacegames*
  (Usborne, **1982**), **p. 22** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `death-valley` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen e a fonte livro + ano + página). A pasta
reservada `the-serpent-and-the-eagle/` foi renomeada para
`death-valley/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Voe pelo **vale da morte**, que torce e vira: as paredes de
rocha rolam sem parar e bater nelas desintegra a nave.

- A nave sobe e desce entre as paredes; cada rolamento vale
  **5 pontos** e cada **trecho** de 20 rolamentos vale
  **100 pontos** e repõe **3 de tempo**.
- No meio de cada trecho surge um **cristal** no centro do
  vale: pegá-lo vale **+50**.
- O **pulso** quebra a rocha da coluna à frente da nave, mas
  são só **3 pulsos por vida**.
- Bater na parede ou zerar o tempo custa uma das 3 vidas.
- **Cota: 4 ou 6 trechos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** o vale estreita.
- **A** no título muda o nível (fácil / normal / difícil —
  rolamento mais rápido e menos tempo); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: vale que rola com paredes de rocha,
controle de velocidade em três marchas, pulso que quebra a
rocha, cristal no meio do trecho, trechos de 20 rolamentos
com pontos e reposição de tempo, vale mais estreito na metade
da cota e cota são acréscimos do molde sobre a descrição
pública (voar pelo vale que torce e vira, sem bater nas
paredes, ou a nave se desintegra).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A** sobe, **Z** desce, **O/P** muda a
  velocidade e **M** emite o pulso. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** sobe e desce,
  **esquerda/direita** muda a velocidade e o botão de fogo
  emite o pulso.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/death-valley.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `death-valley.wav` / `death-valley.cas` | `death-valley-basic.wav` / `death-valley-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `death-valley-mono.wav` / `death-valley-mono.cas` | `death-valley-mono-basic.wav` / `death-valley-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `death-valley-sg6.wav` / `death-valley-sg6.cas` | `death-valley-sg6-basic.wav` / `death-valley-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `death-valley` (CG6 gaming) | `$3109` |
| `death-valley-basic` (CG6 BASIC) | `$32E7` |
| `death-valley-mono` (RG6 gaming) | `$3126` |
| `death-valley-mono-basic` (RG6 BASIC) | `$3304` |
| `death-valley-sg6` (SG6 gaming) | `$320E` |
| `death-valley-sg6-basic` (SG6 BASIC) | `$33EC` |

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

- CG6: **87/87**
- RG6: **88/88** (checagem extra de preto sobre branco)
- SG6: **87/87**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, subir/descer, mudar a velocidade, pulso,
piloto automático seguindo o centro do vale até cumprir a
cota, metade da cota, cristal, bônus, bater na parede
perdendo vidas até a derrota no difícil, pausa com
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
`src/death-valley.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

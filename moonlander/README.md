# Moonlander — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Wolf and
the Shepherd"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido.

- **Moonlander**, de **Daniel Isaaman e Jenny Tyler**;
- type-in para **ZX81/TS1000** em *Computer Spacegames*
  (Usborne, **1982**), **p. 12** (o livro traz as listagens
  para o ZX81, com linhas de conversão para Spectrum, BBC,
  VIC-20, TRS-80, PET e Apple; o índice confirma título e
  página).

O slug `moonlander` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen e a fonte livro + ano + página). A pasta
reservada `the-wolf-and-the-shepherd/` foi renomeada para
`moonlander/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Você comanda o **módulo lunar** descendo para a superfície
da Lua. A cada turno o computador mostra **altura**,
**velocidade** de descida e **combustível**, e você escolhe
quanto queimar, de **0 a 30**:

- Queima **5** mantém a velocidade; maior reduz, menor deixa
  a gravidade acelerar a descida.
- Pouso seguro com velocidade de impacto **até 5**;
  impacto **até 1** é pouso perfeito e vale **+50** extras.
  Bater mais rápido custa uma das 3 vidas.
- Pouso vale **100 pontos** mais o **combustível restante**
  e repõe **5 de tempo**; a cada três descidas a plataforma
  é **dourada** e vale **+50** extras.
- **Cota: 4 ou 6 pousos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** a gravidade sobe para 6 (queima 6
  passa a manter a velocidade).
- **A** no título muda o nível (fácil / normal / difícil —
  combustível 180/160/140, tempo menor e, no difícil,
  velocidade inicial maior); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: medidor de queima, ajuste de 1 em 1
e de 10 em 10, plataforma e astronauta na superfície, pontos
por combustível restante, pouso perfeito, plataforma
dourada, gravidade maior na metade da cota e cota são
acréscimos do molde sobre a descrição pública (altura,
velocidade e combustível a cada turno, queima de 0 a 30,
queima 5 mantendo a velocidade e pouso com a velocidade
perto de zero). As descidas seguintes variam altura,
velocidade e combustível.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ajusta a queima de 1 em 1, **A/Z**
  de 10 em 10, **M** queima. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** ajusta de 1 em 1,
  **cima/baixo** de 10 em 10 e o botão de fogo queima.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/moonlander.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `moonlander.wav` / `moonlander.cas` | `moonlander-basic.wav` / `moonlander-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `moonlander-mono.wav` / `moonlander-mono.cas` | `moonlander-mono-basic.wav` / `moonlander-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `moonlander-sg6.wav` / `moonlander-sg6.cas` | `moonlander-sg6-basic.wav` / `moonlander-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `moonlander` (CG6 gaming) | `$33C5` |
| `moonlander-basic` (CG6 BASIC) | `$35A3` |
| `moonlander-mono` (RG6 gaming) | `$33EC` |
| `moonlander-mono-basic` (RG6 BASIC) | `$35CA` |
| `moonlander-sg6` (SG6 gaming) | `$346F` |
| `moonlander-sg6-basic` (SG6 BASIC) | `$364D` |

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

- CG6: **93/93**
- RG6: **94/94** (checagem extra de preto sobre branco)
- SG6: **93/93**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, ajuste da queima de 1 e de 10, queima 5
mantendo a velocidade, piloto automático calculando a
queima pelo perfil de velocidade e pousando até cumprir a
cota, metade da cota, plataforma dourada, bônus, batida
queimando 0 perdendo vidas e derrota no difícil, pausa com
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
`src/moonlander.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

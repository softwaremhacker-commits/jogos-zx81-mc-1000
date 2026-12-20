# Hunchback — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The
Weasel and the Mice"** (fábula de Esopo). Nas buscas
não foi confirmada nenhuma edição ZX81/TS1000 desse
título — só a fábula —, por isso ele foi substituído,
conforme a regra da frente, por um type-in ZX81
confirmado ainda não convertido.

- **Hunchback**, de **Andrew Carpenter**;
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **fevereiro de 1985** (página não localizada no
  texto digitalizado, conferido no corpo da edição:
  o texto fala dos donos do 16K ZX-81 e descreve o
  corcunda vivendo no muro do castelo, o malfeitor
  atirando pires nele, avançar com 8, voltar com 5
  e pular com 0; pires que acerta derruba do muro).
  Candidatos anteriores descartados por já estarem
  convertidos: The Crossing e Brake Now (*Sinclair
  Programs*, janeiro de 1985) e Darts (mesma edição
  de fevereiro de 1985).

O slug `hunchback` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/`
(conferido antes de fixar, com e sem hífen, e a
fonte revista + edição). A pasta reservada
`the-weasel-and-the-mice/` foi renomeada para
`hunchback/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir da descrição pública
da revista, com as adaptações declaradas abaixo.

## Como jogar

Você é o **corcunda** no **muro do castelo**, de 16
colunas, entre duas torres. Atravesse até a **porta
da torre** da direita desviando dos **pires** que o
malfeitor atira da torre.

- **Pires baixo**: **pule** por cima. **Pires alto**:
  **abaixe** para ele passar por cima da cabeça.
  Pires que acerta — ou tempo esgotado — custa uma
  das **3 vidas**.
- **Sinos** no muro valem **+20 pontos** e **+2
  segundos**; avançar para coluna nova vale **+5**;
  pires que sai da tela sem acertar vale **+10** de
  desvio; chegar à porta vale **+300** e conta uma
  travessia.
- **Cota: 3 ou 5 travessias** (tecla **B** no
  título). Cumprir a cota dá bônus de 300 pontos,
  100 por vida restante e 2 por segundo restante.
- Relógio por travessia conforme o nível: **75/55/35
  segundos** (fácil / normal / difícil, tecla **A**
  no título); o nível também acelera os pires. Na
  **metade da cota** os pires vêm no dobro do ritmo
  ("METADE PIRES X2"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título.

Adaptações declaradas: o muro de 16 colunas com
torres e porta, os pires baixo e alto com pulo e
abaixar, os sinos, os pontos por avanço e desvio, o
relógio com 3 vidas, a aceleração na metade da cota
e a cota são acréscimos do molde sobre a descrição
do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** move o corcunda no muro,
  **A** ou **M** pula e **Z** abaixa. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** movem, **cima**
  ou **fogo** pula e **baixo** abaixa.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/hunchback.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de
jogo (TLOAD) e a fita reserva em BASIC (`LOAD` +
`RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `hunchback.wav` / `hunchback.cas` | `hunchback-basic.wav` / `hunchback-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `hunchback-mono.wav` / `hunchback-mono.cas` | `hunchback-mono-basic.wav` / `hunchback-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `hunchback-sg6.wav` / `hunchback-sg6.cas` | `hunchback-sg6-basic.wav` / `hunchback-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o
`.map` na pasta. Compilação com o z88dk `+mc1000`
local do projeto Freeway, `-Cz--audio -Cz--fast`,
pelo `./build.sh`, que confere **BSS_END < $4000**
nos seis builds:

| Build | BSS_END |
| --- | --- |
| `hunchback` (CG6 gaming) | `$3226` |
| `hunchback-basic` (CG6 BASIC) | `$3404` |
| `hunchback-mono` (RG6 gaming) | `$3246` |
| `hunchback-mono-basic` (RG6 BASIC) | `$3424` |
| `hunchback-sg6` (SG6 gaming) | `$31D9` |
| `hunchback-sg6-basic` (SG6 BASIC) | `$33B7` |

Modo de jogo do MC-1000, IRQ própria, matriz de
teclado direta via AY-3-8910 com o registrador 7
reescrito a cada varredura e desenho incremental
(sem redesenhar a tela inteira a cada quadro). Na
CG6 o céu é azul, o muro vermelho, o corcunda e os
sinos amarelos e a porta verde. Na SG6, como cada
bloco 2×3 tem uma cor só, o muro vira blocos
coloridos e o placar é desenhado em blocos.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**,
nas três versões, tudo verde:

- CG6: **91/91**
- RG6: **92/92** (checagem extra de preto sobre
  branco)
- SG6: **91/91**

O smoke cobre título, A nível, B cota (3 e 5), H
ajuda, Q inerte no teclado, mover o corcunda com
O/P, abaixar com Z, pular com M, tempo por nível,
piloto automático que atravessa o muro pulando os
pires baixos e abaixando para os altos até cumprir
a cota, metade da cota, cena surgindo, bônus,
pires/tempo tirando as vidas no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q abaixando o corcunda).

O smoke **não** prova carregamento de fita, cores
exatas, ritmo nem leitura real no MAME4droid ou em
hardware. Ressalvas do modo SG6: no MC-1000 o SG6 é
global (tela inteira em blocos, sem mistura célula a
célula de texto e blocos), sem teste em hardware, e
o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para
hardware real pode ser preciso recompilar sem essa
opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/hunchback.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável,
`.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos — o fechamento é do
coordenador.

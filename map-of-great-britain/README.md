# Map of Great Britain — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Goat and the
Goat-herd"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Map of Great Britain**, de **William Turner** (12 anos,
  Staunton, Gloucester);
- programa educacional do mês para **ZX81 16K** em *Sinclair
  Programs*, **março de 1984**, **p. 34** (corpo da edição
  conferido; a descrição pública diz, em substância, que o
  programa começa com um mapa da Grã-Bretanha e dos países
  vizinhos, que **L/E/B/C** fazem piscar um ponto para
  localizar Londres, Edimburgo, Belfast e Cardiff, que
  **2–5** mostram mapas dessas capitais, **1** volta ao mapa
  original e **0** encerra).

O slug `map-of-great-britain` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen e a fonte revista + edição +
página; `battle-of-britain` e `great-britain-ltd` são outros
jogos). A pasta reservada `the-goat-and-the-goat-herd/` foi
renomeada para `map-of-great-britain/` só depois de confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O mapa da Grã-Bretanha (e da Irlanda a oeste) aparece com um
**ponto** marcando uma de **12 cidades** — as 4 capitais do
original (Londres, Edimburgo, Cardiff e Belfast) mais
Glasgow, Manchester, Liverpool, Birmingham, Newcastle,
Bristol, York e Aberdeen —, com o **país** abreviado
(`ING`/`ESC`/`GAL`/`IRL N`) e a **região** como dicas. Abaixo
vêm **4 nomes candidatos** — mova o cursor e confirme a
cidade certa antes de o tempo acabar.

- Acerto vale **+100 pontos** mais o tempo restante do
  cartão.
- Erro ou tempo esgotado custa uma das **3 vidas** e revela o
  nome certo ("ERA ...").
- **Cota: 6 ou 10 acertos** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** o país some da dica ("PAIS ?") e o
  tempo por cartão cai.
- Tempo por cartão: 40/30/20 conforme o nível (fácil /
  normal / difícil), menos 10 na metade da cota. **A** no
  título muda o nível; **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o mapa educacional original vira jogo
de identificação — ponto no mapa (como o ponto piscante do
original), país/região como dicas, 8 cidades além das 4
capitais, 4 nomes candidatos com cursor e confirmação,
pontos por acerto mais o tempo, erro/tempo custando vida e
revelando o nome, país oculto e menos tempo na metade da
cota e a cota são acréscimos do molde sobre a descrição
pública. O contorno do mapa é desenho próprio simplificado,
sem copiar a arte original.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ou **A/Z** move o cursor entre os 4
  nomes e **M** confirma a resposta. A tecla **Q** é inerte
  no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita/cima/baixo** move o
  cursor e o botão de fogo confirma a resposta.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/map-of-great-britain.c`) gera três
versões de vídeo, cada uma com a fita principal em modo de
jogo (TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `map-of-great-britain.wav` / `map-of-great-britain.cas` | `map-of-great-britain-basic.wav` / `map-of-great-britain-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `map-of-great-britain-mono.wav` / `map-of-great-britain-mono.cas` | `map-of-great-britain-mono-basic.wav` / `map-of-great-britain-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `map-of-great-britain-sg6.wav` / `map-of-great-britain-sg6.cas` | `map-of-great-britain-sg6-basic.wav` / `map-of-great-britain-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `map-of-great-britain` (CG6 gaming) | `$2BC5` |
| `map-of-great-britain-basic` (CG6 BASIC) | `$2DA3` |
| `map-of-great-britain-mono` (RG6 gaming) | `$2BE5` |
| `map-of-great-britain-mono-basic` (RG6 BASIC) | `$2DC3` |
| `map-of-great-britain-sg6` (SG6 gaming) | `$2D17` |
| `map-of-great-britain-sg6-basic` (SG6 BASIC) | `$2EF5` |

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

O smoke cobre título, A nível, B cota (6 e 10), H ajuda, Q
inerte no teclado, mover o cursor com O/P e A/Z, cartão com
cidade válida e 4 opções distintas contendo a certa, piloto
automático identificando as cidades até cumprir a cota,
metade da cota, cena do mapa surgindo, bônus, errar de
propósito até perder as vidas no difícil, pausa com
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
`src/map-of-great-britain.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

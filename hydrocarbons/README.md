# Hydrocarbons — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Frog and
the Mouse"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Hydrocarbons**, de **James Prince**;
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **março de 1984**, **p. 50**: programa educacional que testa
  o conhecimento dos hidrocarbonetos a partir do CH4,
  desenhando-os e dando as fórmulas químicas.

O slug `hydrocarbons` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen e a fonte revista + edição + página). A pasta
reservada `the-frog-and-the-mouse/` foi renomeada para
`hydrocarbons/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

No laboratório, o nome do alcano é pedido na tela (metano a
octano) e **três frascos caem** em três faixas, cada um com
um número de hidrogênios no rótulo. Fique sob o frasco da
**fórmula certa, CnH2n+2** (metano CH4, propano C3H8...),
quando ele pousar na bancada — ou pegue-o antes com o fogo.

- Pegar a partir da **fileira 4** vale bônus (quanto mais
  alto, mais); pegar **antes** disso custa 3 de tempo.
- Frasco **errado** custa uma das 3 vidas. Acerto vale
  **100 pontos** mais o bônus de altura e repõe **3 de
  tempo**; a cada cinco rodadas o frasco certo é **dourado**
  e vale **+50** extras.
- **Cota: 6 ou 10 fórmulas certas** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e
  2 por unidade de tempo restante.
- Na **metade da cota** a queda acelera.
- **A** no título muda o nível (fácil / normal / difícil —
  queda mais rápida e tempo menor); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: laboratório com bancada, prateleiras
e três faixas, frascos que caem com o número de hidrogênios
no rótulo (na SG6, em blocos), pegar cedo com bônus, custo
de pegar cedo demais, pontos, frasco dourado, queda mais
rápida na metade da cota e cota são acréscimos do molde
sobre a descrição pública (testar os hidrocarbonetos e suas
fórmulas). Os alcanos vão de metano a octano, na ordem nas
primeiras rodadas e sorteados depois.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ou **A/Z** troca de faixa, **M** pega
  o frasco. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** ou **cima/baixo**
  troca de faixa e o botão de fogo pega o frasco.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/hydrocarbons.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `hydrocarbons.wav` / `hydrocarbons.cas` | `hydrocarbons-basic.wav` / `hydrocarbons-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `hydrocarbons-mono.wav` / `hydrocarbons-mono.cas` | `hydrocarbons-mono-basic.wav` / `hydrocarbons-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `hydrocarbons-sg6.wav` / `hydrocarbons-sg6.cas` | `hydrocarbons-sg6-basic.wav` / `hydrocarbons-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `hydrocarbons` (CG6 gaming) | `$33C2` |
| `hydrocarbons-basic` (CG6 BASIC) | `$35A0` |
| `hydrocarbons-mono` (RG6 gaming) | `$33DE` |
| `hydrocarbons-mono-basic` (RG6 BASIC) | `$35BC` |
| `hydrocarbons-sg6` (SG6 gaming) | `$341B` |
| `hydrocarbons-sg6-basic` (SG6 BASIC) | `$35F9` |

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

O smoke cobre título, A nível, B cota (6 e 10), H ajuda, Q
inerte no teclado, troca de faixa, a queda dos frascos,
piloto automático alinhando a faixa da fórmula certa e
pegando até cumprir a cota, metade da cota, frasco dourado,
bônus, pegar cedo demais, fórmula errada perdendo vidas até
a derrota no difícil, pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/hydrocarbons.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

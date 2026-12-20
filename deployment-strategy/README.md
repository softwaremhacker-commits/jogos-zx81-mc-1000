# Deployment Strategy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Camel and
the Arab"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Deployment Strategy**, de **Jerome Laskowski** (de
  Londres SE6);
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **junho de 1983**, **p. 47** (índice da edição e texto da
  página conferidos; o texto diz: os regimentos inimigos
  ficam alinhados à esquerda do campo, os seus chegam um a
  um e são posicionados de A a J na linha de frente contra a
  força inimiga equivalente, o mais forte vence um ponto e
  avança para a direita para a próxima batalha; antes de
  cada batalha você estima quantas lutas suas tropas vão
  vencer — acerto vale bônus, erro custa pontos — e a guerra
  acaba quando um dos lados abre vantagem de 10 ou mais).

O slug `deployment-strategy` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen e a fonte revista + edição +
página; `future-war`, do mesmo autor, é outro jogo). A pasta
reservada `the-camel-and-the-arab/` foi renomeada para
`deployment-strategy/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Os **10 regimentos inimigos** (vermelhos) estão alinhados nas
fileiras **A–J** à esquerda, cada um com sua força. A sua
**fila de 10 regimentos** (verdes) aparece embaixo. Antes da
batalha, **estime quantas fileiras você vai vencer**; depois
posicione cada regimento da fila, um a um, numa fileira livre
da linha de frente. Na batalha, fileira a fileira, **o mais
forte vence** e avança para a direita.

- Fileira vencida vale **+10 pontos** e 1 de vantagem;
  fileira perdida dá 1 de vantagem ao inimigo; empate vale
  **+5**, sem vantagem.
- **Estimativa certa: +30; errada: −30** (o placar não fica
  negativo). Vencer a batalha (mais fileiras que o inimigo)
  vale **+50**.
- **Cota: vantagem de 6 ou 10** (tecla **B** no título; 10 é
  a vantagem da descrição original). Cumprir a cota dá bônus
  de 100 pontos por vida restante e 2 por unidade de tempo
  restante. Se o inimigo abrir a vantagem da cota, você perde
  a guerra.
- Cada batalha tem relógio (estimativa + posicionamento);
  **zerar o tempo custa uma das 3 vidas**.
- Na **metade da cota** o inimigo ganha +1 de força.
- **A** no título muda o nível (fácil / normal / difícil —
  forças inimigas maiores e menos tempo); **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: forças de 1 a 9 em barras e dígitos,
fila de 10 regimentos visível durante a estimativa e o
posicionamento, posicionamento com cursor nas fileiras A–J,
batalha resolvida fileira a fileira com o vencedor avançando
à direita, empate valendo +5 sem ponto de vantagem, valores
de pontos (+10/+30/−30/+50), relógio por batalha custando
vida, 3 vidas, inimigo mais forte na metade da cota e a cota
de 6 como alternativa são acréscimos do molde sobre a
descrição pública (posicionar A–J contra a força equivalente,
mais forte vence um ponto e avança, estimativa com bônus ou
custo, guerra decidida por vantagem de 10).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **A/Z** e **O/P** mudam a estimativa e depois
  movem o cursor pelas fileiras (O/P salta 5 fileiras), **M**
  confirma a estimativa e posiciona o regimento. A tecla
  **Q** é inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** e **esquerda/direita** fazem
  o mesmo e o botão de fogo confirma/posiciona.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/deployment-strategy.c`) gera três
versões de vídeo, cada uma com a fita principal em modo de
jogo (TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `deployment-strategy.wav` / `deployment-strategy.cas` | `deployment-strategy-basic.wav` / `deployment-strategy-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `deployment-strategy-mono.wav` / `deployment-strategy-mono.cas` | `deployment-strategy-mono-basic.wav` / `deployment-strategy-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `deployment-strategy-sg6.wav` / `deployment-strategy-sg6.cas` | `deployment-strategy-sg6-basic.wav` / `deployment-strategy-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `deployment-strategy` (CG6 gaming) | `$2DE6` |
| `deployment-strategy-basic` (CG6 BASIC) | `$2FC4` |
| `deployment-strategy-mono` (RG6 gaming) | `$2E0A` |
| `deployment-strategy-mono-basic` (RG6 BASIC) | `$2FE8` |
| `deployment-strategy-sg6` (SG6 gaming) | `$2EA8` |
| `deployment-strategy-sg6-basic` (SG6 BASIC) | `$3086` |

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
inerte no teclado, estimativa com A/Z e O/P, piloto automático
estimando e posicionando os 10 regimentos até vencer a guerra
na cota, metade da cota, estimativa certa, bônus, tempo
esgotado custando vida no difícil, anti-piloto perdendo a
guerra por vantagem inimiga, pausa com ESPAÇO/ENTER/R/T e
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
`src/deployment-strategy.c`, `tests/smoke_z80.py`, os 6
previews e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

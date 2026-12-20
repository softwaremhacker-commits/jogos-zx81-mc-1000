# Santa's Helper — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Slave and
the Lion"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Santa's Helper**, de Sheila Martin;
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **dezembro de 1984**, seção Sprogs (página não localizada
  no texto digitalizado; corpo da edição conferido: o Papai
  Noel está atrasado com 20 presentes para entregar e o
  jogador ajuda soltando os presentes nas chaminés com a
  tecla F enquanto ele voa por cima das casas).

O slug `santas-helper` estava livre no catálogo, no `repo/` e
em todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen e a fonte revista + edição; nenhum "santa"
consta do catálogo). A pasta reservada
`the-slave-and-the-lion/` foi renomeada para `santas-helper/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Você pilota o **trenó** na fileira de cima de uma grade de
**16×9**, sobre a cidade à noite. Ande na horizontal até
ficar sobre uma casa e solte o **presente** na coluna: se
houver **chaminé** nela, o presente é entregue.

- Presente entregue vale **+50 pontos**; de vez em quando
  surge uma **casa dourada**, que vale **+150**.
- **4 casas** passam embaixo, no mesmo sentido, e rajadas de
  vento as fazem avançar uma coluna extra. Presente sem
  chaminé cai no telhado: **3 erros** custam uma das **3
  vidas**.
- A **nuvem de tempestade** cruza o céu: se ela está na
  coluna do presente, a tempestade o leva e custa uma vida.
- **Cota: 10 ou 20 presentes** (tecla **B** no título; os 20
  do type-in original). Cumprir a cota dá bônus de 300
  pontos, 100 por vida restante e 2 por segundo restante.
- Relógio da noite conforme o nível: **90/60/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Tempo
  esgotado custa uma vida e os presentes já entregues ficam.
  Na **metade da cota** o relógio drena o dobro e as casas
  passam mais depressa ("METADE TEMPO X2"). **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o trenó na fileira de cima, o presente
solto na coluna pegando a chaminé dela, as 4 casas que passam
embaixo com rajadas de vento, os 3 erros por vida, a nuvem de
tempestade que leva o presente, os pontos, o relógio com 3
vidas, a aceleração na metade da cota e a cota são acréscimos
do molde sobre o título e a descrição do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move o trenó e **M** solta o presente.
  A tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** **esquerda/direita** movem o trenó e o
  botão de fogo solta o presente.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/santas-helper.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `santas-helper.wav` / `santas-helper.cas` | `santas-helper-basic.wav` / `santas-helper-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `santas-helper-mono.wav` / `santas-helper-mono.cas` | `santas-helper-mono-basic.wav` / `santas-helper-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `santas-helper-sg6.wav` / `santas-helper-sg6.cas` | `santas-helper-sg6-basic.wav` / `santas-helper-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `santas-helper` (CG6 gaming) | `$2FF6` |
| `santas-helper-basic` (CG6 BASIC) | `$31D4` |
| `santas-helper-mono` (RG6 gaming) | `$3016` |
| `santas-helper-mono-basic` (RG6 BASIC) | `$31F4` |
| `santas-helper-sg6` (SG6 gaming) | `$2FE3` |
| `santas-helper-sg6-basic` (SG6 BASIC) | `$31C1` |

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

- CG6: **88/88**
- RG6: **89/89** (checagem extra de preto sobre branco)
- SG6: **88/88**

O smoke cobre título, A nível, B cota (10 e 20), H ajuda, Q
inerte no teclado, mover o trenó com O/P sem sair da fileira,
presente que erra, casas e nuvem na grade, tempo por nível,
piloto automático alinhando sobre a casa mais perto e soltando
o presente (desviando da nuvem) até cumprir a cota, metade da
cota, cena surgindo, bônus, relógio esgotando até perder as
vidas no difícil, pausa com ESPAÇO/ENTER/R/T e partida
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
`src/santas-helper.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

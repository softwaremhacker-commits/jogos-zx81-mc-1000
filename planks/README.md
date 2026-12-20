# Planks — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Horse and the
Groom"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Planks**, de **Simon Knight** (Hemel Hempstead, Herts.);
- type-in para **ZX81 1K** em *Sinclair Programs*, **junho de
  1983**, **p. 39** (índice da edição e texto conferidos; a
  descrição pública diz, em substância, que o computador
  malévolo atira tábuas no jogador — uma aspas invertida no pé
  da tela, a caminho de virar um sapo indefeso —, cuja única
  chance é desviar com as teclas de cursor 5 e 8 para ficar em
  segurança sob um buraco de nó quando a tábua chega ao chão).

O slug `planks` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página;
`walk-the-plank` é outro jogo). A pasta reservada
`the-horse-and-the-groom/` foi renomeada para `planks/` só
depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Você é o **sapo** no pé da tela, em **16 colunas**. A cada vez
uma **tábua de largura total**, com **um buraco de nó de uma
coluna**, cai do topo em 10 passos. Fique **exatamente sob o
buraco** quando ela pousar: passar vale pontos, ficar sob a
parte sólida esmaga e custa uma das **3 vidas**.

- Sobreviver a uma tábua vale **+100 pontos** mais 2 por
  unidade de ritmo da queda (quanto mais rápida, mais vale).
- **Cota: 12 ou 20 tábuas** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** a tábua acelera e o **buraco desliza
  uma coluna** no meio da queda ("BURACO MEXEU!").
- Ritmo da queda: 18/14/10 quadros por passo conforme o nível
  (fácil / normal / difícil), apertando aos poucos conforme
  as tábuas passam. **A** no título muda o nível; **H** mostra
  a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o sapo em 16 colunas, a tábua de
largura total com buraco de uma coluna caindo em 10 passos, o
salto de 3 colunas, os pontos por tábua, as 3 vidas, a
aceleração e o deslize do buraco na metade da cota e a cota
são acréscimos do molde sobre a descrição pública (desviar
com as teclas de cursor para ficar sob o buraco de nó quando
a tábua chega ao chão).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ou **A/Z** move o sapo e **M** salta 3
  colunas na última direção. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** (e cima/baixo, que
  também deslocam) move o sapo e o botão de fogo salta.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/planks.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `planks.wav` / `planks.cas` | `planks-basic.wav` / `planks-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `planks-mono.wav` / `planks-mono.cas` | `planks-mono-basic.wav` / `planks-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `planks-sg6.wav` / `planks-sg6.cas` | `planks-sg6-basic.wav` / `planks-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `planks` (CG6 gaming) | `$2830` |
| `planks-basic` (CG6 BASIC) | `$2A0E` |
| `planks-mono` (RG6 gaming) | `$2854` |
| `planks-mono-basic` (RG6 BASIC) | `$2A32` |
| `planks-sg6` (SG6 gaming) | `$28AD` |
| `planks-sg6-basic` (SG6 BASIC) | `$2A8B` |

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

O smoke cobre título, A nível, B cota (12 e 20), H ajuda, Q
inerte no teclado, mover o sapo com O/P e A/Z, salto de 3
casas com M, buraco válido marcado na grade, ritmo por nível,
piloto automático ficando sob o buraco até cumprir a cota,
metade da cota, cena da tábua surgindo, bônus, ficar fora do
buraco de propósito até perder as vidas no difícil, pausa com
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
`src/planks.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

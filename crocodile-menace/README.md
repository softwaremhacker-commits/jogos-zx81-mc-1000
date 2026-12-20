# Crocodile Menace — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 260 era **The Jackdaw and the Fox**, fábula de
Esopo (a gralha espera figos fora de estação numa figueira e a raposa a
desengana). Não foi encontrada edição ZX81/TS1000 confirmada com esse
título nas buscas; é fábula, sem jogo ZX81 localizado. Por isso houve
substituição, declarada aqui e no cabeçalho do fonte.

O substituto é **Crocodile Menace**, de **Jason Singleton** (de Dibden,
Southampton), type-in para **16K ZX-81** em **Sinclair Programs, abril de
1985** (página não localizada no texto digitalizado da edição; o corpo da
edição foi conferido, não só o sumário). Na descrição pública do type-in,
na tela está o navio do malvado Baron von Crocken, com um crocodilo roxo
de pintas a bordo, que ele pretende usar para dominar o país; o jogador
deve atirar no navio e no crocodilo, movendo a mira para cima e para
baixo e atirando.

O slug `crocodile-menace` estava livre no catálogo, em `repo/` e em todas
as pastas `sequencia-*/` (conferido antes de fixar, com variantes com/sem
hífen, grafias alternativas e a fonte revista+edição; nenhum outro
Crocodile Menace nem outra pasta com "crocodile"). A pasta reservada
`the-jackdaw-and-the-fox/` foi renomeada para `crocodile-menace/` só após
confirmar que o destino não existia.

Nada foi copiado: sem ROM, código, arte ou listagem do original. A
mecânica foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Os navios do barão cruzam o rio da esquerda para a direita, em alturas
variadas, com o crocodilo a bordo. Da margem esquerda, você move a mira
do canhão para cima e para baixo e atira:

- **A** sobe a mira, **Z** desce, **M** atira (teclado). **Q** é inerte
  no teclado. No joystick 1: cima/baixo movem a mira e o fogo atira.
  Quem começa escolhe o controle (ENTER/M/ESPAÇO no teclado; direção ou
  fogo do joystick 1 no joystick) e não mistura os dois na partida.
- Acertar o **casco** duas vezes afunda o navio (+50 por acerto, +100 ao
  afundar, mais bônus pela rapidez). Acertar o **crocodilo exposto** no
  convés afunda de uma vez (+200, mais bônus pela rapidez). Ele se
  esconde e reaparece de tempos em tempos; com ele escondido, o tiro na
  fileira do convés acerta o casco.
- Tiro errado erra o navio e o canhão recarrega por mais tempo.
- Navio que escapa pela direita custa uma vida (3 vidas).
- Na metade da cota, os navios aceleram.
- **A** no título alterna o nível (fácil/normal/difícil: velocidade do
  navio), **B** alterna a cota (**8 ou 12 navios**), **H** mostra a
  ajuda, ENTER joga. **ESPAÇO** pausa (ENTER/ESPAÇO volta, **R**
  recomeça, **T** volta ao título).
- Cumprir a cota dá bônus de 300, mais 100 por vida restante.

Adaptações declaradas em relação ao type-in: navios sucessivos cruzando o
rio em alturas variadas, crocodilo que se esconde e reaparece, casco com
dois acertos, fuga custando vida, cota de 8/12 navios com bônus, níveis
de velocidade e aceleração na metade da cota são desenho desta conversão,
no padrão do conjunto; do original vêm o navio do barão, o crocodilo a
bordo, a mira vertical e o tiro. Na CG6 o crocodilo é verde (a paleta não
oferece o roxo de pintas da descrição).

## Versões e fitas

Mesmo fonte C (`src/crocodile-menace.c`), três versões, cada uma com a
fita principal gaming/TLOAD e a reserva BASIC (LOAD+RUN): 6 builds, 12
fitas WAV/CAS, com `.bin` e `.map` de cada build. z88dk `+mc1000` local
do Freeway, `-Cz--audio -Cz--fast`; `./build.sh` recompila tudo e falha
se algum BSS_END chegar a `$4000`.

| Versão | Principal (gaming) | Reserva (BASIC) |
|---|---|---|
| CG6 colorida | `crocodile-menace` | `crocodile-menace-basic` |
| RG6 fiel (`-DMONO`) | `crocodile-menace-mono` | `crocodile-menace-mono-basic` |
| SG6 blocos (`-DSG6`) | `crocodile-menace-sg6` | `crocodile-menace-sg6-basic` |

| Build | BSS_END |
|---|---|
| crocodile-menace | `$2CB1` |
| crocodile-menace-basic | `$2E8F` |
| crocodile-menace-mono | `$2CD3` |
| crocodile-menace-mono-basic | `$2EB1` |
| crocodile-menace-sg6 | `$2C60` |
| crocodile-menace-sg6-basic | `$2E3E` |

Modo de jogo, IRQ própria, matriz de teclado/joystick via AY-3-8910 com
o registrador 7 reescrito a cada varredura e desenho incremental (só a
área do navio, a mira e o placar mudam). CG6: rio azul, margem e
crocodilo verdes, casco vermelho, mira e textos amarelos. RG6: preto
sobre branco. SG6: blocos, com placar em blocos.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-title.png`, `preview-mono.png`, `preview-title-mono.png`,
`preview-sg6.png` e `preview-title-sg6.png` (jogo e título nas três
versões; no preview CG6 o crocodilo verde aparece no convés do navio
vermelho, com a mira alinhada).

Smoke sem pokes (`tests/smoke_z80.py`, com `/tmp/z80venv/bin/python`):
**CG6 90/90, RG6 91/91, SG6 90/90**, incluindo a checagem extra de preto
sobre branco no RG6. O roteiro cobre título, A nível, B cota 8/12, ajuda,
início no teclado e no joystick 1, mira A/Z, tiro errado com recarga, Q
inerte no teclado, piloto sem pokes afundando até a cota nas duas
entradas, metade da cota, bônus, derrota parado no difícil (navios
escapando até zerar as vidas), pausa com ENTER/R/T e BSS abaixo de
`$4000`, sem violação de direção do AY.

Ressalvas: o smoke não prova fita, som, teclado físico nem temporização;
o SG6 é global e o EMU1000 não renderiza SG6; `-Cz--fast` pode exigir
recompilar sem essa opção para hardware real. O comportamento é descrito
de forma neutra, sem afirmação de teste em hardware.

## Arquivos

40 itens: este README, `build.sh`, `src/crocodile-menace.c`,
`tests/smoke_z80.py`, os seis previews e, para cada um dos seis builds, o
executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub; catálogo, `repo/` e anexos ficaram intactos.

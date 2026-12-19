# Pinball — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Pinball para Sinclair ZX81**
(Timex Computer Corporation, 1982): mesa retangular com
dois flippers embaixo, bola rebatendo em obstáculos e
bumpers, letras **T-I-M-E-X** na mesa, duas pistas que
dão bônus, duas pistas externas laterais que perdem a
bola, **cinco bolas** por partida, lançamento sem ajuste
de força com trajetória um pouco aleatória e placar
também como **medidor de letras A–Z** na lateral
esquerda. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado; mesa, física,
desenhos e sons foram criados para o hardware do
MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 17 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Mesa vista de cima: pista de lançamento à direita,
letras TIMEX no topo (a bola passa por cima e acende),
três bumpers, dois slingshots, pistas internas de bônus
junto às guias dos flippers e pistas externas laterais
que drenam a bola, como o vão entre os flippers.

- **Bumper: 10 pontos** (20 com os bumpers acesos).
- **Letra TIMEX: 50 pontos**; letra já acesa, 10.
  Completar **TIMEX: bônus de 500** e os bumpers acendem
  valendo o dobro até a bola drenar (as letras apagam a
  cada bola perdida).
- **Pista interna: 25 pontos** ao descer por ela (rearma
  quando a bola volta à metade superior da mesa).
  Slingshot: 5 pontos.
- **Pista externa ou vão central: bola perdida.** São
  cinco bolas; ao fim, placar, recorde e nível final.
- O **medidor A–Z** da lateral enche com o placar (uma
  letra a cada 100 pontos, até Z), ao lado do placar em
  dígitos e do nível no HUD.
- Lançamento pela pista da direita, **sem ajuste de
  força** e com trajetória levemente aleatória, como
  descrito no original.

Adaptações declaradas: valores em pontos, TIMEX
completo acendendo os bumpers, letras como rollovers
planos, escolha de velocidade (**V** no título: lenta,
normal ou rápida, mudando gravidade e impulso) e física
própria (gravidade, colisões com bumpers, slingshots,
guias e flippers com ângulo conforme o ponto de
contato).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `pinball-zx81.wav/.cas`, `pinball-zx81-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `pinball-zx81-sg6.wav/.cas`, `pinball-zx81-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `pinball-zx81-mono.wav/.cas`, `pinball-zx81-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
mesa azul, paredes e bumpers laterais verdes, bumper
central e bola vermelhos, flippers e letras acesas
amarelos. A **monocromática RG6** é a fiel ao ZX81,
preto sobre branco, com letra acesa em caixa cheia. A
**SG6** é a leitura em blocos da mesma mesa, com as
letras TIMEX em fonte mini dentro das caixas.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py pinball-zx81-sg6`) e ainda
não foi conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`;
inicie a máquina até o prompt do BASIC; monte e rebobine a
fita (Gerenciador de Arquivos → Cassete); digite `TLOAD` e
aperte Play no Controle da Fita. A tela fica parada depois
do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes
de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

Quem começa escolhe o modo de entrada: **M/espaço** =
teclado, **fogo** = joystick (não misture no meio do jogo).
No título, **V** muda a velocidade e **H** abre a ajuda.

- Teclado: **O** flipper esquerdo, **P** flipper direito,
  **espaço/M** lança a bola, **ENTER** pausa e **T**
  abandona para o título.
- Joystick 1: **esquerda/direita** são os flippers,
  **fogo** lança e **cima** pausa.

Segurar o flipper levantado também rebate a bola que
cai sobre ele; o ângulo da rebatida depende do ponto de
contato (ponta joga para o centro, base joga para fora).

## Construção e testes

Fonte único em `src/pinball-zx81.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910). Posições e
velocidades em dezesseis avos de pixel, gravidade própria
e física em 4 subpassos por quadro. `./build.sh` recompila
as três versões nas duas fitas. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15400 bytes / `$3D28`, CG6 BASIC
15153 / `$3F06`; mono gaming 15410 / `$3D32`, mono BASIC
15163 / `$3F10`; SG6 gaming 15432 / `$3D48`, SG6 BASIC
15185 / `$3F26`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, ajuda e volta, ciclo de
velocidade, início por teclado, lançamento pela pista
entrando na mesa, pausa e retomada, flippers automáticos
O/P rebatendo e somando; posições montadas na memória
para bumper (10 pontos e medidor A–Z), letra T, TIMEX
completo (500 e bumpers acesos valendo 20), pista
interna de bônus (25), pista externa perdendo a bola e
dreno central com a última bola encerrando a partida com
placar espelhado; em máquina fresca, início, lançamento
e flippers por fogo/joystick (Y/1).
**29/29 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

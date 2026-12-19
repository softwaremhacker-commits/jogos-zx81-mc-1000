# Sea War — CCE MC-1000

Conversão homebrew do clássico **Sea War** (Panda Software,
ZX81 16K, 1982) para o CCE MC-1000, em implementação original a
partir das descrições públicas do jogo: nenhuma ROM foi baixada
e nenhum código, desenho ou som do original foi copiado.
Submarinos, navio, helicóptero e sons foram criados para o
hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 09 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## Regras confirmadas nas descrições públicas

Antes de converter, as regras foram conferidas em descrições
públicas (análise da *Creative Computing Video & Arcade Games*
de 1983, via atarimagazines.com, e a descrição detalhada do
Lvl Up Score, de uma partida no emulador EightyOne). As duas
concordam no essencial, e esta conversão segue essa descrição:

- O submarino do jogador navega **logo abaixo da superfície**,
  contra **U-boats** submersos, **navios de guerra** na
  superfície e **helicópteros** sobrevoando — todos capazes de
  destruí-lo, por tiro ou por contato.
- **Cinco comandos**: subir, descer, **avançar** (sem segurar a
  tecla, o submarino **deriva de volta** para a esquerda),
  **torpedo lateral** e **míssil vertical**.
- O **helicóptero só cai com o míssil** para cima, o **U-boat
  só com o torpedo** lateral e o **navio com qualquer um dos
  dois** (uma descrição diz que o navio flutua acima da linha
  do torpedo; aqui o casco mergulha o bastante para o torpedo
  raso, junto à superfície, também acertar).
- **Pontos: U-boat 20, navio 50, helicóptero 100.**
  **Submarino extra a 1000, a 4500 e em intervalos seguintes**
  (aqui, de 3500 em 3500 depois disso).
- No começo da partida e a cada vida perdida, um **navio grande
  cruza a tela e deposita o submarino** na água. A **superfície
  está sempre em movimento** e os tiros inimigos são constantes;
  com o tempo a tela enche e o jogo fica frenético. **Três
  submarinos** (na partida descrita, a terceira perda encerra).
- Escalada como no clássico: primeiro só U-boats atirando;
  sobrevivendo, entra o **navio de guerra** (tiro diagonal /
  carga de profundidade) e depois os **helicópteros** (cargas
  de profundidade).

Adaptações declaradas (limite duro de 16 KB): o navio entra por
volta de 20 s e o helicóptero por volta de 35 s, voltando em
intervalos; até 4 U-boats, 1 navio e 2 helicópteros na tela; o
nível sobe a cada 600 pontos (teto 6), apertando o ritmo de
entrada e de tiro dos inimigos; até 3 torpedos e 3 mísseis do
jogador e 6 tiros inimigos por vez; um jogador. A tela de
morte do original vira explosão e novo depósito pelo navio-mãe.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `sea-war.wav/.cas`, `sea-war-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `sea-war-sg6.wav/.cas`, `sea-war-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `sea-war-mono.wav/.cas`, `sea-war-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu
amarelo, mar azul com espuma verde e fundo verde, submarino
amarelo, U-boats e helicópteros vermelhos, navio verde e
vermelho. A **SG6** é a leitura em blocos sobre fundo preto, no
espírito dos blocos do ZX81 já coloridos. A **monocromática
RG6** é a fiel ao ZX81, preto sobre branco, com os mesmos
desenhos em pixel.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou SG6,
**sem misturar texto com blocos** (a mistura é fiação
CoCo/Dragon). Por isso placar e mensagens da versão SG6 vão em
letras de bloco, sem troca de porta no meio do quadro. Cada
célula de caractere do SG6 (2×3 blocos) tem uma cor só. O
**EMU1000 não renderiza SG6**: a versão foi testada em harness
próprio que decodifica o SG6 (`tests/smoke_z80.py sea-war-sg6`)
e ainda não foi conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie a
máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte
Play no Controle da Fita. A tela fica parada depois do `TLOAD`
enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de
novo.

As fitas foram geradas com `--fast` (para emulador); em hardware
real pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo — o Q é o "baixo" do
joystick 1).

- Teclado: **Q** sobe, **A** desce, **P** avança (segurar
  empurra para a direita; soltar deriva de volta), **M/espaço**
  torpedo lateral, **N/O** míssil para cima.
- Joystick 1: cima/baixo, **direita** avança, **fogo** torpedo,
  **esquerda** míssil para cima.

## Construção e testes

Fonte único em `src/sea-war.c` (as três versões saem de `-DMONO`
e `-DSG6`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz lida direto pelo AY-3-8910, desenho incremental —
entidades apagam com o fundo, céu acima e água abaixo da
superfície, e só as faixas das ondas e do fundo do mar
redesenham a cada quadro, pois se movem). `./build.sh`
recompila as três versões nas duas fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14053 bytes / `$37E5`, CG6 BASIC 13806 /
`$39C3`; mono gaming 14055 / `$37E7`, mono BASIC 13808 /
`$39C5`; SG6 gaming 14057 / `$37E9`, SG6 BASIC 13810 / `$39C7`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões): título, início por teclado (M)
e por fogo (joystick), depósito pelo navio-mãe, deriva para
trás sem avanço e P avançando, Q/A sobe/desce com limites da
superfície e do fundo, torpedo abatendo U-boat (+20) e não
helicóptero, míssil abatendo helicóptero (+100) e navio (+50) e
não U-boat, torpedo raso abatendo o navio, U-boat atirando,
navio atirando na diagonal, helicóptero soltando carga,
escalada com os três inimigos, submarino extra a 1000, morte
depositando outro submarino com o placar mantido, game over e
recomeço, joystick cima/baixo/avança/fogo/esquerda.
**39/39 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do
MAME renderiza o modo). Se algo sair errado, uma foto da tela
ajuda a diagnosticar.

# Night Gunner — CCE MC-1000

**Substituto declarado:** *Cosmic Dogfight* não foi
confirmado como jogo de Sinclair ZX81 (busca pública e a
lista de jogos do ZX81 não trazem o título). O clássico
confirmado convertido nesta sequência é o **Night
Gunner** (Digital Integration, Sinclair ZX81, 1982), em
implementação original a partir de descrições públicas:
você é o artilheiro e bombardeiro de um bombardeiro
noturno; na ida e na volta defende o avião dos caças
atacantes com a mira, atirando um pouco à frente do alvo
(tiro de deflexão, pois há atraso entre o disparo e a
chegada das balas); balões de barragem e o bombardeiro
bônus que cruza o céu também valem pontos; sobre o alvo,
bombardeia as forças terrestres; o dano ao avião aparece
no painel e cada missão fica mais dura. Nenhuma ROM foi
baixada e nenhum código, desenho ou som do original foi
copiado; desenhos, valores de pontuação e sons foram
criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 13 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Cada missão tem duas fases, com o relógio no painel:

- **Defesa (TT — tempo ao alvo, 40 s):** caças surgem
  longe, crescem ao se aproximar e, se completarem o
  ataque, tiram **25 do casco**. Balões de barragem
  derivam devagar e o bombardeiro bônus cruza o céu.
  O tiro tem **atraso de deflexão**: o impacto vale onde
  a mira estava ao disparar, alguns quadros depois —
  atire à frente de quem se move.
- **Bombardeio (BT, 30 s):** fábricas e tanques passam
  embaixo; solte as **6 bombas** sobre eles (acerto
  **150**, perto **50**). Ficar parado na mira atrai o
  **flak** (−5 de casco); ziguezaguear protege.

Valores desta conversão: **caça = 100, balão = 50,
bônus = 200, alvo terrestre = 150**. Missão cumprida
vale **+250** e **+25 de reparo**; a seguinte traz
caças mais rápidos e numerosos. Casco zero derruba o
avião. Recorde mantido entre partidas, um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `night-gunner.wav/.cas`, `night-gunner-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `night-gunner-sg6.wav/.cas`, `night-gunner-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `night-gunner-mono.wav/.cas`, `night-gunner-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu
noturno azul, caças vermelhos, balões amarelos, bônus e
solo verdes, mira e traçantes vermelhos. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é a leitura em blocos sobre fundo
preto.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
placar e mensagens da versão SG6 vão em letras de bloco.
Cada célula de caractere do SG6 (2×3 blocos) tem uma cor
só, então objetos vizinhos podem herdar a cor um do
outro nas células compartilhadas. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio
que decodifica o SG6 (`tests/smoke_z80.py
night-gunner-sg6`) e ainda não foi conferida no
MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da
versão escolhida para a pasta `roms`, ao lado de
`mc1000.zip`; inicie a máquina até o prompt do BASIC;
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da
Fita. A tela fica parada depois do `TLOAD` enquanto a
máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no
nome, digite `LOAD`, aperte Play e depois `RUN`.
Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço/0** = teclado,
**fogo** = joystick (não misture no meio do jogo; a
tecla 9 divide a linha do fogo, por isso não começa
partida). No título, **H** abre a ajuda.

- Teclado: **Q/A** sobe/desce a mira, **O/P** move para
  os lados, **M/espaço** atira (na defesa) ou solta a
  bomba (no bombardeio). As teclas de **1 a 9** também
  movem a mira nas oito direções e **5** recentra.
- Joystick 1: direções movem a mira, **fogo** atira ou
  solta a bomba.

## Construção e testes

Fonte único em `src/night-gunner.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910, desenho incremental). `./build.sh`
recompila as três versões nas duas fitas. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS
< `$4000`): CG6 gaming 15520 bytes / `$3DA0`, CG6 BASIC
15273 / `$3F7E`; mono gaming 15531 / `$3DAB`, mono
BASIC 15284 / `$3F89`; SG6 gaming 15345 / `$3CF1`, SG6
BASIC 15098 / `$3ECF`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões):
título, ajuda e volta, início por M na defesa, inimigo
surgindo, mira em Q/A/O/P e 5 recentrando, tiro de
deflexão que erra, acertos caça/balão/bônus valendo
100/50/200 com placar espelhado, caça que passa tirando
25 do casco, TT vencendo para o bombardeio com 6
bombas, alvo terrestre surgindo, bomba certeira (150)
e perto (50), flak punindo mira parada, missão
cumprida com +250 e reparo, missão 2 na defesa, casco
zero encerrando, recomeço limpo e início por fogo
(joystick) mirando e atirando. **36/36 verificações em
cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

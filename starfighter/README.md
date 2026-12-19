# Starfighter — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Starfighter** (J.K. Greye Software,
Sinclair ZX81 16K, 1981), primeiro programa da Games Tape 2
(com Pyramid e Artist): batalha espacial em código de
máquina vista de dentro da cabine, com estrelas
cintilantes e explosões; o cursor de mira do laser é
controlado pelas teclas de **1 a 9** e a tecla **0**
dispara; as naves inimigas aparecem como **H, X e 0**, cada
uma com valor diferente; acertar **vinte** delas antes que
a energia acabe dá direito a um **replay**. Nenhuma ROM foi
baixada e nenhum código, desenho ou som do original foi
copiado; desenhos, valores de pontuação e sons foram
criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 12 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Você está na cabine, atrás da janela moldurada, com o
painel embaixo e as estrelas cintilando. As naves **H, X e
0** surgem longe (pequenas), derivam pela janela e **crescem
ao se aproximar**; se completarem a aproximação sem serem
abatidas, passam raspando e **roubam 6 de energia**.

- Valores desta conversão: **H = 50, X = 100, 0 = 200**
  (o 0 é mais raro e se aproxima mais rápido).
- A **energia** drena com o tempo e cada tiro custa **1**.
  Energia zero encerra a partida.
- **20 acertos** antes de zerar: **replay** — energia
  cheia, contagem zerada e onda seguinte mais rápida, com
  mais naves simultâneas (até 4) e aproximações mais
  curtas.
- Recorde mantido entre partidas, um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `starfighter.wav/.cas`, `starfighter-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `starfighter-sg6.wav/.cas`, `starfighter-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `starfighter-mono.wav/.cas`, `starfighter-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — espaço
azul, H verde, X vermelho, 0 amarelo, mira e laser
vermelhos, moldura e painel verdes. A **monocromática
RG6** é a fiel ao ZX81, preto sobre branco. A **SG6** é a
leitura em blocos sobre fundo preto.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso placar e
mensagens da versão SG6 vão em letras de bloco. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só, então
objetos vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py starfighter-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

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

Quem começa escolhe o modo: **0/M/espaço** = teclado,
**fogo** = joystick (não misture no meio do jogo; a tecla 9
divide a linha do fogo, por isso não começa partida). No
título, **H** abre a ajuda.

- Teclado, como no original: **1 a 9** movem a mira nas
  oito direções (7 8 9 em cima, 4 e 6 nos lados, 1 2 3
  embaixo), **5** recentra a mira e **0** dispara o laser.
  **Q/A/O/P** também movem e **M/espaço** também dispara.
- Joystick 1: direções movem a mira, **fogo** dispara.

## Construção e testes

Fonte único em `src/starfighter.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910, desenho
incremental). `./build.sh` recompila as três versões nas
duas fitas. Sem soma de comparações booleanas no fonte (o
sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 12519 bytes / `$31E7`, CG6 BASIC 12272
/ `$33C5`; mono gaming 12531 / `$31F3`, mono BASIC 12284 /
`$33D1`; SG6 gaming 12398 / `$316E`, SG6 BASIC 12151 /
`$334C`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões): título, ajuda e volta,
início pelo 0, inimigo surgindo, mira nas teclas 6/8/1/9,
5 recentrando, Q/A/O/P movendo, tiro que erra custando
energia, acertos H/X/0 valendo 50/100/200 com placar
espelhado, fuga roubando energia, replay aos 20 acertos
com onda 2 e energia cheia, energia zero encerrando,
recomeço limpo e início por fogo (joystick) mirando e
atirando. **33/33 verificações em cada versão** (CG6, SG6 e
mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se
o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.

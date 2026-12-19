# QS Invaders — CCE MC-1000

**Nota de edição:** o título pedido para esta vaga, “The
Invaders”, não se confirmou nas descrições públicas como uma
edição ZX81 distinta — há vários “Invaders” genéricos no
ZX81. O substituto confirmado é o **QS Invaders**
(Quicksilva, Sinclair ZX81, 1982), descrito publicamente com
7 fileiras de 13 invasores, 3 escudos, 3 canhões laser, disco
voador aleatório de pontos misteriosos, 3 níveis de
habilidade, canhão bônus após cinco conjuntos destruídos,
placar e recorde, e velocidade crescente conforme a formação
é dizimada. É esse jogo que esta conversão recria.

Conversão homebrew em implementação original a partir dessas
descrições públicas: nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado. Invasores, canhão,
escudos, disco e sons foram criados para o hardware do
MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 11 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

A formação de **7 fileiras de 13 invasores (91)** marcha de
um lado ao outro da tela, **desce ao bater na borda** e
**acelera conforme é dizimada**. Você comanda o **canhão
laser** embaixo, atrás de **3 escudos** que se desgastam
pelos tiros dos dois lados. Um tiro por vez.

- **Bombas** caem do invasor mais baixo de cada coluna;
  ser atingido custa um canhão. São **3 canhões**.
- O **disco voador misterioso** cruza o topo de tempos em
  tempos e vale de **50 a 300 pontos**, conforme o número de
  tiros disparados.
- Pontuação desta conversão por fileira, de cima para baixo:
  **30, 20, 20, 10, 10, 10, 10**.
- No título escolhe-se o **nível de habilidade de 1 a 3**
  (O/P): muda a velocidade da formação, o número de bombas
  simultâneas e a velocidade de queda delas.
- Destruído o conjunto inteiro, vem a próxima onda, começando
  mais embaixo. **Após cinco conjuntos destruídos, um canhão
  bônus** entra ao começar a sexta onda.
- Se a formação alcançar a linha do canhão, a invasão vence
  e o jogo acaba, restem canhões ou não. Os invasores também
  comem os escudos ao passar sobre eles.
- Recorde mantido entre partidas, um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `qs-invaders.wav/.cas`, `qs-invaders-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `qs-invaders-sg6.wav/.cas`, `qs-invaders-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `qs-invaders-mono.wav/.cas`, `qs-invaders-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu azul,
fileiras vermelhas, amarelas e verdes, escudos e canhão
verdes. A **monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é a leitura em blocos sobre fundo preto; com
91 invasores em 64×48 elementos, as fileiras viram faixas de
blocos coloridos, sem o desenho individual de cada invasor.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso placar e
mensagens da versão SG6 vão em letras de bloco. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só, então
objetos vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py qs-invaders-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie
a máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte
Play no Controle da Fita. A tela fica parada depois do
`TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes de
tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção pelo
`build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo). No título, **O/P**
escolhe o nível 1–3.

- Teclado: **O/P** move o canhão, **M/espaço** atira.
- Joystick 1: esquerda/direita movem, **fogo** atira.

## Construção e testes

Fonte único em `src/qs-invaders.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910, desenho
incremental). `./build.sh` recompila as três versões nas duas
fitas. Sem soma de comparações booleanas no fonte (o sccz80
miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 11791 bytes / `$2F0F`, CG6 BASIC 11544 /
`$30ED`; mono gaming 11798 / `$2F16`, mono BASIC 11551 /
`$30F4`; SG6 gaming 11569 / `$2E31`, SG6 BASIC 11322 /
`$300F`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões): título e nível 1–3 com O/P e
trava nas pontas, início por teclado (M) com 91 invasores e
3 escudos inteiros, O/P movendo o canhão, M atirando e
desgastando o escudo do meio, tiro abatendo invasor da
fileira de baixo por 10 pontos, formação marchando, descendo
e invertendo na borda, disco misterioso aparecendo e abatido
por 50–300, bomba custando um canhão, onda 5 limpa dando o
canhão bônus na onda 6, invasão na linha do canhão encerrando
o jogo, recomeço limpo e início por fogo (joystick) movendo
e atirando. **38/38 verificações em cada versão** (CG6, SG6 e
mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se o
driver do MAME renderiza o modo). O desenho dos 91 invasores
a cada passo da formação pode dar uma breve pausa no ritmo.
Se algo sair errado, uma foto da tela ajuda a diagnosticar.

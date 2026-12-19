# Bomber — CCE MC-1000

Conversão homebrew do clássico **Bomber** (Psion, Sinclair
ZX81, 1982, lado B da fita de Space Raiders), para o CCE
MC-1000, em implementação original a partir das descrições
públicas do jogo: nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado. Cidade, desenhos e
sons foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 12 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

**Substituição declarada:** o título pedido para esta vaga,
"Zucchini", não se confirmou como jogo de ZX81 nas
descrições públicas consultadas (buscas por "Zucchini ZX81"
e variantes não retornaram nenhum jogo com esse nome), por
isso entrou no lugar o clássico confirmado **Bomber**, que
ainda não estava nas sequências 01–11.

## O jogo

Um **avião** atravessa a tela da esquerda para a direita,
sozinho, e **desce um pouco a cada volta**. Abaixo fica uma
**cidade de 16 arranha-céus**; solte **bombas** (uma por vez,
com o embalo do avião) para arrasar os prédios antes que o
avião, descendo volta após volta, **bata num deles** — bater
custa uma das **três vidas** e o avião recomeça do alto, com
a cidade como estava. Cada **andar derrubado vale 10
pontos**. Arrasar a cidade inteira avança de fase, com bônus
de 100 × fase, prédios mais altos e avião mais rápido; da
fase 2 em diante um **vento** (indicado no placar) empurra a
bomba para o lado. **Vida extra a cada 5000 pontos**,
entregue ao completar a fase. Depois da fase 9 o ciclo
recomeça mais rápido.

Adaptações declaradas: a explosão derruba **dois andares**
do prédio atingido e **um andar de cada vizinho** (para a
cidade caber nas voltas disponíveis antes da batida), o
vento das fases seguintes e **O/P como freio/acelerador
leve** do avião; no original o avião voa em velocidade
fixa e só a bomba é comandada.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `bomber.wav/.cas`, `bomber-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `bomber-sg6.wav/.cas`, `bomber-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `bomber-mono.wav/.cas`, `bomber-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu
azul, prédios verdes com janelas amarelas, avião vermelho.
A **SG6** é a leitura em blocos sobre fundo preto, no
espírito dos blocos do ZX81 já coloridos, com placar
compacto em letras de bloco. A **monocromática RG6** é a
fiel ao ZX81, preto sobre branco, com os mesmos desenhos
em pixel.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos** (a mistura é fiação
CoCo/Dragon). Por isso placar e mensagens da versão SG6 vão em
letras de bloco, sem troca de porta no meio do quadro. Cada
célula de caractere do SG6 (2×3 blocos) tem uma cor só, então
objetos vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py bomber-sg6`) e ainda não foi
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

Quem começa escolhe o modo: **M/espaço** = teclado,
**fogo** = joystick (não misture no meio do jogo). No
título, **H** abre a ajuda.

- Teclado: **M/espaço** solta a bomba, **O** freia e **P**
  acelera o avião.
- Joystick 1: **fogo** solta a bomba, **esquerda/direita**
  freiam e aceleram.

## Construção e testes

Fonte único em `src/bomber.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910, avião e bomba
desenhados com fundo salvo e restaurado da VRAM).
`./build.sh` recompila as três versões nas duas fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 9757 bytes / `$271D`, CG6 BASIC 9510 /
`$28FB`; mono gaming 9775 / `$272F`, mono BASIC 9528 /
`$290D`; SG6 gaming 9686 / `$26D6`, SG6 BASIC 9439 /
`$28B4`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, ajuda e volta, início por
teclado (M), avião avançando sozinho, O freando e P
acelerando, bomba com M derrubando andares e pontuando com
placar espelhado, descida a cada volta, batida em prédio e
renascimento, cidade arrasada com vida extra aos 5000 e
avanço para a fase 2 com vento, game over com recorde e
volta ao título, início por fogo (joystick) soltando bomba
com o fogo e acelerando pela direção. **24/24 verificações
em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se
o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.

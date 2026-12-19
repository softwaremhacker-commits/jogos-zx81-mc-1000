# Rocket Man — CCE MC-1000

Conversão homebrew do clássico **Rocket Man** (Software Farm,
Sinclair ZX81 16K, 1984, de Julian Chappell), o jogo de alta
resolução das plataformas e do Bubloid, para o CCE MC-1000, em
implementação original a partir das descrições públicas do
jogo: nenhuma ROM foi baixada e nenhum código, desenho ou som
do original foi copiado. Arranjos das fases, desenhos e sons
foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 11 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Os **diamantes** ficam em salientes à esquerda da tela,
separados das **plataformas e escadas** da direita por um
trecho de **água com tubarões**. Você começa na plataforma de
baixo com pouco combustível: suba pelas escadas recolhendo
**latas de combustível** (100 pontos cada, barra COMB no
topo), ligue a **mochila-foguete** e voe até os salientes
para pegar os **três diamantes** (1000 pontos cada). Voar
consome combustível e sem ele sobre a água é **splash** — uma
vida a menos. O **Bubloid**, uma bolha que persegue você
acelerando, também custa uma vida ao encostar. São **seis
fases** com arranjos diferentes de plataformas e escadas; nas
fases **4 a 6** a mochila e as latas viram um **abutre** e
**pernas de carneiro** (barra CARNE), com a mesma mecânica.
Três tipos de Bubloid se revezam pelas fases, cada um mais
rápido que o anterior. Três vidas, um jogador, **vida extra a
cada 10000 pontos**, entregue ao completar a fase, como no
original. Depois da fase 6 o ciclo recomeça com o Bubloid
mais rápido.

Adaptações declaradas: três diamantes por fase em salientes
fixos e quatro latas por fase (o original distribui mais
itens pelos arranjos dele), combustível em barra de 0 a 100
começando em 25 e cada lata valendo 30, voo que afunda
devagar sem comando para cima e pouso automático ao encostar
numa plataforma ou saliente.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `rocket-man.wav/.cas`, `rocket-man-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `rocket-man-sg6.wav/.cas`, `rocket-man-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `rocket-man-mono.wav/.cas`, `rocket-man-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — céu azul,
plataformas verdes, escadas e diamantes amarelos, latas e
jogador vermelhos, água verde. A **SG6** é a leitura em
blocos sobre fundo preto, no espírito dos blocos do ZX81 já
coloridos, com placar compacto em letras de bloco. A
**monocromática RG6** é a fiel ao ZX81, preto sobre branco,
com os mesmos desenhos em pixel.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos** (a mistura é fiação
CoCo/Dragon). Por isso placar e mensagens da versão SG6 vão em
letras de bloco, sem troca de porta no meio do quadro. Cada
célula de caractere do SG6 (2×3 blocos) tem uma cor só, então
objetos vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py rocket-man-sg6`) e ainda não foi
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
joystick (não misture no meio do jogo). No título, **H** abre
a ajuda.

- Teclado: **O/P** anda, **Q/A** sobe e desce escada (e
  comanda a altura no voo), **M/espaço** liga e desliga a
  mochila-foguete (ou bate as asas do abutre).
- Joystick 1: as quatro direções andam, sobem escada e
  comandam o voo, **fogo** liga e desliga o foguete.

## Construção e testes

Fonte único em `src/rocket-man.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910, atores desenhados
com fundo salvo e restaurado da VRAM). `./build.sh` recompila
as três versões nas duas fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 13066 bytes / `$340A`, CG6 BASIC 12819 /
`$35E8`; mono gaming 13093 / `$3425`, mono BASIC 12846 /
`$3603`; SG6 gaming 12978 / `$33B2`, SG6 BASIC 12731 /
`$3590`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, ajuda e volta, início por
teclado (M), andar para os dois lados, subir e descer escada,
lata valendo 100 e reabastecendo com placar espelhado, ligar
o foguete com M, voar consumindo combustível e pousar,
diamante valendo 1000, Bubloid pegando e renascimento, splash
na água sem combustível e renascimento, fase completa com
vida extra aos 10000 e avanço de fase, fase 4 do abutre com
perna de carneiro reabastecendo, game over com recorde e
volta ao título, início por fogo (joystick) andando, voando
com fogo, subindo e pousando. **34/34 verificações em cada
versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se o
driver do MAME renderiza o modo). Se algo sair errado, uma
foto da tela ajuda a diagnosticar.

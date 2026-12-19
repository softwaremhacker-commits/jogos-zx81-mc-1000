# Mazogs — CCE MC-1000

Conversão homebrew do clássico **Mazogs** (1982, Don Priestley/Bug-Byte,
Sinclair ZX81) para o CCE MC-1000, em implementação original: nenhuma ROM
foi baixada e nenhum código, desenho ou som do original foi copiado.
Labirinto, sprites e sons foram criados para o hardware do MC-1000 a
partir das regras publicamente descritas do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 01 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Labirinto visto de cima, com personagens grandes (a marca do Priestley)
e janela de visão rolando sobre um labirinto maior que a tela
(32×17 células, gerado por algoritmo próprio a cada nível). Busque o
tesouro no fundo do labirinto e volte com ele até a entrada —
carregando o tesouro as mãos ficam cheias, sem espada na volta.
Os Mazogs perseguem o aventureiro pelos corredores (busca em largura);
desarmado, o encontro mata. Espadas escondidas em nichos nas paredes
matam um Mazog e quebram no golpe. Prisioneiros presos nas paredes, ao
serem ouvidos, revelam o caminho com uma trilha de pontos — até o
tesouro na ida, até a saída na volta. A cada fuga, um labirinto novo,
mais Mazogs (4 a 6) e perseguição mais rápida.

Pontos: espada 20, prisioneiro 50, Mazog morto 200, tesouro 500,
fuga com o tesouro 1000. Três vidas.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Fiel-colorida SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `mazogs-sg6.wav/.cas`, `mazogs-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-sg6-title.png` |
| **Fiel monocromática** | RG6 256×192, branco sobre preto, porta `$80=$9E` | `mazogs-mono.wav/.cas`, `mazogs-mono-basic.wav/.cas` | `preview-mono.png`, `preview-mono-title.png` |
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `mazogs.wav/.cas`, `mazogs-basic.wav/.cas` | `preview.png`, `preview-title.png` |

Escolha de vídeo: o **SG6 é a versão fiel já colorida** — a grade de
64×48 blocos é exatamente a grade de blocos do ZX81 (32×24 células de
2×2), com personagens grandes em blocos e cor separando parede
(vermelha), trilha e espada (amarelas), Mazog (verde) e fundo preto.
A **monocromática RG6** é a fiel ao original, branco sobre preto, com
personagens grandes em pixel. A **CG6** é a paralela colorida em pixel,
com sprites desenhados e janela menor (8×10 células contra 16×12 do
SG6). SG4 não foi usado: com 64×32 blocos ele perderia a grade do ZX81
e os personagens grandes ficariam mais baixos que no SG6.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global** na
porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem misturar texto
com blocos** (a mistura é fiação CoCo/Dragon). Por isso placar e
mensagens da versão SG6 vão em letras de bloco, sem troca de porta no
meio do quadro. Cada célula de caractere do SG6 (2×3 blocos) tem uma
cor só. O **EMU1000 só renderiza SG4**: a versão SG6 nele aparece como
SG4; ela foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py ... sg6`) e ainda não foi conferida no MAME4droid
nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão escolhida
para a pasta `roms`, ao lado de `mc1000.zip`; inicie a máquina até o
prompt do BASIC; monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da Fita. A tela fica
parada depois do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em hardware real
pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** = joystick
(não misture no meio do jogo — o Q é o "baixo" do joystick 1).

- Teclado: **O/P** esquerda/direita, **Q** sobe, **A** desce.
- Joystick 1: direções.
- Andar contra um nicho de parede pega a espada ou ouve o prisioneiro.

## Construção e testes

Fontes em `src/` (`mazogs.c` CG6, `mazogs-sg6.c`, `mazogs-mono.c`),
compiladas com z88dk `+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto pelo AY-3-8910,
desenho incremental — a janela só redesenha quando algo muda).
`./build.sh` recompila as três versões nas duas fitas.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título, início por teclado e por fogo,
labirinto gerado (4 espadas, 4 prisioneiros, Mazogs longe da entrada,
tesouro alcançável), andar e rolagem da janela, espada e prisioneiro
nos nichos, trilha, perseguição, matar com espada, morrer desarmado,
tesouro com mãos cheias, fuga e subida de nível, game over e recomeço.
**29/29 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no MAME4droid
do Marcelo confirma (e, para o SG6, se o driver do MAME renderiza o
modo). Se algo sair errado, uma foto da tela ajuda a diagnosticar.

Limites conhecidos: movimento de célula em célula (sem rolagem suave
pixel a pixel); a geração do labirinto leva cerca de um segundo a cada
nível; sem cronômetro; um jogador.

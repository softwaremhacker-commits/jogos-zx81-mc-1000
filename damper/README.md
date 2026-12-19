# Damper — CCE MC-1000

Conversão homebrew do **Damper** do ZX81 (Quicksilva, 1983, da
fita Damper/Glooper) para o CCE MC-1000, em implementação
original a partir da descrição pública do jogo: uma cidade na
selva perde energia por causa de sanguessugas (leeches) na
grade; o jogador, como corredor da grade (grid runner, num
ciclo de cabo), percorre a grade amortecendo as linhas
pontilhadas, que viram sólidas; as sanguessugas também se movem
pela grade e tocar numa custa uma das três vidas. Nenhuma ROM
foi baixada e nenhum código, desenho ou som do original foi
copiado: a grade, os desenhos e os sons foram criados para o
hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 07 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

A grade de energia tem **14×12 quadrados**. Quadrado
**pontilhado** está energizado; o droide corre sem parar pela
grade (o jogador só o guia, como o ciclo de cabo da descrição
pública, e ele para apenas na borda) e, ao passar por um
quadrado, desliga/amortece ele, que vira **sólido**: **10
pontos** por quadrado. **Desligar todos os quadrados completa
a fase**, com bônus de 250 + 50 por fase.

As **sanguessugas perseguem o droide** pela grade, procurando
o caminho mais curto até ele. Tocar numa custa **1 das 3
vidas** (vida extra a cada 3000 pontos): o droide e as
sanguessugas voltam aos cantos, com uma breve
invulnerabilidade piscando, e **o progresso da grade fica** —
a descrição pública não diz que as sanguessugas religam
quadrados, então nesta conversão elas **não religam** nada.

As fases ficam mais difíceis: **2 sanguessugas na fase 1, 3 na
fase 2, 4 na fase 4 e 5 da fase 6 em diante**, andando mais
rápido e perseguindo com menos desvio a cada fase. O droide
anda mais rápido que elas, então completar a grade é sempre
alcançável — o risco é ficar encurralado num canto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `damper.wav/.cas`, `damper-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6 256×192, preto sobre branco, porta `$80=$9E` | `damper-mono.wav/.cas`, `damper-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `damper-sg6.wav/.cas`, `damper-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a grade pede as três leituras. A **CG6** é a
paralela colorida em pixel (grade azul, quadrados energizados
pontilhados de amarelo, desligados sólidos verdes, droide
vermelho, sanguessugas amarelas de boca vermelha). A **RG6** é
a fiel ao ZX81, preto sobre branco, com o pontilhado mais
espaçado (o pixel lógico dobra na horizontal) virando sólido
preto. A **SG6** é a de blocos: cada quadrado são 2 células de
caractere (4×3 elementos) sobre fundo preto, com moldura azul;
a grade 14×12 de células 8×12 foi alinhada às células do SG6
para o desenho ser direto nas três versões.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global**
na porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem
misturar texto com blocos** (a mistura é fiação CoCo/Dragon). Por
isso placar e mensagens da versão SG6 vão em letras de bloco
(placar compacto: pontos, `F` fase, `V` vidas, `R` restantes),
sem troca de porta no meio do quadro. O **EMU1000 não renderiza
SG6**: a versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py damper-sg6`) e ainda não foi conferida
no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie a
máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte Play
no Controle da Fita. A tela fica parada depois do `TLOAD`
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

- Teclado: **O/P** esquerda/direita, **Q** sobe, **A** desce.
- Joystick 1: as quatro direções guiam o droide.

O droide corre sozinho na direção atual; as teclas só mudam a
direção dele. Fogo (M/espaço ou botão) começa o jogo e volta
do fim de jogo ao título.

## Construção e testes

Fonte único em `src/damper.c` (as três versões saem de `-DMONO`
e `-DSG6`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz lida direto pelo AY-3-8910, desenho incremental — só o
quadrado que muda e as entidades, que apagam repintando o
quadrado sob elas; células e entidades são padrões de bytes
desenhados direto na VRAM). `./build.sh` recompila as três
versões nas duas fitas.

Todas cabem nos **16 KB** (fim do BSS bem abaixo de `$4000` nas
seis fitas):

| Fita | Binário | Fim do BSS |
|---|---:|---:|
| `damper` (CG6 gaming) | 9311 bytes | `$255F` |
| `damper-basic` (CG6 BASIC) | 9064 bytes | `$273D` |
| `damper-mono` (RG6 gaming) | 9265 bytes | `$2531` |
| `damper-mono-basic` (RG6 BASIC) | 9018 bytes | `$270F` |
| `damper-sg6` (SG6 gaming) | 9514 bytes | `$262A` |
| `damper-sg6-basic` (SG6 BASIC) | 9267 bytes | `$2808` |

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões): título, início por teclado e
por fogo, droide correndo e desligando quadrados (+10 cada),
sanguessuga saindo do canto perseguindo, guia nos quatro
sentidos nos dois modos, sanguessuga **não** religando
quadrado desligado, toque custando vida com o progresso da
grade preservado, vida extra aos 3000, desligar o último
quadrado completando a fase (fases 2 e 3 com mais
sanguessugas), fim de jogo ao perder as vidas e recomeço.
**30/30 verificações em cada versão** (CG6, mono RG6 e SG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do
MAME renderiza o modo). Se algo sair errado, uma foto da tela
ajuda a diagnosticar.

Limites conhecidos: um jogador; a grade é a mesma em todas as
fases, mudando número, velocidade e precisão das
sanguessugas; sem arma nem botão de ação durante o jogo, como
na descrição pública (só guiar o droide).

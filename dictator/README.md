# Dictator — CCE MC-1000

Conversão homebrew do clássico **Dictator** (Don Priestley,
Sinclair ZX81) para o CCE MC-1000, em implementação original:
nenhuma ROM foi baixada e nenhum código, texto, desenho ou som
do original foi copiado. O país fictício (Costa Verde), as
decisões, os textos em português, o retrato e os sons foram
criados para o hardware do MC-1000 a partir das regras
publicamente descritas do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 04 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Depois do golpe, o país é seu — mês a mês. Cada mês abre com o
**relatório**: receita e despesa do tesouro (a receita depende
dos fazendeiros e do povo; a despesa, do exército e da polícia
secreta) e as barras de **popularidade** dos cinco grupos —
**exército, povo, fazendeiros, polícia secreta** e a **força da
guerrilha** (essa, quanto maior, pior). Em seguida vem a
**decisão do mês**: seca, greve geral, generais pedindo aumento,
jornal criticando o regime, guerrilha atacando quartel,
petróleo na costa, terremoto, o vice conspirando... São 18
decisões embaralhadas, cada uma com 2–3 opções, custo em
milhões mostrado antes da escolha e efeitos grupo a grupo
mostrados depois. A popularidade deriva de volta rumo a 50 todo
mês; a guerrilha cresce se o povo estiver infeliz e encolhe com
polícia forte. Tesouro no vermelho atrasa salários e irrita
exército e povo.

No fim de cada mês, o menu que importa: **continuar
governando**, **desviar $5M para a conta na Suíça** (irrita povo
e polícia secreta, e dá para repetir enquanto houver tesouro)
ou **fugir do país** com o que desviou — fugir com a polícia
secreta fraca é arriscado: ela pode estar esperando no
aeroporto. Se exército, povo, fazendeiros ou polícia chegarem a
0%, se a guerrilha chegar a 100% ou se o tesouro quebrar
(abaixo de −$10M), você é deposto: golpe militar, revolta
popular, fome no campo, atentado, vitória da guerrilha ou
falência. Sobreviver **60 meses** aposenta o ditador como lenda,
com estátua na praça. Pontuação: $10 por milhão na Suíça + 5
por mês no poder (+200 pela aposentadoria); recorde na tela de
título.

## As duas versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `dictator.wav/.cas`, `dictator-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, branco sobre preto, porta `$80=$9E` | `dictator-mono.wav/.cas`, `dictator-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: o Dictator é jogo de texto e relatório, então
a **fiel monocromática RG6** reproduz a leitura do ZX81 —
relatórios, barras e retrato em branco sobre preto, com o
cabeçalho invertido. A **paralela colorida CG6** usa o fundo
azul, texto amarelo, barras de popularidade em blocos verdes
(vermelhas quando um grupo está em perigo ou a guerrilha está
forte), ícones coloridos por grupo (estrela, pessoa, trigo,
olho, bandeira) e o retrato do ditador em cores — quepe,
óculos escuros, farda e medalhas. SG6 não foi usado: no
MC-1000 de fábrica o A/S é **global** na porta `$80`, sem
misturar texto com blocos, e as letras de bloco do SG6
caberiam só umas 8 linhas por tela, pouco para relatórios e
decisões; os gráficos de popularidade em blocos vão em CG6.
(Além disso, o EMU1000 só renderiza SG4.)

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
joystick 1 (não misture no meio do jogo — o Q é o "baixo" do
joystick 1).

- **Q/A** (ou O/P) movem o cursor nos menus; **M/espaço**
  escolhe e confirma as telas de relatório e resultado.
- Joystick 1: cima/baixo movem, fogo escolhe e confirma.

## Construção e testes

Fonte único em `src/dictator.c` (a variante mono por `-DMONO`),
compilado com z88dk `+mc1000`, modo de jogo do MC-1000 (IRQ da
ROM não encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com reg7 reescrito a cada varredura, pontuação
espelhada nas variáveis do modo de jogo). `./build.sh`
recompila as duas versões nas duas fitas. Binários de
15,3–15,5 KB, BSS terminando em `$3D99`/`$3DA9` (gaming) e
`$3F77`/`$3F87` (BASIC) — cabe na máquina de 16 KB nas duas
fitas.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas duas versões): título e porta de vídeo,
matriz varrida sem violação de direção do AY, início por
teclado e por fogo do joystick, relatório do mês 1
(receita/despesa/tesouro/grupos conferidos), decisão com cursor
Q/A e resultado, desvio de $5M para a Suíça, mês 2, fuga com o
dinheiro e recorde, tesouro quebrado depondo, guerrilha a 100%
vencendo e povo a 0% se revoltando. **29/29 verificações em
cada versão** (CG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma. Se algo sair errado, uma foto da
tela ajuda a diagnosticar.

Limites conhecidos: 18 decisões que se repetem embaralhadas a
cada ciclo (o original tinha um repertório maior); uma decisão
por mês, sem ações livres entre elas além de desviar/fugir; o
empréstimo estrangeiro não cobra juros depois; textos sem
acentos (fonte 3×5 própria); um jogador; sem salvar partida.

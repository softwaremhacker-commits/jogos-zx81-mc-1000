# Black Crystal — CCE MC-1000

Conversão homebrew do clássico **Black Crystal** (Carnell,
Sinclair ZX81) para o CCE MC-1000, em implementação original:
nenhuma ROM foi baixada e nenhum código, texto, mapa, desenho
ou som do original foi copiado. Os 4 mapas, os textos em
português, os monstros, os desenhos em blocos e os sons foram
criados para o hardware do MC-1000 a partir das descrições
publicamente conhecidas do jogo (aventura de fantasia em
capítulos: explorar terras, combater monstros, coletar
tesouros e recuperar o cristal negro).

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 05 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Aventura de fantasia em **4 capítulos**, cada um um mapa de
16×10 casas para explorar casa a casa:

1. **Vale Verde**, 2. **Deserto do Sol**,
3. **Montanhas Geladas** — em cada um, derrote o **guardião
   da caverna (C)** para obter um **fragmento do cristal** e
   abrir o **portão (G)** para a terra seguinte.
4. **Terra do Cristal** — entre na **torre (K)**, vença o
   guardião final e **recupere o cristal negro**: fim
   alcançável, com tela de vitória, pontuação e recorde.

No caminho: **tesouros (T)** com ouro (e poção a cada 3),
**vila (V)** com pousada/loja — curar tudo $10, poção $8,
espada $40 e armadura $40 (até o nível 3 de cada) —,
**santuário (R)** que restaura HP/MP, florestas e montanhas
com encontros aleatórios mais frequentes, água e muros que
bloqueiam a passagem. O HUD mostra capítulo, HP, MP, nível,
ouro e fragmentos; o **inventário** (M/fogo no mapa) lista
fragmentos, tesouros, monstros vencidos, XP, poções, espada
e armadura.

**Combate por turnos** contra lobos, goblins, orcs,
espectros, trolls e guardiões, desenhados em blocos grandes:
**atacar** (dano cresce com nível e espada), **magia**
(3 MP, dano maior), **poção** (+15 HP) ou **fugir** (65%;
do guardião não se foge). Vitória rende ouro e XP; subir de
nível aumenta HP/MP máximos e restaura tudo. Se o HP zerar,
o herói cai e a aventura termina. Pontuação: tesouros ×50,
monstros ×25, fragmentos ×200, ouro, nível ×10 e +1000 pelo
cristal; recorde na tela de título.

## As duas versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `black-crystal.wav/.cas`, `black-crystal-basic.wav/.cas` | `preview.png`/`preview-cg6.png`, `preview-title.png`/`preview-title-cg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, branco sobre preto, porta `$80=$9E` | `black-crystal-mono.wav/.cas`, `black-crystal-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

A **fiel monocromática RG6** reproduz a leitura do ZX81 —
mapa, HUD e cenas em branco sobre preto. A **paralela
colorida CG6** desenha mapa e cenas em blocos coloridos:
planície/floresta verdes, água azul, montanhas amarelas,
muros/caverna/portão/torre vermelhos, vila/tesouro/santuário
amarelos, herói de capa vermelha, monstros e cristal em
blocos. SG6 não foi usado: no MC-1000 de fábrica o A/S é
**global** na porta `$80`, sem misturar texto com blocos, e
as letras de bloco do SG6 caberiam só umas 8 linhas por
tela, pouco para mapa + HUD + menus; os blocos vão em CG6.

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

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo**
= joystick 1 (não misture no meio do jogo — o Q é o "baixo"
do joystick 1).

- Mapa: **Q/A/O/P** (ou direções do joystick) movem o herói;
  **M/fogo** abre o inventário.
- Menus (combate e vila): **Q/A** movem o cursor, **M/espaço**
  escolhe; no joystick, cima/baixo e fogo.

## Construção e testes

Fonte único em `src/black-crystal.c` (a variante mono por
`-DMONO`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz lida direto pelo AY-3-8910 com reg7 reescrito a cada
varredura, pontuação espelhada nas variáveis do modo de
jogo). `./build.sh` recompila as duas versões nas duas fitas.
Binários de 15,1–15,5 KB, BSS terminando em
`$3D6E`/`$3D09` (gaming) e `$3F4C`/`$3EE7` (BASIC) — **cabe
na máquina de 16 KB** nas duas fitas e nas duas versões.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas duas versões): título e porta de vídeo,
matriz varrida sem violação de direção do AY, início por
teclado, mapa do capítulo 1 e atributos iniciais, movimento
nas quatro direções (fugindo de encontro aleatório quando
surge), parede bloqueando, inventário, tesouro, vila
(comprar poção e sair), guardião da caverna e fragmento,
portões até o capítulo 4, torre e cristal recuperado com
pontuação/recorde, recomeço e morte para o guardião,
recomeço pelo fogo do joystick. **36/36 verificações em cada
versão** (CG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma. Se algo sair errado,
uma foto da tela ajuda a diagnosticar.

Limites conhecidos (corte de escopo para caber em 16 KB):
4 capítulos com mapas de 16×10 (o original tinha terras bem
maiores e mais capítulos); combate por turnos em menu, sem
combate em tempo real no mapa; 5 tipos de monstro comum +
guardiões, com 3 silhuetas em blocos; sem salvar partida;
textos sem acentos (fonte 3×5 própria); um jogador.

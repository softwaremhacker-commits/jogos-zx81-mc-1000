# Sorcerer's Castle — CCE MC-1000

Conversão homebrew do clássico **Sorcerer's Castle** (aventura/RPG
de masmorra, Sinclair ZX81) para o CCE MC-1000, em implementação
original: nenhuma ROM foi baixada e nenhum código, desenho, som,
texto ou mapa do original foi copiado. Castelo, sprites e sons
foram criados para o hardware do MC-1000 a partir das regras
publicamente descritas do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 07 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Exploração de castelo/masmorra visto de cima, com combate por
turnos, em 3 andares de 16×12 células (mapas próprios, um por
andar). Em cada andar: explore as salas, junte tesouros, poções,
a espada mágica e a chave; abra a porta da câmara, enfrente o
feiticeiro, pegue a coroa que ele deixa e saia pela escada para
subir de andar. Vencer o 3º andar vence o jogo — a vitória é
alcançável do começo ao fim (chave, tesouros e espada sempre
alcançáveis; feiticeiro e escada só atrás da porta).

Combate por turnos: andar contra um monstro ataca (dano 2–5, +3
com a espada); depois de cada ação do jogador os monstros agem —
perseguem se estiverem a até 7 células, atacam se estiverem ao
lado, vagueiam se estiverem longe. O feiticeiro bate forte ao
lado e lança feitiço a até 3 células de distância. Andares mais
altos têm mais monstros (3, 4 e 5) e monstros e feiticeiro mais
fortes. HP inicial 20 (máximo 24, +6 ao subir de andar); fogo
bebe uma poção e cura 8. Uma vida: HP zerado é o fim.

Pontos: tesouro 150 (e +50 de ouro), chave e espada 100, poção
25, abrir a porta 50, monstro morto 100, feiticeiro 1000, sair
com a coroa 500.

Cortes de escopo declarados (limite duro de 16 KB): mapas fixos
em vez de masmorra procedural; sem parser de texto nem tela de
inventário (itens aparecem na linha de estado); o feiticeiro não
anda pela câmara (ataca e lança feitiço parado); monstros não
abrem a porta nem pisam nos itens; uma vida só, sem continuar.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `sorcerers-castle.wav/.cas`, `sorcerers-castle-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, branco/preto (CSS=1), porta `$80=$9E` | `sorcerers-castle-mono.wav/.cas`, `sorcerers-castle-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `sorcerers-castle-sg6.wav/.cas`, `sorcerers-castle-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida em pixel —
chão azul, paredes vermelhas de tijolo, cavaleiro e tesouros
amarelos, monstros e feiticeiro verdes. A **monocromática
RG6/HGR** é a fiel ao ZX81, preto sobre branco, com as mesmas
coordenadas lógicas 128×192 (cada pixel lógico ocupa 2 px RG6).
A **SG6** é a de blocos: cada célula do castelo (8×12 lógicos)
vira 4×3 elementos, exatamente uma fileira de células de
caractere de altura, para a cor de uma célula não sangrar para a
fileira vizinha; chão preto com pontos azuis, paredes vermelhas,
cavaleiro amarelo, monstros verdes, feiticeiro azul.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é **global**
na porta `$80` — a tela inteira é texto, SG4 ou SG6, **sem
misturar texto com blocos** (a mistura é fiação CoCo/Dragon). Por
isso placar e mensagens da versão SG6 vão em letras de bloco, sem
troca de porta no meio do quadro. Cada célula de caractere do SG6
(2×3 blocos) tem uma cor só. O **EMU1000 não renderiza SG6**: a
versão SG6 foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py sorcerers-castle-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie a
máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte Play
no Controle da Fita. A tela fica parada depois do `TLOAD` enquanto
a máquina escuta — é esperado.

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
- Joystick 1: direções.
- Andar contra um monstro ataca; andar contra a porta com a
  chave abre a porta.
- **M/espaço** ou **fogo**: bebe uma poção (cura 8 de HP).
- Segurar a direção repete o passo após uma pausa.

## Construção e testes

Fonte único em `src/sorcerers-castle.c` (variantes por `-DMONO` e
`-DSG6`), compilado com z88dk `+mc1000`, modo de jogo do MC-1000
(IRQ da ROM não encadeada, tick próprio de 368 Hz, matriz lida
direto pelo AY-3-8910, desenho incremental — só a célula que muda
redesenha). `./build.sh` recompila as três versões nas duas
fitas.

Tamanhos e memória (limite duro de 16 KB, BSS abaixo de `$4000`
em todas): binários gaming de 13.131 a 13.262 bytes e BASIC de
12.884 a 13.015 bytes; `__BSS_END` entre `$344B` (SG6 gaming) e
`$36AC` (CG6 BASIC), o pior caso — folga de pelo menos 2.388
bytes até `$4000`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões): título, início por teclado e por fogo,
andar nos 4 sentidos, parede que para sem gastar turno, tesouro,
poção, chave e espada recolhidos, porta trancada sem chave e
aberta com chave, combate corpo a corpo (matar, ser ferido,
perseguição), poção bebida curando, escada sem coroa que não
sai, feiticeiro morto deixando a coroa, subida de andar, vitória
no 3º andar, morte, game over e recomeço, joystick nas 4
direções. **38/38 verificações em cada versão** (CG6, mono RG6 e
SG6).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid do Marcelo confirma (e, para o SG6, se o driver do
MAME renderiza o modo). Se algo sair errado, uma foto da tela
ajuda a diagnosticar.

Limites conhecidos: movimento de célula em célula por turnos (sem
animação de golpe além do som e da mensagem); o desenho da tela
de título e de cada andar leva cerca de um segundo; um jogador.

# The Oracle's Cave — CCE MC-1000

**Substituto declarado do Pengo.** O Pengo (arcade da
Sega, 1982) não teve edição ZX81 em descrição pública:
foi portado para Atari 2600/5200/8-bit, Commodore 64 e
Game Gear, e no ZX Spectrum houve clones (Freez'Bees,
Pengy), sem edição ZX81 do próprio Pengo. No lugar dele
entra um clássico ZX81 confirmado e ainda não convertido
no conjunto: **The Oracle's Cave** (Doric Computer
Services, ZX81, 1981; refeito depois para Spectrum e
C64), fora dos 104 jogos das sequências 01–26 e dos
títulos em paralelo na sequência 27.

Conversão homebrew em implementação original a partir das
descrições públicas: o aventureiro está preso na entrada
do complexo de cavernas do Oráculo e só sai cumprindo a
missão — juntar **pelo menos 40 unidades de tesouro**,
derrotar o **monstro escolhido** (gigante, aranha, dragão
ou cavaleiro), recuperar o **tesouro que ele guarda** e
por fim derrotar o **próprio Oráculo**, dentro de **cinco
dias**, administrando energia, ferimentos, armas e
descanso. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado; desenhos e sons
foram criados para o hardware do MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 27 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

A caverna tem **4 níveis** em grade, ligados por escadas
(para baixo no canto inferior direito, para cima no
canto superior esquerdo). No título escolhe-se a missão
com **O/P ou 1–4**: gigante (muita vida, lento), aranha
(pouca vida, rápida), dragão (cospe fogo alinhado a até
3 casas) ou cavaleiro. O monstro da missão guarda o
nível 3; o Oráculo espera no nível 4, **selado** —
invulnerável — até o aventureiro ter **40+ de tesouro e
o tesouro da missão**; derrotado o Oráculo, a **saída**
do nível 4 abre e pisar nela vence, com bônus pelo tempo
restante.

Tesouros valem 5, 10 ou 15; comida restaura energia;
a espada do nível 2 sobe o poder de arma (dano do ataque
à frente = arma, mais 0 ou 1). Monstros comuns caçam
quem chega perto e ferem no contato: **8 ferimentos ou
energia zero matam**, assim como o fim do quinto dia.
**Descansar** custa 1 hora e devolve 2 de energia e cura
1 ferimento; cada dia que vira custa 1 de energia. O
relógio corre em tempo real (1 hora de jogo a cada cerca
de 2,5 segundos). Pontos: tesouro ×10, monstro 100,
missão 500, Oráculo 1000, bônus de tempo na vitória.

Adaptações declaradas desta conversão: caverna em grade
de 4 níveis com muros e pilares fixos (o original gera o
complexo e usa comandos de uma letra com animação
lateral), combate em tempo real à frente, valores exatos
de dano/vida/pontos, ritmo do relógio, descanso de 1 hora
por comando, pausa e suporte a joystick. Adaptação de
cor: a paleta CSS=0 do MC6847 não tem preto, então a
versão colorida usa **fundo azul, paredes vermelhas,
aventureiro e monstros comuns verdes, tesouro e texto
amarelos**, monstro da missão amarelo e Oráculo vermelho;
na SG6 o fundo é preto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `oracles-cave.wav/.cas`, `oracles-cave-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `oracles-cave-mono.wav/.cas`, `oracles-cave-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `oracles-cave-sg6.wav/.cas`, `oracles-cave-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
paredes, tesouro, missão e Oráculo se distinguem pela
cor. A **monocromática RG6** é a fiel ao ZX81, preto
sobre branco. A **SG6** é a caverna em blocos sobre fundo
preto, com HUD em fonte mini 3×3.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py oracles-cave-sg6`) e ainda não foi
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

No título: **O/P ou 1–4** escolhem o monstro da missão,
**H** abre a ajuda, **M**/espaço/ENTER começam pelo
teclado e o **fogo** do joystick começa no modo joystick.
Quem abre pelo fogo dirige de joystick (não misture os
dispositivos no meio da partida: o **Q** do teclado é a
mesma linha do "baixo" do joystick 1, e quem começa
escolhe o dispositivo).

Na partida:

- **O/P/I/Q** movem (também **5/8/7/6**); no joystick,
  as quatro direções. A última direção é a frente do
  ataque.
- **M** ou **espaço** ataca a casa à frente (teclado);
  **fogo** ataca (joystick).
- **R** descansa 1 hora (teclado); no joystick, **baixo +
  fogo** descansa.
- **ENTER** pausa e retoma.
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/oracles-cave.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`,
modo de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910 com
o reg7 reescrito a cada varredura, desenho incremental
das células e entidades e do HUD). `./build.sh` recompila
as três versões nas duas fitas e confere BSS < `$4000`.
Sem soma de comparações booleanas no fonte (o sccz80
miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15613 bytes / `$3DFD`, CG6 BASIC
15366 / `$3FDB`; mono gaming 15622 / `$3E06`, mono BASIC
15375 / `$3FE4`; SG6 gaming 15517 / `$3D9D`, SG6 BASIC
15270 / `$3F7B`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, escolha da missão por tecla
e por O/P, ajuda e volta, início pelo teclado no nível 1,
movimentos O/P/I/Q, parede que bloqueia, tesouro e comida
coletados, monstro adjacente que fere, ataque que fere e
mata pontuando, descanso de 1 hora com energia e cura,
escada que desce ao nível 2, espada que sobe a arma,
escada que sobe de volta, chegada ao nível 3, monstro da
missão derrotado largando seu tesouro, tesouro da missão
recuperado, chegada ao nível 4, Oráculo selado sem os 40
de tesouro, pausa e retomada com ENTER, Oráculo derrotado
com 40+missão, saída aberta com vitória e recorde, fim
do prazo de cinco dias, abandono com T, morte pelo oitavo
ferimento e, em máquina fresca, joystick (fogo começa,
quatro rumos e fogo ataca). **44/44 verificações em cada
versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste e foram conferidas visualmente.
O teste pegou um defeito real antes da entrega: o HP do
monstro em `unsigned char` sofria underflow e o monstro
da missão nunca morria; corrigido e retestado.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/oracles-cave.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `oracles-cave.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$3DFD`).
- `oracles-cave-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$3FDB`).
- `oracles-cave-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3E06`).
- `oracles-cave-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$3FE4`).
- `oracles-cave-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3D9D`).
- `oracles-cave-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3F7B`).
- `oracles-cave*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo e
  do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem, da
  fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da
  versão em blocos SG6.

Preparado por Marcelo Coelho Silva.

# Time Bandits — CCE MC-1000

**Edição ZX81 confirmada, sem troca.** O índice público
ZX81 Missing in Action (zx81stuff.org.uk) lista
*Time Bandits*, da Newsoft, como fita de ZX81, e a
resenha contemporânea reproduzida no Spectrum Computing
descreve o jogo: seis jogos separados no lado 1, todos
combinados num jogo de aventura no lado 2 —
*Minotaur's Labyrinth* (coletar objetos num labirinto),
*Napoleon's Army* (o mesmo, sem labirinto), *Titanic*
(sorte para não ser afundado por um iceberg), *Tower of
London* (beefeaters aleatórios), *Combination* (lembrar
um número) e *Castle of Evil* (cruzar uma teia com
hostis convergindo). Não havia pasta `time-bandits`
entre os jogos já convertidos (sequências 01–34),
conferido em `jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
os desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 35 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **F**/**N**/**D** escolhem o nível (fácil,
normal, difícil — muda o número de inimigos), **H** abre
a ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Você é o
bandido do tempo e atravessa as **seis épocas em
sequência**, numa grade de 16×11 casas, um passo por
turno (os inimigos andam depois de você):

1. **Minotauro** — labirinto; pegue os 5 tesouros
   fugindo do minotauro, que persegue um turno sim,
   outro não.
2. **Napoleão** — campo aberto; 5 tesouros e soldados
   que alternam perseguição e passo aleatório.
3. **Titanic** — atravesse até a saída à direita
   desviando dos icebergs que derivam para a esquerda.
4. **Torre de Londres** — 4 joias entre muros, com
   beefeaters andando ao acaso.
5. **Combinação** — memorize o número de 4 dígitos e
   repita-o (3 tentativas; errar recomeça a digitação).
6. **Castelo do Mal** — cruze a teia até a saída com
   hostis convergindo para você.

Tesouro vale 50 pontos, época limpa vale 100. Ser pego
(ou esgotar as tentativas da combinação) custa uma das
3 vidas e reinicia a época; sem vidas, o jogo acaba.
Limpar as seis épocas sobe o ciclo e recomeça do
minotauro. Recorde guardado só na sessão.

Adaptações declaradas desta conversão: as descrições
públicas confirmam as seis épocas e o objetivo de cada
uma, mas não os números do original — grade 16×11,
quantidades de tesouros/inimigos, pontos, 3 vidas com
reinício da época, ritmo de perseguição de cada inimigo,
número de 4 dígitos com 3 tentativas e a sequência fixa
das épocas com ciclos (em vez dos dois lados da fita,
jogos separados + aventura combinada) são leitura
jogável do tema descrito. Pausa e suporte a joystick
são do padrão do conjunto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `time-bandits.wav/.cas`, `time-bandits-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `time-bandits-mono.wav/.cas`, `time-bandits-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `time-bandits-sg6.wav/.cas`, `time-bandits-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
tabuleiro xadrez verde/azul, paredes vermelhas,
tesouros e bandido amarelos, inimigos vermelhos. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, em silhueta. A **SG6** desenha em elementos de
bloco; HUD em fonte mini 3×3 e mensagens em letras de
bloco. Como a cor do SG6 é por byte de 2×3 blocos, casas
vizinhas podem dividir a cor do byte e os desenhos se
fundem um pouco — é o limite do modo, declarado aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda, placar e mensagens da versão SG6 vão em
letras de bloco. O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py time-bandits-sg6`) e ainda não
foi conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da
versão escolhida para a pasta `roms`, ao lado de
`mc1000.zip`; inicie a máquina até o prompt do BASIC;
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da
Fita. A tela fica parada depois do `TLOAD` enquanto a
máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no
nome, digite `LOAD`, aperte Play e depois `RUN`.
Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

No título: **F** fácil, **N** normal, **D** difícil,
**H** ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Quem abre
pelo fogo dirige de joystick (não misture os dispositivos
no meio da partida: o **Q** do teclado é a mesma linha do
"baixo" do joystick 1, e quem começa escolhe o
dispositivo).

Na partida:

- **7** sobe, **6** desce, **5** esquerda, **8** direita
  (também **O** esquerda e **P** direita). No joystick,
  as quatro direções. Parede bloqueia sem gastar o turno.
- **M**/espaço (teclado) ou **fogo** (joystick): espera
  um turno no lugar — os inimigos andam.
- Na **Combinação**: digite os dígitos no teclado; no
  joystick, **cima/baixo** mudam o dígito e o **fogo**
  confirma.
- **ENTER** pausa e retoma (também no modo joystick).
- **X** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/time-bandits.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental: só as casas que mudam são
redesenhadas). `./build.sh` recompila as três versões
nas duas fitas e confere BSS < `$4000`. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila
esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com
BSS < `$4000`): CG6 gaming 13558 bytes / `$35F6`, CG6
BASIC 13311 / `$37D4`; mono gaming 13594 / `$361A`, mono
BASIC 13347 / `$37F8`; SG6 gaming 13319 / `$3507`, SG6
BASIC 13072 / `$36E5`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, dificuldades F/N/D, ajuda e
volta, início pelo teclado (época 0, 5 tesouros, 3
vidas), movimento 8/5/7/6 com o minotauro perseguindo,
parede bloqueando sem gastar turno, espera com M,
coleta de tesouro (+50), captura perdendo vida e
reiniciando a época, as seis épocas em sequência
(Napoleão com 5 tesouros, Titanic alcançando a saída,
Torre com 4 joias, Combinação mostrando o número,
dígito errado gastando tentativa e número certo
limpando, Castelo alcançando a saída), novo ciclo,
pausa e retomada com ENTER, última vida encerrando,
abandono com X e, em máquina fresca, joystick (fogo
começa, quatro direções com Q descendo, fogo espera um
turno, avanço até a Combinação e fogo confirmando os
dígitos, ENTER pausa/retoma). **46/46 verificações em
cada versão** (CG6, mono RG6 e SG6). As prévias saem do
framebuffer desse teste e foram conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/time-bandits.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `time-bandits.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$35F6`).
- `time-bandits-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$37D4`).
- `time-bandits-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$361A`).
- `time-bandits-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$37F8`).
- `time-bandits-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3507`).
- `time-bandits-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$36E5`).
- `time-bandits*.map` — símbolos dos builds (o smoke lê
  as variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo e
  do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem,
  da fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da
  versão em blocos SG6.

Preparado por Marcelo Coelho Silva.

# Knights & Demons — CCE MC-1000

**Edição ZX81 confirmada.** *Knights & Demons* (Kabuto
Factory, 2013) teve edição para **ZX81 16K**, ao lado das
de ZX Spectrum, MSX, Amstrad CPC, Commodore 64 e outras,
conforme descrições públicas (TechPlay,
https://techplay.gg/games/knights-demons, que lista o ZX81
entre as plataformas; catálogo Sinclair Library,
https://www.zx-spectrum-archive.uk/titles?availability=available&page=273,
que registra "Knights & Demons — Kabuto Factory ZX81
16K"). As regras descritas: variante do puzzle *Lights
Out* num tabuleiro de peças cavaleiro/demônio; tocar uma
peça inverte ela e as vizinhas ortogonais (a cruz); o
objetivo é deixar todas as peças iguais, cavaleiros ou
demônios, antes do fim do tempo; as **lanças** (*pikes*)
são limitadas, invertem uma peça só e **não repõem** entre
tabuleiros; acima do tabuleiro, o medidor com a serpente
de duas cabeças desloca para um lado ou outro conforme o
tabuleiro fecha em cavaleiros ou demônios, e chegar a uma
das pontas encerra o jogo pelo bem ou pelo mal; há três
dificuldades (fácil, normal e difícil), sem penalidade por
número de jogadas.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código, desenho ou som do original foi copiado;
os desenhos e sons foram criados para o hardware do
MC-1000.

Preparado por Marcelo Coelho Silva.

Sequência 33 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **F**/**N**/**D** escolhem o nível (fácil,
normal, difícil), **H** abre a ajuda, **M**/espaço/ENTER
começam pelo teclado e o **fogo** do joystick começa no
modo joystick. O tabuleiro é 5×5: mova o cursor (moldura
dupla) e toque numa peça para inverter a cruz — ela e as
vizinhas de cima, baixo, esquerda e direita trocam de
cavaleiro para demônio e vice-versa. Fechar o tabuleiro
com todas iguais vale **100 + o tempo restante** e move a
serpente do medidor um passo para o lado de quem fechou
(demônios à esquerda, cavaleiros à direita, de −5 a +5);
na ponta, o bem ou o mal vence e o jogo acaba. Se o
relógio zerar antes de fechar, o jogo acaba também.

A **lança** inverte uma peça só, sem tocar nas vizinhas —
o socorro para a peça isolada —, mas o estoque é o da
partida inteira e não repõe entre quadros. Cada quadro
novo embaralha mais um pouco (o embaralhamento aplica
toques em cruz a partir do quadro todo cavaleiro, então
sempre há solução). Recorde guardado só na sessão.

Níveis: **fácil** — embaralha com 4 toques, 120 segundos
por quadro, 3 lanças; **normal** — 8 toques, 180
segundos, 5 lanças; **difícil** — 14 toques, 240
segundos, 8 lanças (mais tempo e lanças no difícil, como
nas descrições do original). A cada quadro, +2 toques de
embaralhamento até +10 sobre a base do nível.

Adaptações declaradas desta conversão: as descrições
públicas confirmam as regras acima, mas não o tamanho do
tabuleiro nem os números exatos — 5×5 (o clássico do
*Lights Out*), medidor de −5 a +5 (cinco fechamentos
líquidos para um lado encerram), tempos, lanças,
embaralhamento e pontos (100 + tempo) são leitura
jogável do tema descrito. Pausa e suporte a joystick são
do padrão do conjunto.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `knights-demons.wav/.cas`, `knights-demons-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `knights-demons-mono.wav/.cas`, `knights-demons-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `knights-demons-sg6.wav/.cas`, `knights-demons-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
cavaleiro de elmo e escudo amarelos com penacho e cruz
vermelhos sobre verde, demônio azul de chifres amarelos
sobre vermelho, fundo azul. A **monocromática RG6** é a
fiel ao ZX81, preto sobre branco: cavaleiro preto sobre
branco, demônio invertido (branco sobre preto), separados
pela silhueta e pela inversão. A **SG6** desenha cada peça
em elementos 10×6 alinhados aos bytes do modo: demônio
como rosto azul de olhos e boca pretos, cavaleiro como
elmo e escudo amarelos com a cruz vermelha; HUD em fonte
mini 3×3 e mensagens em letras de bloco. Como a cor do
SG6 é por byte de 2×3 blocos, bordas vizinhas podem
dividir a cor do byte — é o limite do modo, declarado
aqui.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda, placar e mensagens da versão SG6 vão em
letras de bloco. O **EMU1000 não renderiza SG6**: a
versão foi testada em harness próprio que decodifica o
SG6 (`tests/smoke_z80.py knights-demons-sg6`) e ainda não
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
  (também **O** esquerda e **P** direita); no joystick,
  as quatro direções. O cursor trava na borda do
  tabuleiro.
- **M**/espaço (teclado) ou **fogo** (joystick): toca a
  peça e inverte a cruz.
- **L**: usa uma lança na peça do cursor (inverte uma só).
  No joystick, **baixo + fogo** usa a lança sem mover o
  cursor.
- **ENTER** pausa e retoma (também no modo joystick).
- **T** abandona e volta ao título. No fim, **M**/fogo
  volta ao título.

## Construção e testes

Fonte único em `src/knights-demons.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910 com o reg7 reescrito a cada varredura,
desenho incremental: só as peças que mudam são
redesenhadas, e o relógio redesenha só o seu campo).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 10273 bytes / `$2921`, CG6 BASIC
10026 / `$2AFF`; mono gaming 10309 / `$2945`, mono BASIC
10062 / `$2B23`; SG6 gaming 10873 / `$2B79`, SG6 BASIC
10626 / `$2D57`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, dificuldades F/N/D, ajuda e
volta, início pelo teclado no normal (5 lanças, tempo,
quadro 1, medidor no centro), cursor 8/5/7/6 e trava na
borda, toque invertendo a cruz, lança L invertendo uma
peça só e sem lanças não usando, fechar em cavaleiros e
em demônios movendo a serpente e avançando de quadro sem
repor lanças, tempo esgotado encerrando, pausa e
retomada com ENTER, final do bem na ponta dos cavaleiros,
abandono com T e, em máquina fresca, joystick (fogo
começa, quatro direções com Q descendo, fogo toca a cruz,
baixo+fogo usa lança sem mover o cursor, ENTER
pausa/retoma, final do mal na ponta dos demônios).
**39/39 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste e foram
conferidas visualmente.

O que os testes não provam: carga por fita, cores
exatas, ritmo e leitura de teclado/joystick no aparelho
— isso só o teste no MAME4droid do Marcelo confirma (e,
para o SG6, se o driver do MAME renderiza o modo). Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/knights-demons.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `knights-demons.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$2921`).
- `knights-demons-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$2AFF`).
- `knights-demons-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$2945`).
- `knights-demons-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$2B23`).
- `knights-demons-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$2B79`).
- `knights-demons-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$2D57`).
- `knights-demons*.map` — símbolos dos builds (o smoke lê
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

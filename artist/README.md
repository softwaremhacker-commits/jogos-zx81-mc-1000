# Artist — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Artist** (J.K. Greye Software,
Sinclair ZX81 16K, 1981), terceiro programa da Games Tape 2
(com Starfighter e Pyramid): programa de desenho em que se
desenha na tela com um cursor movido pelas mesmas teclas de
**1 a 9** do Starfighter (a etiqueta de comandos era
compartilhada), o desenho acabado pode ser guardado em uma
de **10 memórias** para recuperar depois e, no original,
copiado para a impressora Sinclair. Nenhuma ROM foi baixada
e nenhum código, desenho ou som do original foi copiado;
ferramentas, cores e sons foram criados para o hardware do
MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 13 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O programa

Tela de desenho de **38×30 células** emoldurada, cursor
piscante e três tintas. A caneta tem três modos: **erguida**
(só move), **desenhando** e **apagando**; mover com a caneta
abaixada deixa o traço. O placar do modo de jogo espelha o
número de células pintadas e o de memórias ocupadas.

Adaptado/declarado em relação ao original:

- A **cópia para a impressora Sinclair não é reproduzida**
  (não há essa impressora no MC-1000).
- Ferramentas que o original não tinha, acrescentadas nesta
  conversão: **cor** (3 tintas), **pincel** de 1 a 3,
  **linha**, **retângulo**, **círculo**, **preenchimento**,
  **inverter tintas**, **limpar com confirmação** e
  **desfazer/refazer** (vale para o traço inteiro desde que
  a caneta abaixou e para cada operação).
- As **10 memórias** guardam a tela empacotada a 2 bits por
  célula (285 bytes cada) e duram enquanto o programa roda;
  não são gravadas em fita. Recuperar uma memória vazia não
  apaga o desenho.
- As células são mais altas que largas (2×4 pixels na CG6),
  então o círculo sai oval na tela, como nos blocos do ZX81.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `artist.wav/.cas`, `artist-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `artist-sg6.wav/.cas`, `artist-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `artist-mono.wav/.cas`, `artist-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, tintas verde/amarela/vermelha, moldura verde, cursor
vermelho. A **monocromática RG6** é a fiel ao ZX81, preto
sobre branco; nela as três tintas viram preto cheio, metade
de cima e metade de baixo da célula (o valor guardado é o
mesmo nas três versões). A **SG6** é o desenho em blocos
sobre fundo preto, o modo natural para este programa.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso placar e
mensagens da versão SG6 vão em letras de bloco. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só, então
células vizinhas podem herdar a cor uma da outra nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py artist-sg6`) e ainda não foi conferida
no MAME4droid nem em hardware real.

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

Quem abre escolhe o modo: **0/espaço** = teclado,
**fogo** = joystick (não misture as direções no meio; a
tecla 9 divide a linha do fogo, por isso não abre). No
título, **H** abre a ajuda; na tela de desenho, **H** abre
a ajuda sem perder o desenho e **M/fogo** volta.

- Mover o cursor: **1 a 9** nas oito direções (7 8 9 em
  cima, 4 e 6 nos lados, 1 2 3 embaixo), como no original;
  **Q/A/O/P** também movem. No joystick, as direções movem
  e o **fogo** alterna a caneta (as teclas de ferramenta
  continuam valendo).
- **D** desenha, **E** apaga, **M** (ou **V**) ergue a
  caneta; **0**, **espaço**, **ENTER** ou **fogo** alterna
  desenhando/erguida; **5** carimba a caneta no lugar.
- **C** troca a cor (1–3), **B** troca o pincel (1–3).
- **L** linha, **R** retângulo, **K** círculo: aperte uma
  vez para marcar a âncora (no círculo, o centro), mova e
  aperte de novo para traçar.
- **F** preenche a região do cursor com a cor corrente,
  **N** inverte as tintas (cada célula avança um valor),
  **U** desfaz/refaz, **X** duas vezes limpa a tela.
- **S** guarda e **G** pega: em seguida aperte o número da
  memória, de **0 a 9** (outra tecla cancela).

## Construção e testes

Fonte único em `src/artist.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910, desenho
incremental). `./build.sh` recompila as três versões nas
duas fitas. Sem soma de comparações booleanas no fonte (o
sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15223 bytes / `$3C77`, CG6 BASIC 14976
/ `$3E55`; mono gaming 15395 / `$3D23`, mono BASIC 15148 /
`$3F01`; SG6 gaming 14758 / `$3AA6`, SG6 BASIC 14511 /
`$3C84`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões), desenhando de verdade:
título, ajuda e volta, abertura pelo 0, cursor nas teclas
1–9 e Q/A/O/P sem pintar, traço horizontal com D, caneta
erguida sem pintar, cor, pincel 2 carimbando 2×2 com o 5,
apagar com E, linha, retângulo, círculo, preenchimento do
interior, guardar nas memórias 3 e 5 (o dígito não move o
cursor, não alterna a caneta nem carimba), limpar com X X,
desfazer/refazer, recuperar, memória vazia sem apagar,
inverter e desfazer, ajuda a partir da tela preservando o
desenho e joystick (fogo abre, direções movem, fogo abaixa
a caneta, traço e fogo ergue). **46/46 verificações em cada
versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se
o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.

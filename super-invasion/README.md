# Super Invasion — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Super Invasion** (SoftSync, 1981,
para ZX80/ZX81 de 1K, anunciado na revista SYNC de
novembro/dezembro de 1981): jogo em linguagem de máquina,
sem cintilação, com **três níveis de jogo**, em que o
jogador desloca a nave para a esquerda e para a direita e
dispara lasers contra os invasores que atacam, desviando
dos lasers mortais deles; quando surge o vencedor, o jogo
**se reinicia sozinho** e a batalha recomeça. A fita
trazia também uma versão de 2K mais elaborada. Nenhuma ROM
foi baixada e nenhum código, desenho ou som do original
foi copiado; formação, valores de pontuação, desenhos e
sons foram criados para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 13 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Uma formação de **5 colunas × 4 fileiras (20 invasores)**
marcha de um lado para o outro e **desce a cada virada na
borda**, acelerando conforme é dizimada. A nave desliza na
base e dispara **um laser por vez**; os invasores revidam
com lasers que é preciso evitar.

- **Nível 1, 2 ou 3** no título (teclas **1/2/3**): muda a
  velocidade da marcha, a cadência do fogo inimigo e a
  altura inicial da formação.
- Valores desta conversão por fileira, de cima para baixo:
  **30 / 20 / 10 / 10** pontos.
- **3 vidas**: laser inimigo na nave custa uma vida; se a
  formação **pousar** na base, a batalha acaba na hora.
- Limpar a formação traz a **onda seguinte**, mais baixa e
  mais rápida, mantendo pontos e vidas.
- Fim de jogo: como no original, **reinicia sozinho** para
  o título depois de alguns segundos (M ou fogo pula).
- Recorde mantido entre partidas, um jogador.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `super-invasion.wav/.cas`, `super-invasion-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `super-invasion-sg6.wav/.cas`, `super-invasion-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `super-invasion-mono.wav/.cas`, `super-invasion-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
espaço azul, fileiras amarela, vermelha e verdes, nave
amarela, laser do jogador vermelho e lasers inimigos
vermelhos sobre o azul. A **monocromática RG6** é a fiel
ao ZX81, preto sobre branco. A **SG6** é a leitura em
blocos sobre fundo preto.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso placar e
mensagens da versão SG6 vão em letras de bloco. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só, então
objetos vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py super-invasion-sg6`) e ainda não foi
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

Quem começa escolhe o modo: **M/espaço/0** = teclado,
**fogo** = joystick (não misture no meio do jogo; a tecla 9
divide a linha do fogo, por isso não começa partida pelo
teclado). No título, **1/2/3** escolhem o nível e **H**
abre a ajuda.

- Teclado: **O/P** ou **5/8** (setas do ZX81) deslocam a
  nave, **M/espaço/0** disparam o laser.
- Joystick 1: esquerda/direita deslocam, **fogo** dispara.

## Construção e testes

Fonte único em `src/super-invasion.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910, desenho
incremental). `./build.sh` recompila as três versões nas
duas fitas. Sem soma de comparações booleanas no fonte (o
sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 11498 bytes / `$2DEA`, CG6 BASIC 11251
/ `$2FC8`; mono gaming 11512 / `$2DF8`, mono BASIC 11265 /
`$2FD6`; SG6 gaming 11513 / `$2DF9`, SG6 BASIC 11266 /
`$2FD7`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões): título, nível 2 pela tecla
2, ajuda e volta, início pelo M, nave em O/P/5/8, tiro,
abate da fileira de cima valendo 30 com placar espelhado,
onda 2 ao limpar a formação, marcha virando e descendo na
borda, laser inimigo tirando vida e retomada, pouso
encerrando com recorde, reinício automático ao título e
início por fogo (joystick) movendo e abatendo. **26/26
verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o SG6, se
o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.

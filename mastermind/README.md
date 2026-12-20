# Mastermind — CCE MC-1000

**Pendência declarada:** a edição do Mastermind no Sinclair
ZX81 e as regras de uma edição específica **não puderam ser
confirmadas em descrições públicas nesta sessão** (a
ferramenta de busca web falhou nas tentativas), e a
instrução da sequência manda não presumir pelo nome. Como a
busca também não confirmaria um substituto, o título da vaga
foi mantido com esta pendência explícita — **confirmar a
edição ZX81 antes de publicar** — e o jogo implementa as
regras clássicas e universais do Mastermind (senha de
cores): um código secreto de **4 pinos** entre **6 cores**,
com repetição permitida; **10 tentativas**; a cada palpite,
um pino "preto" para cada cor certa no lugar certo e um
pino "branco" para cada cor certa no lugar errado, sem
duplicar a contagem (cada pino do código conta uma vez só);
4 pretos vencem a rodada, esgotar as tentativas perde e o
código é revelado. Recriação 100% original: desenhos, sons
e textos criados para o MC-1000; nenhuma ROM foi baixada e
nenhum código ou arte de qualquer edição foi copiado.

**Preparado por Marcelo Coelho Silva.**

Sequência 20 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

O computador sorteia o código (cores 1 a 6, repetição
vale) e a folha mostra as 10 linhas de palpite com os pinos
de retorno ao lado. Cada palpite confirmado vale **10
pontos por pino preto e 5 por branco**; vencer dá bônus de
**50 + 10 por tentativa que sobrou**. As rodadas são sem
fim, com placar acumulado, contagem de vitórias/derrotas e
recorde da sessão. Confirmar com menos de 4 pinos é
recusado, e um quinto pino também.

Acrescentados e declarados (adaptações desta conversão,
não regras confirmadas de uma edição específica): os
valores de pontos e o bônus, rodadas sem fim com recorde,
pausa e suporte a joystick. Os pinos levam o **número da
cor** impresso (CG6 e mono) ou na paleta (SG6): a
identidade é o número, a cor ajuda — no CG6/SG6 só há 4
cores de pino, então as cores 4–6 usam padrão (moldura ou
bloco bipartido).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `mastermind.wav/.cas`, `mastermind-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `mastermind-mono.wav/.cas`, `mastermind-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `mastermind-sg6.wav/.cas`, `mastermind-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
verde, pinos amarelo/azul/vermelho/verde de moldura
amarela/amarelo de centro azul/vermelho de centro amarelo,
retorno azul (o "preto": cor e lugar certos) e amarelo
vazado (o "branco": só a cor certa). A **monocromática
RG6** é a fiel ao ZX81, preto sobre branco, com retorno
preto cheio e branco vazado, como no jogo físico. A **SG6**
é a folha em blocos sobre fundo preto: pinos sólidos
coloridos (5 e 6 bipartidos), número da cor sob cada pino
da paleta em uma fileira de 8, HUD e mensagens em fonte
mini 3×3, linha atual marcada em vermelho à esquerda (sem
números de linha, por espaço).

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py mastermind-sg6`) e ainda não foi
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

No título: **H** abre a ajuda, **M**/espaço/ENTER começam
pelo teclado e o **fogo** do joystick começa no modo
joystick. Quem abre pelo fogo joga de joystick (não
misture os dispositivos no meio da partida: o **Q** do
teclado é a mesma linha do "baixo" do joystick 1, e quem
começa escolhe o dispositivo).

Na rodada:

- **Teclado:** **1**–**6** põem a cor no palpite, **DEL**
  apaga o último pino, **ENTER** confirma; **P** pausa e
  retoma; **0** abandona e volta ao título.
- **Joystick:** direções movem o cursor sobre a paleta
  (6 cores, **DEL** e **OK**; grade 4×2, no SG6 uma
  fileira de 8); **fogo** escolhe a célula.
- No fim da rodada, **M**/espaço/ENTER (teclado) ou
  **fogo** (joystick) chamam o próximo código; **0**
  volta ao título.

## Construção e testes

Fonte único em `src/mastermind.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental da linha
do palpite, da paleta e do HUD). `./build.sh` recompila as
três versões nas duas fitas e confere BSS < `$4000`. Sem
soma de comparações booleanas no fonte (o sccz80
miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 10214 bytes / `$28E6`, CG6 BASIC
9967 / `$2AC4`; mono gaming 9974 / `$27F6`, mono BASIC
9727 / `$29D4`; SG6 gaming 10479 / `$29EF`, SG6 BASIC
10232 / `$2BCD`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH` — venv em
`~/workspace/projects/mc1000-rom-analise/.venv`), jogados
de verdade na matriz simulada: título, ajuda e volta,
início pelo teclado, confirmação incompleta recusada, DEL
apagando pino, quinto pino recusado, palpite com retorno
preto/branco conferido contra o código sorteado (e os
pontos), pausa com P ignorando pino e retomada, vitória
acertando o código com bônus e recorde, segunda rodada,
derrota em 10 tentativas com o código revelado, terceira
rodada, abandono com 0 e, em máquina fresca, joystick
(fogo começa, cursor nas quatro direções, fogo põe quatro
pinos, DEL e OK pelo fogo confirmando o palpite com
retorno conferido). **32/32 verificações em cada versão**
(CG6, mono RG6 e SG6). As prévias saem do framebuffer
desse teste e foram conferidas visualmente (título e jogo
das três versões).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/mastermind.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `mastermind.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$28E6`).
- `mastermind-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$2AC4`).
- `mastermind-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$27F6`).
- `mastermind-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$29D4`).
- `mastermind-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$29EF`).
- `mastermind-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$2BCD`).
- `mastermind*.map` — símbolos dos builds (o smoke lê as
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

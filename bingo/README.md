# Bingo — CCE MC-1000

**Pendência declarada:** a busca em descrições públicas
falhou nesta sessão e a edição do Bingo no Sinclair ZX81
**não pôde ser confirmada**; pelo precedente das
sequências 19/20, o título foi mantido com as regras
clássicas do bingo britânico de 90 bolas, e a edição
ZX81 deve ser confirmada antes de publicar. Recriação
100% original: cartelas, desenhos e sons criados para o
MC-1000; nenhuma ROM foi baixada e nenhum código ou arte
de original foi copiado.

Preparado por Marcelo Coelho Silva.

Sequência 21 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Bingo de **90 bolas**: cartela **3×9 com 15 números**
(5 por linha; colunas por dezena — 1–9, 10–19, …,
80–90, em ordem crescente na coluna). Você joga contra
**3 cartelas do computador**, com o progresso delas na
tela (marcados/15 e linhas). Cada partida custa **10
créditos** (começa com 100; abaixo de 10, a banca renova
para 100).

**M**/espaço (teclado) ou **fogo** (joystick) sorteia a
próxima bola, sem reposição. As cartelas do computador
marcam sozinhas, mas a sua não: se a bola estiver na sua
cartela, aperte **B** (ou empurre o joystick **para
cima**) para marcar antes do próximo sorteio — sortear
sem marcar **perde aquele número para sempre** (ele fica
riscado/vermelho na cartela).

Prêmios, nesta ordem: **primeira linha 30**, **duas
linhas 60**, **cartela cheia 150** (encerra a partida).
Empate na mesma bola paga aos dois; se o computador
fechar a cartela e você ainda puder fechar marcando a
mesma bola, a partida espera a sua marcação. Partidas
sem fim, com vitórias/derrotas e recorde de créditos da
sessão.

Acrescentados e declarados (adaptações desta conversão,
não regras confirmadas de uma edição específica):
adversários do computador, marcação manual com perda do
número, créditos e valores de prêmio, pausa e suporte a
joystick.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `bingo.wav/.cas`, `bingo-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `bingo-mono.wav/.cas`, `bingo-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `bingo-sg6.wav/.cas`, `bingo-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
fundo verde, cartela azul com números amarelos, marcado
em vermelho, número perdido riscado em vermelho e o
número a marcar em destaque amarelo. A **monocromática
RG6** é a fiel ao ZX81, preto sobre branco (marcado em
negativo, perdido riscado). A **SG6** é a cartela em
blocos sobre fundo preto, com HUD em fonte mini 3×3 e
números em dígitos estreitos 2×3 com a cor no número
(amarelo livre, verde marcado, vermelho perdido, azul a
marcar) — é a versão de leitura mais apertada das três.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py bingo-sg6`) e ainda não foi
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

Na partida:

- **Teclado:** **M**/espaço sorteia a bola; **B** marca o
  número na sua cartela; **ENTER** pausa e retoma; **0**
  abandona e volta ao título.
- **Joystick:** **fogo** sorteia; **cima** marca.
- No fim da partida, **M**/espaço/ENTER (teclado) ou
  **fogo** (joystick) chamam a próxima partida; **0**
  volta ao título.

## Construção e testes

Fonte único em `src/bingo.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas e confere BSS < `$4000`. Sem
soma de comparações booleanas no fonte (o sccz80
miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 13258 bytes / `$34CA`, CG6 BASIC
13011 / `$36A8`; mono gaming 13322 / `$350A`, mono BASIC
13075 / `$36E8`; SG6 gaming 12596 / `$3234`, SG6 BASIC
12349 / `$3412`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH` — venv em
`~/workspace/projects/mc1000-rom-analise/.venv`), jogados
de verdade na matriz simulada: título, ajuda e volta,
início pelo teclado cobrando 10 créditos, as 4 cartelas
conferidas (3×9, 15 números, 5 por linha, colunas por
dezena em ordem), B sem pendência recusado, pausa com
ENTER ignorando sorteio e retomada, **partida completa**
sorteando com M e marcando com B (com um número perdido
de propósito ao sortear sem marcar), bolas sem reposição,
cartela cheia do vencedor, créditos conferidos contra os
prêmios pagos, segunda partida, abandono com 0 e, em
máquina fresca, joystick (fogo começa e sorteia, cima
marca). **26/26 verificações em cada versão** (CG6, mono
RG6 e SG6). As prévias (título e jogo, por versão) saem
do framebuffer desse teste e foram conferidas
visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/bingo.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `bingo.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$34CA`).
- `bingo-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$36A8`).
- `bingo-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$350A`).
- `bingo-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$36E8`).
- `bingo-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$3234`).
- `bingo-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$3412`).
- `bingo*.map` — símbolos dos builds (o smoke lê as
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

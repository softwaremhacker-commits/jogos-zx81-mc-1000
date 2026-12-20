# Hangman — CCE MC-1000

**Substituto declarado:** o título pedido para esta vaga da
sequência 19 era **Zombies**, mas a edição e as regras do
Zombies no Sinclair ZX81 **não puderam ser confirmadas em
descrições públicas nesta sessão** (a ferramenta de busca
web falhou nas tentativas), e a instrução da sequência manda
não presumir pelo nome. Entrou então outro clássico do ZX81
ainda não convertido, o **Hangman** (jogo da forca, presente
no catálogo de software do ZX81 desde os primeiros pacotes
de jogos da máquina), com as regras universais do jogo:
uma palavra secreta é sorteada; o jogador chuta letras;
letra certa aparece em todas as posições; letra errada
desenha uma parte do enforcado; completar a palavra antes
de fechar o desenho vence a rodada, fechar o desenho perde
e a palavra é revelada. Recriação 100% original: lista de
palavras, desenhos e sons criados para o MC-1000; nenhuma
ROM foi baixada e nenhum código ou arte do original foi
copiado.

**Preparado por Marcelo Coelho Silva.**

Sequência 19 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

São **44 palavras em inglês** (5 a 10 letras) em 7
categorias mostradas na tela em português (ANIMAIS,
COMIDAS, ESPORTE, NATUREZA, OBJETOS, LUGARES, MÚSICA),
sorteadas sem repetir a da rodada anterior. O enforcado
tem **6 partes** (cabeça, tronco, braço esquerdo, braço
direito, perna esquerda, perna direita): 6 erros perdem a
rodada. Letra certa vale **+10 pontos por ocorrência**;
vencer a rodada dá bônus de **50 + 10 por erro que
sobrou**; letra repetida não pune. Há uma **dica** por
rodada (espaço no teclado, célula "?" no joystick) que
revela uma letra por **30 pontos**. As rodadas são sem
fim, com placar acumulado, contagem de vitórias/derrotas
e recorde da sessão. O alfabeto na tela marca cada letra
já chutada (certa ou errada).

Acrescentados e declarados (adaptações desta conversão,
não regras confirmadas de uma edição específica): palavras
em inglês com categoria em português sempre visível, 6
erros, valores de pontos e bônus, dica paga, rodadas sem
fim com recorde, pausa e suporte a joystick.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `hangman.wav/.cas`, `hangman-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `hangman-mono.wav/.cas`, `hangman-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `hangman-sg6.wav/.cas`, `hangman-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
verde, forca azul, enforcado amarelo, corda e erros em
vermelho, alfabeto azul com certas em amarelo e erradas
em vermelho. A **monocromática RG6** é a fiel ao ZX81,
preto sobre branco (certa em negativo, errada riscada).
A **SG6** é a forca em blocos sobre fundo preto, com HUD
em fonte mini 3×3 e alfabeto em grade 13×2 com a cor na
letra (azul livre, verde certa, vermelha errada), pois no
SG6 há uma só cor por célula de 2×3 elementos.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. O **EMU1000 não renderiza SG6**: a versão foi
testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py hangman-sg6`) e ainda não foi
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

- **Teclado:** digite a letra (**A**–**Z**) para chutar;
  **espaço** pede a dica; **ENTER** pausa e retoma;
  **0** abandona e volta ao título.
- **Joystick:** direções movem o cursor sobre o alfabeto
  (e a célula **?** da dica); **fogo** confirma a letra.
- No fim da rodada, **M**/espaço/ENTER (teclado) ou
  **fogo** (joystick) chamam a próxima palavra; **0**
  volta ao título.

## Construção e testes

Fonte único em `src/hangman.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o reg7
reescrito a cada varredura, desenho incremental da parte
do enforcado, da célula do alfabeto, da palavra e do HUD).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 10637 bytes / `$2A8D`, CG6 BASIC
10390 / `$2C6B`; mono gaming 10708 / `$2AD4`, mono BASIC
10461 / `$2CB2`; SG6 gaming 10361 / `$2979`, SG6 BASIC
10114 / `$2B57`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, início pelo
teclado, letra certa revelando todas as ocorrências e
pontuando, letra errada contando erro, repetida sem
punição, dica revelando letra e custando 30 (e segunda
dica recusada), pausa com ENTER ignorando chute e
retomada, vitória completando a palavra com bônus e
recorde, segunda rodada com palavra diferente, derrota
com 6 erros, terceira rodada, abandono com 0 e, em
máquina fresca, joystick (fogo começa, cursor nas quatro
direções e fogo confirma a letra). **27/27 verificações
em cada versão** (CG6, mono RG6 e SG6). As prévias saem
do framebuffer desse teste e foram conferidas
visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/hangman.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `hangman.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$2A8D`).
- `hangman-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$2C6B`).
- `hangman-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$2AD4`).
- `hangman-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$2CB2`).
- `hangman-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$2979`).
- `hangman-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$2B57`).
- `hangman*.map` — símbolos dos builds (o smoke lê as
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

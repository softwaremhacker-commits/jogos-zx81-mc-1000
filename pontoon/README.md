# Pontoon — CCE MC-1000

Conversão homebrew em implementação original do **Pontoon**
(o vinte-e-um britânico) para o CCE MC-1000, sequência 19 do
conjunto ZX 81 - MC 1000. Não publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> estava indisponível na sessão desta conversão (três falhas
> seguidas do serviço de busca), então a edição ZX81 do
> Pontoon e as regras exatas dela **não foram confirmadas** —
> nada foi presumido pelo nome. O que está implementado são
> as regras clássicas britânicas do pontoon (abaixo), em
> código, desenhos e sons 100% originais; nenhuma ROM foi
> baixada e nenhum código ou arte de qualquer original foi
> copiado. Antes de publicar, confirmar a edição ZX81 e, se
> as regras dela diferirem, ajustar ou trocar o título.

## O jogo

Um jogador contra a banca. **Saldo inicial 100, meta 500**;
apostas de **5/10/25/50** por mão. Duas cartas para cada
lado, uma da banca oculta. Na sua vez:

- **Twist** — compra uma carta.
- **Stick** — para com o total atual.
- **Buy** — aumenta a aposta no valor inicial e compra uma
  carta (pode repetir enquanto houver saldo e menos de
  5 cartas).
- **Split** — divide um par de mesmo valor em duas mãos,
  com aposta igual na segunda; pontoon depois do split
  vale 21 comum.

Regras de pagamento:

- **Pontoon natural** (ás + carta de 10 nas duas primeiras)
  e **five-card trick** (5 cartas somando até 21) pagam o
  **dobro do lucro**.
- **Estouro** (mais de 21) perde a aposta.
- A banca revela a carta oculta e **compra enquanto tiver
  menos de 15** (parando também num five-card trick dela).
- **Pontoon da banca cobra o dobro** de todas as mãos (o
  extra é limitado ao saldo); five-card da banca vence mão
  comum e **todos os empates são da banca**.

A sessão termina ao bater a meta de 500, ficar sem saldo
para a aposta mínima ou encerrar com **Q** (na aposta ou no
resultado).

Adaptações declaradas: buy sempre no valor da aposta
inicial (sem valor livre), split de qualquer par de mesmo
valor (incl. 10/J/Q/K entre si) jogado normalmente também
com ases, baralho de 52 embaralhado a cada mão, e meta de
500/encerramento com Q como moldura da sessão.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `pontoon.wav/.cas`, `pontoon-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `pontoon-sg6.wav/.cas`, `pontoon-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `pontoon-mono.wav/.cas`, `pontoon-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — feltro
verde, cartas amarelas, naipes vermelhos (copas/ouros) e
azuis (espadas/paus). A **monocromática RG6** é a fiel ao
ZX81, preto sobre branco. A **SG6** é a leitura em blocos
sobre fundo preto, com HUD e rótulos em fonte mini 3×3 de
blocos e cartas em bloco com o valor em letra de bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py pontoon-sg6`) e ainda não foi conferida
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

Quem começa escolhe o modo: **M/espaço** = teclado,
**fogo** = joystick (não misture no meio do jogo). No
título, **H** abre a ajuda.

- Teclado: **O/P** muda a aposta, **ENTER** dá as cartas e
  avança para a próxima mão, **T** compra (twist), **S**
  para (stick), **B** aumenta e compra (buy), **D** divide
  o par (split), **Q** encerra a sessão.
- Joystick 1: esquerda/direita muda a aposta e passeia pelo
  cursor de ação (compra/para/aumenta/divide, sublinhado na
  tela), **fogo** confirma a aposta, executa a ação do
  cursor e avança para a próxima mão.

## Construção e testes

Fonte único em `src/pontoon.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 com o registrador
7 reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas (WAV+CAS com `-Cz--fast`) e
confere o limite duro de 16 KB. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 12910 bytes / `$336E`, CG6 BASIC
12663 / `$354C`; mono gaming 12900 / `$3364`, mono BASIC
12653 / `$3542`; SG6 gaming 11346 / `$2D52`, SG6 BASIC
11099 / `$2F30`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado, aposta O/P e oito mãos
jogadas de verdade na matriz simulada — com o baralho
arranjado pelo harness antes de confirmar cada aposta —
cobrindo **pontoon natural pagando o dobro, estouro no
twist, banca comprando até 15+, five-card trick pagando o
dobro, split + buy, pontoon da banca cobrando o dobro,
empate da banca e split sem par recusado**, com saldo
conferido mão a mão (100 → 110) e fim de sessão com Q;
volta ao título e, em máquina fresca, início por fogo
(joystick) com aposta, cursor de ação e twist/stick pelo
fogo. **36/36 verificações em cada versão** (CG6, SG6 e
mono RG6). Previews de título e de jogo (mão dividida) das
três versões gerados pelo harness e conferidos visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.

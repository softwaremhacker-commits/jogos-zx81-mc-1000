# Derby Day — CCE MC-1000

Conversão homebrew em implementação original do **Derby Day**
(corrida de cavalos com apostas) para o CCE MC-1000, sequência 20
do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> estava indisponível na sessão desta conversão (falha do serviço
> de busca, como na sequência 19), então a edição ZX81 do
> Derby Day e as regras exatas dela **não foram confirmadas** —
> nada foi presumido pelo nome além do gênero (corrida de cavalos
> com apostas), e nenhum substituto pôde ser confirmado pelo
> mesmo motivo. O que está implementado é o jogo clássico de
> apostas em corrida descrito abaixo, em código, desenhos e sons
> 100% originais; nenhuma ROM foi baixada e nenhum código ou arte
> de qualquer original foi copiado. Antes de publicar, confirmar
> a edição ZX81 e, se as regras dela diferirem, ajustar ou trocar
> o título.

## O jogo

Um jogador apostando nas corridas. **Saldo inicial 100, meta
500**; apostas de **5/10/25/50** por corrida. Seis cavalos
(Trovão, Brisa, Flecha, Cometa, Ouro e Raio); a cada corrida a
**forma** de cada um (1 a 6, permutada) define a **cotação** —
favorito **2/1**, depois 3/1, 4/1, 6/1, 8/1 e azarão **12/1** —
e pesa no avanço durante a corrida animada em seis raias, até os
seis cruzarem a chegada.

Dois tipos de aposta:

- **Vencedor** — paga a cotação cheia (aposta de 10 a 4/1 rende
  40 de lucro, 50 com a aposta de volta).
- **Colocado** — o cavalo chegando em 1º ou 2º paga **metade da
  cotação** (arredondada para baixo; 10 a 6/1 em 2º rende 30).

Cavalo fora da posição apostada perde a aposta. O resultado
mostra a ordem completa de chegada, com o seu cavalo marcado.
A sessão termina ao bater a meta de 500, ficar sem saldo para a
aposta mínima ou encerrar com **Q** (na aposta ou no resultado).
**Espaço** (ou fogo) pausa e retoma a corrida.

Adaptações declaradas: seis cavalos com nomes e forma permutada
a cada corrida, cotações fixas por forma (2/1 a 12/1), colocado
pagando metade da cotação, meta de 500/encerramento com Q como
moldura da sessão e pausa durante a corrida.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `derby-day.wav/.cas`, `derby-day-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `derby-day-sg6.wav/.cas`, `derby-day-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `derby-day-mono.wav/.cas`, `derby-day-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — pista verde,
raias azuis, cavalos vermelhos/amarelos/azuis com jóquei e
chegada xadrez. A **monocromática RG6** é a fiel ao ZX81, preto
sobre branco. A **SG6** é a leitura em blocos sobre fundo preto,
com HUD e rótulos em fonte mini 3×3 de blocos e cavalos em bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py derby-day-sg6`) e ainda não foi conferida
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

- Teclado: **1–6** escolhe o cavalo, **O/P** muda a aposta,
  **V** aposta em vencedor, **C** em colocado, **ENTER** dá a
  largada e avança para a próxima corrida, **espaço** pausa a
  corrida, **Q** encerra a sessão.
- Joystick 1: esquerda/direita troca o campo (cavalo / aposta /
  tipo), cima/baixo muda o valor do campo, **fogo** dá a
  largada, pausa/retoma a corrida e avança para a próxima.

## Construção e testes

Fonte único em `src/derby-day.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 com o registrador
7 reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas (WAV+CAS com `-Cz--fast`) e
confere o limite duro de 16 KB. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 11755 bytes / `$2EEB`, CG6 BASIC
11508 / `$30C9`; mono gaming 11779 / `$2F03`, mono BASIC
11532 / `$30E1`; SG6 gaming 11117 / `$2C6D`, SG6 BASIC
10870 / `$2E4B`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado, cotações da corrida
conferidas (2/3/4/6/8/12), aposta O/P, escolha de cavalo e
tipo vencedor/colocado, e **três corridas completas** jogadas
de verdade na matriz simulada — com as posições arranjadas
pelo harness logo após a largada — cobrindo **vencedor a 4/1
pagando a cotação cheia, colocado a 6/1 em 2º pagando metade
e derrota perdendo a aposta**, com pausa/retomada no meio da
primeira corrida e saldo conferido corrida a corrida
(100 → 145) e fim de sessão com Q; volta ao título e, em
máquina fresca, início por fogo (joystick) com campo
cavalo/aposta/tipo e corrida completa pelo fogo. **39/39
verificações em cada versão** (CG6, SG6 e mono RG6). Previews
de título e de corrida (pausada) das três versões gerados
pelo harness e conferidos visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.

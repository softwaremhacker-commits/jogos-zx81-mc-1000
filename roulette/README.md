# Roulette — CCE MC-1000

Conversão homebrew em implementação original do **Roulette**
(roleta) para o CCE MC-1000, sequência 21 do conjunto
ZX 81 - MC 1000. Não publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> falhou na sessão desta conversão (falha do serviço de busca,
> como nas sequências 19 e 20), então a edição ZX81 do
> Roulette e as regras exatas dela **não foram confirmadas** —
> nada foi presumido pelo nome além do gênero (roleta), e
> nenhum substituto pôde ser confirmado pelo mesmo motivo. O
> que está implementado é a roleta europeia clássica descrita
> abaixo, em código, desenhos e sons 100% originais; nenhuma
> ROM foi baixada e nenhum código ou arte de qualquer
> original foi copiado. Antes de publicar, confirmar a edição
> ZX81 e, se as regras dela diferirem, ajustar ou trocar o
> título.

## O jogo

Um jogador na mesa da roleta europeia de **zero único**:
roda com as 37 casas (0 a 36) na **ordem europeia clássica**,
mesa de apostas com o zero à esquerda e os números 1–36 em
12 colunas, e a bola girando e desacelerando até parar numa
casa. **Saldo inicial 100, meta 500**; apostas de
**5/10/25/50** por giro, uma aposta por giro. As casas
cobertas pela aposta atual ficam marcadas na mesa.

Tipos de aposta (pagamento é o lucro; a aposta volta junto):

- **Número cheio** (0–36) — paga **35/1**.
- **Vermelho / Preto** — paga **1/1**.
- **Par / Ímpar** — paga **1/1**.
- **Baixo (1–18) / Alto (19–36)** — paga **1/1**.
- **Dúzias** (1–12, 13–24, 25–36) — paga **2/1**.

O **zero perde todas as apostas externas** (cor, par/ímpar,
baixo/alto e dúzias); só ganha quem apostou no número 0. O
resultado mostra o número e a cor que saíram e o pagamento.
A sessão termina ao bater a meta de 500, ficar sem saldo
para a aposta mínima ou encerrar com **Q** (na aposta ou no
resultado). **Espaço** (ou fogo) pausa e retoma o giro.

Adaptações declaradas: roda europeia de zero único com a
ordem clássica das casas, uma aposta por giro (sem apostas
combinadas de mesa, como rua/canto/coluna), zero sem regra
de *la partage/en prison*, meta de 500/encerramento com Q
como moldura da sessão e pausa durante o giro.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `roulette.wav/.cas`, `roulette-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `roulette-sg6.wav/.cas`, `roulette-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `roulette-mono.wav/.cas`, `roulette-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — feltro
verde, casas vermelhas e azuis (o **azul faz as casas
pretas**, que a paleta de 4 cores não tem), zero amarelo e
bola amarela na roda. A **monocromática RG6** é a fiel ao
ZX81, preto sobre branco: casa cheia é vermelha, vazada é
preta. A **SG6** é a leitura em blocos sobre fundo preto,
com HUD em fonte mini 3×3 de blocos, mesa e roda em bloco
(zero verde, vermelho e azul=preto).

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py roulette-sg6`) e ainda não foi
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

Quem começa escolhe o modo: **M/espaço** = teclado,
**fogo** = joystick (não misture no meio do jogo). No
título, **H** abre a ajuda.

- Teclado: **Z/X** troca o tipo de aposta, **0–9** digita o
  número do número cheio, **O/P** muda o valor, **ENTER**
  gira a roda e avança para a próxima aposta, **espaço**
  pausa o giro, **Q** encerra a sessão.
- Joystick 1: esquerda/direita troca o campo (tipo / número
  / valor), cima/baixo muda o valor do campo, **fogo** gira
  a roda, pausa/retoma o giro e avança para a próxima.

## Construção e testes

Fonte único em `src/roulette.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz lida direto pelo AY-3-8910 com o registrador
7 reescrito a cada varredura). `./build.sh` recompila as
três versões nas duas fitas (WAV+CAS com `-Cz--fast`) e
confere o limite duro de 16 KB. Sem soma de comparações
booleanas no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 10887 bytes / `$2B87`, CG6 BASIC
10640 / `$2D65`; mono gaming 11094 / `$2C56`, mono BASIC
10847 / `$2E34`; SG6 gaming 10210 / `$28E2`, SG6 BASIC
9963 / `$2AC0`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado, aposta O/P, tipo Z/X e
número digitado (17), e **cinco giros completos** jogados de
verdade na matriz simulada — com a casa final arranjada pelo
harness logo após a largada — cobrindo **número cheio a
35/1, vermelho a 1/1, preto perdendo para o vermelho, par
perdendo para o zero e dúzia a 2/1**, com pausa/retomada no
primeiro giro e saldo conferido giro a giro (100 → 445) e
fim de sessão com Q; volta ao título e, em máquina fresca,
início por fogo (joystick) com campo tipo/número/valor e
giro completo pelo fogo. **44/44 verificações em cada
versão** (CG6, SG6 e mono RG6). Previews de título e de giro
(pausado) das três versões gerados pelo harness e
conferidos visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.

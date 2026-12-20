# Fruit Machine — CCE MC-1000

Conversão homebrew em implementação original do **Fruit
Machine** (caça-níqueis clássico de três rolos) para o
CCE MC-1000, sequência 21 do conjunto ZX 81 - MC 1000.
Não publicado no GitHub.

**Preparado por Marcelo Coelho Silva.**

> **Ressalva de confirmação:** a busca em descrições públicas
> falhou na sessão desta conversão (falha do serviço de busca,
> como nas sequências 19 e 20), então a edição ZX81 do Fruit
> Machine e as regras exatas dela **não foram confirmadas** —
> nada foi presumido pelo nome além do gênero (caça-níqueis
> britânico de três rolos com hold/nudge), e nenhum substituto
> pôde ser confirmado pelo mesmo motivo. O que está
> implementado é o jogo clássico descrito abaixo, em código,
> desenhos e sons 100% originais; nenhuma ROM foi baixada e
> nenhum código ou arte de qualquer original foi copiado.
> Antes de publicar, confirmar a edição ZX81 e, se as regras
> dela diferirem, ajustar ou trocar o título.

## O jogo

Um jogador no caça-níqueis. **Saldo inicial 100, meta 500**;
apostas de **5/10/25/50** por giro. Três rolos, cada um com
tira de 16 símbolos — **cereja** ×4, **limão, laranja e
ameixa** ×3, **sino, BAR e sete** ×1, em ordens diferentes
por rolo. Os rolos giram e param em sequência; acima e abaixo
de cada janela aparece o símbolo vizinho na tira (o de baixo
é o que um nudge traz).

Prêmios (múltiplo da aposta, total devolvido):

- **Trinca** — cereja **8×**, limão **12×**, laranja **15×**,
  ameixa **20×**, sino **40×**, BAR **75×**, sete **150×**
  (jackpot).
- **Par** (exatamente dois iguais) — **devolve a aposta**.
- Três diferentes perdem a aposta.

Recursos clássicos da máquina britânica, sorteados a cada
giro:

- **HOLD** (30% dos giros) — depois do resultado, segure os
  rolos que quiser com **1–3**; eles ficam parados no giro
  seguinte (que é pago normalmente) e o hold se consome nele.
- **NUDGE** (20% dos giros, 1 a 3 empurrões) — antes da
  coleta, empurre um rolo um símbolo adiante com **1–3**,
  quantas vezes tiver empurrões; **ENTER** coleta antes de
  gastar todos. O prêmio é calculado depois dos nudges.

A sessão termina ao bater a meta de 500, ficar sem saldo para
a aposta mínima ou encerrar com **Q** (pronto ou resultado).

Adaptações declaradas: saldo/meta e apostas na moldura das
sequências anteriores, tiras de 16 símbolos com as frequências
acima, tabela de prêmios 8×–150× com par devolvendo a aposta,
hold em 30% e nudge em 20% dos giros (1–3 empurrões) e
vizinhos da tira visíveis acima/abaixo da janela.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `fruit-machine.wav/.cas`, `fruit-machine-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `fruit-machine-sg6.wav/.cas`, `fruit-machine-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `fruit-machine-mono.wav/.cas`, `fruit-machine-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
verde, janelas azuis, cerejas vermelhas, limão e sino
amarelos, ameixa verde. A **monocromática RG6** é a fiel ao
ZX81, preto sobre branco. A **SG6** é a leitura em blocos
sobre fundo preto, com janelas só com borda (a cor da célula
semigráfica faria o símbolo vazar numa janela cheia), HUD e
códigos dos símbolos (CER/LIM/LAR/AME/SIN/BAR/7) em fonte
mini 3×3 de blocos.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. Cada célula de
caractere do SG6 (2×3 blocos) tem uma cor só, então objetos
vizinhos podem herdar a cor um do outro nas células
compartilhadas. O **EMU1000 não renderiza SG6**: a versão
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py fruit-machine-sg6`) e ainda não foi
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

- Teclado: **O/P** muda a aposta, **ENTER** gira e avança
  para o próximo giro, **1–3** segura/libera o rolo no HOLD
  ou empurra o rolo no NUDGE, **ENTER** coleta no nudge,
  **Q** encerra a sessão.
- Joystick 1: esquerda/direita seleciona o rolo, cima/baixo
  muda a aposta (pronto), segura/libera o rolo selecionado
  (resultado com HOLD) ou empurra/coleta (nudge: cima
  empurra, baixo coleta), **fogo** gira, empurra no nudge e
  avança para o próximo giro.

## Construção e testes

Fonte único em `src/fruit-machine.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910 com o
registrador 7 reescrito a cada varredura). `./build.sh`
recompila as três versões nas duas fitas (WAV+CAS com
`-Cz--fast`) e confere o limite duro de 16 KB. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila esse
padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 12023 bytes / `$2FF7`, CG6 BASIC
11776 / `$31D5`; mono gaming 12050 / `$3012`, mono BASIC
11803 / `$31F0`; SG6 gaming 11055 / `$2C2F`, SG6 BASIC
10808 / `$2E0D`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80`, disponível no venv em
`~/workspace/projects/mc1000-rom-analise/.venv`): título,
ajuda e volta, início por teclado, aposta O/P e **sessão
completa** jogada de verdade na matriz simulada — com as
posições-alvo dos rolos e o recurso (hold/nudge) arranjados
pelo harness logo após o início de cada giro — cobrindo
**trinca de cerejas pagando 8× com oferta de HOLD, hold
segurado no giro seguinte, NUDGE empurrando o rolo do meio
para fechar a trinca com coleta antecipada, par devolvendo
a aposta e derrota perdendo a aposta**, com saldo conferido
giro a giro (100 → 215) e fim de sessão com Q; volta ao
título e, em máquina fresca, início por fogo (joystick) com
aposta, seleção de rolo, trinca de sinos pagando 40×, hold
pelo joystick e giro segurado repetindo o sino e batendo a
meta (saldo 880), encerrando a sessão. **42/42 verificações
em cada versão** (CG6, SG6 e mono RG6). Previews de título
e da tela de nudge das três versões gerados pelo harness e
conferidos visualmente.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair errado,
uma foto da tela ajuda a diagnosticar.

# Detective — ZX81 → CCE MC-1000

![preview](preview.png)

## Troca declarada: Wink Murder → Detective

O cogitado **Wink Murder** não tem edição ZX81/TS1000
confirmada: é o jogo de festa presencial em que um
assassino secreto elimina os participantes piscando para
eles e um detetive tem três palpites para identificá-lo.
As buscas (NVG/WOS, Sinclair Library, Timex/Sinclair
Computers e zx81stuff) só localizaram as regras do jogo
de salão, sem versão de computador da época. O slug
também não constava do catálogo nem do repositório do
conjunto.

Substituto temático: **Detective**, listagem para o ZX81
de 1K publicada na revista *Sinclair Programs* de
novembro/dezembro de 1982 (p. 11), de Colin Cushings.
Slug `detective` conferido livre no catálogo, no `repo/`
e nas pastas da sequência 137 antes de fixar o substituto
e de novo antes de escrever. A pasta reservada
`wink-murder/` foi renomeada para `detective/`.

Recriação original em C (z88dk, alvo `+mc1000`) a partir
das regras públicas descritas na revista, com textos
pt-BR próprios: sem ROM, código, arte ou perguntas
copiados.

## O jogo e as adaptações

Você é o detetive. Oito suspeitos estavam, na hora do
crime, cada um numa cidade (A ou B), ao norte ou ao sul
dela e a leste ou a oeste dela. A posição do assassino é
dada no topo da tela (ex.: `A NORTE LESTE` = cidade A,
norte, leste). Você tem 12 perguntas: escolha um suspeito
e pergunte a cidade (1), o norte/sul (2) ou o
leste/oeste (3). Comparando as respostas com o local do
crime, elimine quem não bate e acuse o culpado — antes
da hora com a tecla **9** (ou pela linha ACUSAR), ou
obrigatoriamente ao fim das 12 perguntas.

Adaptações declaradas:

- Nomes fixos (Ana, Beto, Cid, Dora, Enzo, Fabi, Guto,
  Hugo); no original o jogador digitava os oito nomes
  antes de rodar o programa.
- As posições dos suspeitos são todas distintas, para a
  dedução fechar sem ambiguidade (no original eram
  sorteadas sem essa garantia).
- Cursor de seleção além dos dígitos do original, marca
  `X` automática em quem já está provado inocente e
  traços desconhecidos como `-`.
- Casos em sequência com pontos: acertar vale
  100 + 10 por pergunta que sobrar; errar não pontua.
- Opções no título: **A** perguntas (8/12/16, padrão 12,
  como no original) e **B** suspeitos (6/8, padrão 8).

## Controles

- Título: **A** perguntas, **B** suspeitos, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **A**/**Z** move o cursor, **M**/ENTER confirma
  o suspeito e depois a pergunta (**O**/**P** troca a
  pergunta); dígitos **1**–**8** escolhem o suspeito,
  **1**–**3** fazem a pergunta e **9** acusa antes da
  hora, como no original. **T** pausa (ENTER volta, **T**
  de novo sai para o título), **R** gera outro caso.
  **Q** é o baixo do joystick 1 e fica inerte no teclado.
- Joystick 1: cima/baixo move o cursor, esquerda/direita
  troca a pergunta, fogo confirma (sem pausa nem
  recomeço no joystick).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `detective` | `detective-basic` |
| RG6 fiel monocromática (preto sobre branco) | `detective-mono` | `detective-mono-basic` |
| SG6 em blocos (placar em blocos) | `detective-sg6` | `detective-sg6-basic` |

Na SG6 a tela toda é de blocos semigráficos: no MC-1000 o
SG4/SG6 é global pela porta `$80`, sem mistura de texto e
blocos célula a célula, então o placar também é desenhado
em blocos. O EMU1000 não renderiza SG6 e não há teste em
hardware real dessa versão.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte
e rebobine a fita, digite `TLOAD` e aperte Play. Se não
carregar, use a fita `-basic` correspondente: monte,
`LOAD`, Play, e depois `RUN` (rebobine antes de tentar de
novo).

## Build

`./build.sh` recompila as três variantes (CG6, `-DMONO`,
`-DSG6`), cada uma gaming e BASIC, com o z88dk local do
projeto do Freeway (alvo `+mc1000`), e confere
`BSS_END < $4000` (16 KB) nos seis builds:

- `detective.bin` — BSS_END `$26A8`
- `detective-basic.bin` — BSS_END `$2886`
- `detective-mono.bin` — BSS_END `$26CF`
- `detective-mono-basic.bin` — BSS_END `$28AD`
- `detective-sg6.bin` — BSS_END `$2850`
- `detective-sg6-basic.bin` — BSS_END `$2A2E`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado,
cursor com A/Z, escolher suspeito e pergunta por dígito
e por O/P, revelar os três traços, acusar certo (190
pontos com 9 perguntas sobrando) e errado, próximo caso,
pausa, recomeço e joystick (cursor com baixo/cima,
pergunta com direita e fogo), com conferência do modo de
vídeo, do BSS e do registrador 7 do AY. Resultado:
**37/37 verificações em cada versão** (CG6, RG6 e SG6), e
os 6 previews PNG (`preview*.png`, `preview-title*.png`)
foram conferidos visualmente — a RG6 é preta sobre
branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.

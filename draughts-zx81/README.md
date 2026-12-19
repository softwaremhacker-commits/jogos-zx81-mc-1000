# Draughts (Damas) — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Draughts/Checkers** para Sinclair
ZX81 16K (listagem em *49 Explosive Games for the ZX81*,
Tim Hartnell, 1981, adaptada de programa de G. D. Charlton:
tabuleiro 8×8, jogador contra o computador, lance por
coordenadas e nova chance de mover após captura). Nenhuma
ROM foi baixada e nenhum código, desenho ou som do original
foi copiado; desenhos, sons e o adversário foram criados
para o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 15 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Damas inglesas 8×8, como no original: **12 peças por lado**
nas casas escuras, você é as vermelhas (embaixo) e move
primeiro.

- Homem anda e **captura só para a frente**, na diagonal.
- **Captura obrigatória** — se alguma peça pode saltar, só
  saltos valem (a escolha entre capturas é livre, sem regra
  da maioria). Peça sem captura nem pode ser pega.
- **Saltos múltiplos** na mesma vez são obrigatórios: a
  peça que saltou continua se puder saltar de novo.
- Chegando à última fileira, o homem vira **dama** e o
  lance termina ali, mesmo vindo de captura. A dama anda e
  captura **uma casa** em qualquer diagonal (sem dama
  voadora das damas brasileiras/internacionais).
- Vence quem **captura todas** as peças do adversário ou o
  deixa **sem lance legal**.

Modos (teclas **1–3** no título): **1** contra o computador,
**2** dois jogadores no mesmo aparelho e **3** demonstração
CPU × CPU. Nível do computador com **D**: 1 fácil (busca de
2 lances e às vezes joga um lance legal qualquer), 2 normal
(3 lances) e 3 forte (4 lances; pode pensar alguns
segundos). O adversário é um minimax com poda alfa-beta
(material, avanço e centro), escrito para esta conversão.

Adaptações declaradas: cursor com destinos legais marcados
no lugar de digitar coordenadas como no original; modos de
2 jogadores e demonstração acrescentados; empate
simplificado — 80 meios-lances só de damas sem captura, ou
200 lances, encerram em empate (sem a regra de repetição
nem a contagem oficial completa).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `draughts.wav/.cas`, `draughts-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `draughts-sg6.wav/.cas`, `draughts-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `draughts-mono.wav/.cas`, `draughts-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — fundo
azul, casas amarelas e verdes, suas peças vermelhas e as do
computador azuis, cursor vermelho e destinos marcados. A
**monocromática RG6** é a fiel ao ZX81, preto sobre branco,
suas peças brancas de contorno preto e as do computador
pretas. A **SG6** é a leitura em blocos sobre fundo preto:
casa de 4×6 blocos alinhada às células do semigráfico (a
cor é por célula de 2×3, então sob a peça o fundo é preto),
placar e vez em fonte mini nos painéis laterais e dama com
buraco no centro.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py draughts-sg6`) e ainda
não foi conferida no MAME4droid nem em hardware real.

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

Quem começa escolhe o modo de entrada: **M/espaço** =
teclado, **fogo** = joystick (não misture no meio do jogo).
No título, **1–3** escolhem o modo de jogo, **D** o nível e
**H** abre a ajuda.

- Teclado: **O/P** move o cursor para esquerda/direita,
  **Q/A** para cima/baixo, **ENTER** (ou M/espaço) pega a
  peça da casa e solta no destino; ENTER na própria peça
  desiste da seleção. **T** abandona e volta ao título.
- Joystick 1: direções movem o cursor e **fogo** pega/solta.

Os destinos legais da peça pega ficam marcados no
tabuleiro; destino ilegal é recusado com som de erro, sem
perder a vez.

## Construção e testes

Fonte único em `src/draughts.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910). O cursor
redesenha só as casas afetadas (a tela toda levava mais de
um segundo). `./build.sh` recompila as três versões nas
duas fitas. Sem soma de comparações booleanas no fonte (o
sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15474 bytes / `$3D72`, CG6 BASIC
15227 / `$3F50`; mono gaming 15502 / `$3D8E`, mono BASIC
15255 / `$3F6C`; SG6 gaming 14243 / `$38A3`, SG6 BASIC
13996 / `$3A81`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, ajuda e volta, nível fácil,
início contra a CPU, destino ilegal recusado, lance legal e
resposta da CPU; posições montadas na memória para salto
duplo obrigatório, promoção encerrando o lance, captura
obrigatória barrando peça sem captura e dama capturando
para trás; **partida completa em demonstração** (CPU × CPU
no nível fácil) até o fim, com vencedor, peças restantes e
capturas conferidos por um motor de regras em Python; em
máquina fresca, início por fogo (joystick) com cursor,
seleção, lance e resposta da CPU no nível normal.
**30/30 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

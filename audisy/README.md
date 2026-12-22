# AUDISY — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 443 da frente ZX 81 - MC 1000.
Digitalizar o som: sorteados o início do
campo, o F ou a taxa de gravação, o jogador
escolhe entre quatro cartões quantos bytes
o campo tem, qual USR digitaliza ou quantos
segundos de som cabem, antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Champions Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada
desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **AUDISY**, de **Ron LeMon**, type-in
  ZX81/TS1000 na revista **SYNC**, vol. 3,
  nº 6, novembro/dezembro de **1983**,
  página **14** (sumário da edição: “14
  AUDISY LeMon”; catalogado no
  Timex/Sinclair Computers como ZX81,
  TS 1000, type-in program);
- a descrição pública diz: rotina em código
  de máquina de **65 bytes** que digitaliza e
  guarda os dados de uma frase sonora num
  ZX/TS com **16K** de RAM, para sintetizar
  depois ou estudar o campo de dados; o
  RAMTOP baixa para **18000**, abrindo campo
  de **14000 bytes** até **32000**; digitaliza
  com **USR(F−66)** e sintetiza com
  **USR(F−36)**, entrando pelo EAR e saindo
  pelo MIC — não é programa só de Spectrum
  nem de ZX80.

Anti-duplicado: slug `audisy`, título e fonte
revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen — livres (SYNC v3n6 p. 14 sem uso
anterior; Kitchen Sync, pp. 11–12, e Staff:
Teacher and Tester, pp. 38–41, da mesma
edição são outros títulos já convertidos;
The ZX Stock Exchange, cogitado e descartado
nesta busca, já estava convertido). A pasta
reservada `cogitado-champions-apprentice-rat/`
foi renomeada para `audisy/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada sorteia um dos **3 tipos** de
  pergunta: bytes do campo (32000 menos o
  início sorteado de 17000 a 18000), USR que
  digitaliza (F−66, com F de 16500 a 16519) ou
  segundos de som que cabem no campo de
  14000 bytes à taxa sorteada (1400 a
  7000 bytes/s). A tela mostra os dados da
  rotina e do campo.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com valores embaralhados e
  distratores vizinhos pelo passo do tipo
  (500, 10 ou 1); **M** (ou fogo) confirma.
  Erro ou tempo esgotado custa uma vida e
  mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de segundos e de bytes
  do campo. **Cota:** 6 acertos (padrão) ou 10.
  São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O programa original é um utilitário: rotina
  de 65 bytes que digitaliza som pelo EAR,
  guarda no campo de 14000 bytes e sintetiza
  pelo MIC. Virou partida solo curta: quiz de
  4 cartões sobre o campo, o USR e a duração,
  com níveis, tempo, vidas, cota, pontos e
  bônus do padrão da frente. Do original vêm
  os 65 bytes, os 16K, o RAMTOP em 18000, o
  campo de 14000 bytes até 32000 e os USR
  F−66/F−36; o início do campo, o F e a taxa
  variam por sorteio para a conta mudar.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/audisy.c`)
gera três versões, cada uma com fita
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `audisy.wav` / `.cas` | `audisy-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `audisy-mono.wav` / `.cas` | `audisy-mono-basic.wav` / `.cas` |
| SG6 em blocos | `audisy-sg6.wav` / `.cas` | `audisy-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `audisy` | `$3177` |
| `audisy-basic` | `$3355` |
| `audisy-mono` | `$319A` |
| `audisy-mono-basic` | `$3378` |
| `audisy-sg6` | `$331B` |
| `audisy-sg6-basic` | `$34F9` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê o tipo da pergunta e o valor
  sorteado, recalcula o valor certo
  (32000−início, F−66 ou 14000/taxa), confere
  distratores distintos e positivos, move o
  cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e
  um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

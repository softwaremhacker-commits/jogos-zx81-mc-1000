# Spelling — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 137 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O cogitado era **Charades** (mímica): nenhuma
edição ZX81/TS1000 se confirmou nas buscas
(NVG/WOS, Sinclair Library, Timex/Sinclair
Computers, zx81stuff) — é a brincadeira
tradicional de festa. Entrou no lugar um
clássico ZX81 confirmado ainda não convertido:
**"Spelling"**, da Sinclair Research, na
**Cassette 2 — Junior Education (7–11 anos)**,
ZX81 com 16K, 1981: até 500 palavras em cinco
níveis de dificuldade, com as palavras
trocáveis pelo usuário (registro no Centre for
Computing History e anúncio na *Your Computer*
de 1981). A lista do Timex/Sinclair Computers
também registra um "Spelling" de ortografia de
memória (a palavra aparece, some e o jogador a
digita de volta). Título e slug `spelling`
conferidos com `grep -i` contra o
`CATALOGO-ZX81.md`, contra o `repo/` e contra
as pastas da sequência 137 (antes de fixar e de
novo antes de escrever): ausentes dos três; a
pasta reservada `charades/` foi renomeada para
`spelling/`. Recriação original a partir das
descrições públicas, sem ROM, código, arte ou
listas de palavras copiados. Adaptações
declaradas: palavras próprias em pt-BR sem
acentos (16 por nível, 80 no total em vez das
500), 5 níveis de 4 a 8 letras, a palavra
aparece por alguns segundos e some para ser
digitada de memória, 10 palavras por partida,
tempo de resposta por nível, olhar de novo por
1 segundo custando 10 pontos (uma vez por
palavra, opcional), 3 erros ou o fim do tempo
revelam a palavra, acerto vale 10× o número de
letras mais os segundos restantes e erro custa
5 pontos. Textos em pt-BR.

## O jogo

A palavra aparece **em fichas** por alguns
segundos, **some**, e você a digita **de
memória** (ortografia) antes de o tempo acabar.
São **10 palavras** por partida. Errar custa
**5 pontos** e limpa a resposta; com **3 erros**
(ou no fim do tempo) a palavra é revelada e
passa-se à próxima. Acertar vale **10× as
letras + segundos restantes**. No título
escolhem-se as opções: **A** nível **1 a 5**
(palavras de 4, 5, 6, 7 ou 8 letras, com
44/39/34/29/24 segundos de resposta), **Z**
tempo de olhar **LONGO/CURTO** e **2** olhar de
novo **SIM/NAO** (mostra a palavra por mais
1 segundo, uma vez por palavra, por 10 pontos).

## Controles

Quem começa escolhe o controle — não misture no
meio do jogo:

- **Teclado**: digite as **letras** da resposta,
  **ENTER** confirma, **]** apaga a última
  letra, **espaço** olha de novo e **:** pausa
  (na pausa, **:** volta e **T** sai para o
  título). Começa com **M**, espaço ou ENTER;
  após cada palavra, **M** ou ENTER vai para a
  próxima e **T** volta ao título. O **Q** não
  é usado no teclado além de ser a letra Q da
  resposta: ele é o baixo do joystick 1.
- **Joystick 1**: **esquerda/direita** escolhem
  a letra (mostrada no painel), o **fogo** põe
  a letra na resposta, **cima** apaga a última
  e **baixo** confirma a palavra; fogo também
  segue para a próxima palavra. Começa com fogo
  ou uma direção. O olhar de novo é só pelo
  teclado.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `spelling.wav/.cas` | `spelling-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `spelling-mono.wav/.cas` | `spelling-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `spelling-sg6.wav/.cas` | `spelling-sg6-basic.wav/.cas` |

Na colorida, fundo azul, fichas da palavra
amarelas com letras azuis e fichas da resposta
verdes com letras amarelas; na fiel mono,
fichas e letras pretas sobre fundo branco,
como no ZX81 (conferido no `preview-mono.png`);
na SG6 o fundo é preto, as fichas são pretas
com borda azul (palavra) ou vermelha
(resposta) e letras amarelas em blocos, e o
placar vai em letras de bloco. Na SG6 o A/S é
global na porta `$80` (sem mistura de texto com
blocos) e o **EMU1000 não renderiza SG6** —
use o MAME4droid ou hardware real para essa
versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM, matriz de teclado completa via AY com reg7
reescrito a cada varredura e desenho incremental —
só a ficha e a linha que mudam são redesenhadas) e
confere **BSS < $4000** (limite de 16 KB) nos seis:
CG6 `$2D7C`/`$2F5A`, RG6 `$2D9D`/`$2F7B`, SG6
`$2F29`/`$3107` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(só leitura de variáveis: opções A/Z/2 com os
5 níveis, ajuda, a fase de memorizar com a
palavra aparecendo e sumindo, pausa, olhar de
novo, apagar, envio incompleto sem penalidade,
a palavra-alvo lida das variáveis e digitada
certa conferindo pontos e avanço, uma resposta
errada conferindo a penalidade de 5 pontos,
3 erros revelando a palavra e o mesmo pelo
joystick 1, com setas escolhendo a letra, fogo
pondo a letra, cima apagando e baixo
confirmando) e gera os previews PNG: **47/47
verificações em cada uma das três versões**
(CG6, RG6 fiel e SG6), com os 6 previews
conferidos visualmente. Precisa dos módulos
Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste de Marcelo no MAME4droid ou em
hardware real, e a versão SG6 não teve teste em
hardware (e o EMU1000 não renderiza SG6). Também
não foram conferidos os detalhes finos do original
além das descrições públicas (Cassette 2 Junior
Education da Sinclair, 1981); palavras, valores,
tempos e ritmo aqui são adaptação declarada.

Preparado por Marcelo Coelho Silva.

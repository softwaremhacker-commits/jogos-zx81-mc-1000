# Word Mastermind — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 118 do conjunto **ZX 81 - MC 1000**.

## Confirmação e troca declarada

**Wheel of Fortune não se confirmou como edição
ZX81 distinta**: nas buscas (listas NVG/WOS,
Sinclair Library, Timex/Sinclair Computers,
zx81stuff) só apareceram versões para o
TS2068 no espírito do programa de TV (ex.:
*Money Machine*, da ABBA Soft) e nenhum título
ZX81 próprio; e forca já existe no conjunto
(`hangman`, `pendu`). Por isso houve troca,
declarada aqui e no código, e a pasta foi
renomeada para o slug final.

Substituto confirmado: **"Word Mastermind"**,
para **ZX81 16K, 1981** (editora não
registrada), na Sinclair Library
(zx-spectrum-archive.uk); também consta na
Cassette 2 de Michael Orwin, anunciada na
*Sinclair User* de nov/1982 (dez jogos BASIC
para ZX81 16K). Slug `word-mastermind`
conferido com `grep -i` contra o
`CATALOGO-ZX81.md` e contra o `repo/`:
ausente dos dois — o `mastermind` já
convertido é o de senhas numéricas/coloridas,
jogo distinto deste, que é de palavras.

Recriação original a partir das regras
públicas do Mastermind de palavras, sem ROM,
código ou arte copiados. Adaptações
declaradas: palavra secreta em pt-BR sem
acentos sorteada de lista embutida (24
palavras por tamanho), tamanho **4/5/6**
letras, **8/10/12** tentativas, retorno só em
contagem — **CERTA** = letra certa no lugar
certo, **PERTO** = letra da palavra fora do
lugar, sem dizer quais (como nos pinos do
Mastermind clássico, com letras repetidas
contadas uma única vez), palpite precisa
estar na lista embutida e não pode repetir,
dica opcional revela uma letra e custa 1
tentativa, pontos pela sobra de tentativas.
Textos em pt-BR sem acentos.

## O jogo

Adivinhe a palavra secreta. Cada palpite
aceito mostra quantas letras estão **certas
no lugar** e quantas estão **perto** (na
palavra, fora do lugar), e entra no histórico
com o seu `C=`/`P=`. Palpite curto, fora da
lista ou repetido é recusado com o motivo, sem
gastar tentativa. Acertar vale
**(tentativas que sobraram + 1) × 10 +
tamanho × 5** pontos; esgotar as tentativas
revela a palavra. A tela final mostra
tentativas, pontos, recorde e vitórias da
sessão; **M** joga de novo, **T** volta ao
título. No título: **A** tamanho **4/5/6**,
**Z** tentativas **8/10/12**, **2** dica
**sim/não**, **H** ajuda.

## Controles

Quem começa escolhe o controle — não misture
no meio do jogo:

- **Teclado**: digite as **letras**, **ENTER**
  confirma, **]** apaga a última, **espaço**
  limpa, **/** pede a dica (se ligada, uma por
  rodada, custa 1 tentativa) e **:** pausa (na
  pausa, **:** volta e **T** sai para o
  título). Começa com **M**, espaço ou ENTER.
- **Joystick 1**: as **direções** movem o
  cursor no alfabeto em duas fileiras, o
  **fogo** escolhe a letra, **-** apaga e
  **=** confirma o palpite. Começa com fogo ou
  uma direção. O **Q** é o baixo do joystick 1.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas
WAV+CAS, com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `word-mastermind.wav/.cas` | `word-mastermind-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `word-mastermind-mono.wav/.cas` | `word-mastermind-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `word-mastermind-sg6.wav/.cas` | `word-mastermind-sg6-basic.wav/.cas` |

Na colorida, fundo azul, fichas amarelas com
borda verde e letras azuis; na fiel mono,
fichas e letras pretas sobre fundo branco,
como no ZX81 (conferido no
`preview-mono.png`); na SG6 o fundo é preto,
as fichas são pretas com borda azul e letras
amarelas em blocos e o placar vai em letras de
bloco — como a cor SG6 é por bloco 2×3,
trechos da borda vizinha à letra assumem a
cor dela, o que é do modo, não defeito. Na SG6
o A/S é global na porta `$80` (tela toda em
blocos, sem mistura de texto com blocos) e o
**EMU1000 não renderiza SG6** — use o
MAME4droid ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite
`TLOAD` (fitas gaming) e aperte Play; ou, nas
fitas `-basic`, `LOAD`, Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com
z88dk `+mc1000` (modo de jogo, IRQ própria sem
encadear a da ROM, matriz de teclado completa
via AY com reg7 reescrito a cada varredura e
desenho incremental — só a ficha e a linha que
mudam são redesenhadas) e confere
**BSS < $4000** (limite de 16 KB) nos seis:
CG6 `$2E05`/`$2FE3`, RG6 `$2E20`/`$2FFE`, SG6
`$2FA9`/`$3187` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo
roteiro em emulador Z80 genérico nas três
versões, sem pokes (só leitura de variáveis:
opções A/Z/2, ajuda, pausa, palpite
curto/fora da lista/repetido recusados com o
motivo certo, retorno CERTA/PERTO conferido
contra a secreta lida das variáveis, apagar e
limpar, dica custando tentativa e segunda
dica recusada, vitória com pontos conferidos,
derrota esgotando as 8 tentativas e o mesmo
pelo joystick 1 — cursor nas quatro direções,
apagar pelo `-`, soletrar a secreta no
alfabeto e confirmar pelo `=`) e gera os
previews PNG: **46/46 verificações em cada uma
das três versões** (CG6, RG6 fiel e SG6), com
os 6 previews conferidos visualmente. Precisa
dos módulos Python `z80` e `pillow` (venv em
`~/workspace/.venvs/life-smoke`).

O que **não** foi provado: carga de fita,
cores exatas, ritmo e leitura de
teclado/joystick no aparelho — isso fica para
o teste de Marcelo no MAME4droid ou em
hardware real, e a versão SG6 não teve teste
em hardware (e o EMU1000 não renderiza SG6).
Também não foram conferidos os detalhes finos
do original além das descrições públicas
(Sinclair Library e o anúncio da *Sinclair
User*); lista de palavras, tamanhos,
tentativas, dica e pontos aqui são adaptação
declarada.

Preparado por Marcelo Coelho Silva.

# Eliza — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 111 do conjunto **ZX 81 - MC 1000**.
Pasta reservada `eliza-zx81/`, sem tocar nas
pastas paralelas da sequência.

## Confirmação

Edição ZX81 confirmada em descrições públicas:
**Eliza, da Sinclair Softech, para o TS1000**
(o ZX81 americano), descrita como simulação de
psicoterapia/inteligência do computador; também
consta no pacote "4 ZX81 games" (Eliza, Luna
Lander, Mad Mine, RocPilot) e como type-in da
época, um ELIZA-like que simula um terapeuta
(Synchro-Sette, maio de 1982). O clássico é o
programa de conversa de Joseph Weizenbaum
(1964–66, roteiro DOCTOR): procura
palavras-chave na frase e devolve perguntas que
refletem as palavras do paciente. Título e slug
`eliza-zx81` conferidos com `grep -i` contra as
pastas do repositório (438 títulos) e contra o
`CATALOGO-ZX81.md`: ausentes dos dois. Recriação
original a partir da descrição pública da
mecânica, sem ROM, código ou texto copiados.

**Adaptação declarada:** a conversa é em
**pt-BR sem acentos** (fonte 3×5), com
palavras-chave e respostas novas; a meta de
temas descobertos, o humor, o limite de falas e
as frases prontas do joystick são desenho desta
conversão. Não é terapia de verdade.

## O jogo

Converse com a ELIZA: digite uma frase e ela
procura **temas** (família, trabalho, amor,
medo, tristeza, cansaço, dinheiro, computador,
sonho, raiva, solidão, alegria, culpa, amigos,
saúde e escola) e responde com perguntas que
refletem as suas palavras — inclusive a reflexão
clássica de "EU QUERO...", "ESTOU...", "EU
SINTO..." e afins, com troca de pronomes. Tema
novo vale **25 pontos** (repetido, 5; frase
longa, +5) e mexe no **humor** da sessão.
Descubra a meta de temas antes de acabarem as
falas: sessão **curta** pede 6 temas em 16
falas; a **longa**, 9 temas em 24. Completar a
meta vale 100 mais 5 por fala restante.
**TCHAU** encerra a sessão a qualquer hora. No
título escolhem-se as opções: **A** tom
**CALMA/DIRETA/SONHADORA** das respostas
genéricas, **Z** sessão curta ou longa e **2**
velocidade do texto de **1 a 4**.

## Controles

Quem começa escolhe o controle — não misture no
meio da sessão:

- **Teclado**: digite letras, números e
  pontuação, **ENTER** envia a frase e **]**
  apaga a última letra. Começa com **M**, espaço
  ou ENTER.
- **Joystick 1**: cima/baixo escolhem a frase
  pronta da lista (o **Q** da matriz é o baixo do
  joystick 1), esquerda/direita trocam a página
  de frases e o **fogo** envia. Começa com fogo
  ou uma direção.
- No título, **H** mostra a ajuda e **A/Z/2**
  ajustam as opções.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `eliza-zx81.wav/.cas` | `eliza-zx81-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `eliza-zx81-mono.wav/.cas` | `eliza-zx81-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `eliza-zx81-sg6.wav/.cas` | `eliza-zx81-sg6-basic.wav/.cas` |

Na colorida, fundo azul, falas suas em amarelo e
da ELIZA em vermelho; na fiel mono, entidades
pretas sobre fundo branco, como no ZX81
(conferido no `preview-mono.png`); na SG6 o fundo
é preto e a conversa vai em letras de bloco
coloridas. Na SG6 o A/S é global na porta `$80`
(sem mistura de texto com blocos) e o **EMU1000
não renderiza SG6** — use o MAME4droid ou
hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk
`+mc1000` (modo de jogo, IRQ própria sem encadear a da
ROM e matriz de teclado via AY com reg7 reescrito a
cada varredura) e confere **BSS < $4000** (limite de
16 KB) nos seis: CG6 `$3B64`/`$3D42`, RG6
`$3B85`/`$3D63`, SG6 `$3CC6`/`$3EA4` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões, sem pokes
(opções A/Z/2 valendo no jogo, ajuda, teclado
digitando frases em pt-BR com saudação, temas de
tristeza/medo/família/trabalho/amor/cansaço,
apagar letra, meta de 6 temas completando a
sessão, o mesmo pelo joystick 1 com frases
prontas, Q=baixo descendo a frase e fogo
enviando, reflexão "EU QUERO", "SIM" e TCHAU
encerrando) e gera os previews PNG: **34/34
verificações em cada uma das três versões** (CG6,
RG6 fiel e SG6), com os 6 previews conferidos
visualmente. Precisa dos módulos Python `z80` e
`pillow` (venv em `~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real,
e a versão SG6 não teve teste em hardware. Também
não foram conferidos os detalhes finos do original
além da descrição pública da mecânica (temas,
respostas, valores e ritmo aqui são adaptação).

Preparado por Marcelo Coelho Silva.

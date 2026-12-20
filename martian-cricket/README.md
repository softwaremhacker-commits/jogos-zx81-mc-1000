# Martian Cricket — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 97 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Resident Evil Requiem** (2026, PS5,
Xbox Series X|S, PC e Switch 2, da Capcom) — não há edição
ZX81 dele nas descrições públicas; as buscas só encontram o
título atual e demakes de outras máquinas. O substituto é
**Martian Cricket**, jogo ZX81 de 16K confirmado: consta da
fita *Cassette 3* de Michael Orwin, anunciada na *Sinclair
User* de 1982 como "simples e viciante, totalmente
diferente do críquete terrestre; a velocidade é variável e
no topo é muito rápida". Slug `martian-cricket` ausente dos
384 títulos do repositório e da sequência 97 no momento da
reserva (`sitting-target` já estava reservado por outro
conversor), conferido e reservado com `mkdir`. Recriação
original a partir dessa descrição esparsa, sem ROM, código
ou arte copiados — as regras abaixo são a adaptação
declarada desta conversão, não uma transcrição do original.

## O jogo

Um **alienígena lança** a bola pelo pitch, com **velocidade
e curva variáveis** a cada bola, e você rebate: posicione-se
e bata na janela certa. A precisão do taco decide os runs —
**6, 4, 2 ou 1**; rebatida curta pode ser **pega por um dos
cinco defensores** (wicket), e bola que passa e acerta os
**stumps** também derruba um wicket. São **5 wickets** e
**30 bolas em 5 overs**, com a velocidade subindo a cada
over. Adaptações declaradas: **avanço** (mais força, janela
mais cedo), **guarda** (janela maior, teto de 4 runs),
recorde, três níveis de habilidade (tecla **A** no título
gira 1–3; muda a velocidade inicial) e **dois jogadores**
alternando o innings inteiro (tecla **2** no título).

## Controles

Quem começa escolhe o controle — não misture no meio do
jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e bate;
  **O/P** move o rebatedor, **A** avança e **Z** guarda.
- **Joystick 1**: o **fogo** começa e bate;
  **esquerda/direita** movem, **cima** avança e **baixo**
  guarda (baixo é o **Q** da matriz).
- No título, **H** mostra a ajuda, **A** gira o nível e
  **2** alterna 1/2 jogadores. **T** volta ao título
  durante a partida.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS,
com `-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `martian-cricket.wav/.cas` | `martian-cricket-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `martian-cricket-mono.wav/.cas` | `martian-cricket-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `martian-cricket-sg6.wav/.cas` | `martian-cricket-sg6-basic.wav/.cas` |

Na colorida, grama verde, pitch amarelo, céu azul e
alienígena/bola vermelhos; na fiel mono, entidades pretas
sobre fundo branco, como no ZX81 (conferido visualmente no
`preview-mono.png` e no `preview-title-mono.png`); na SG6 o
campo vai em blocos coloridos, desenhado em frames
alternados. Na SG6 o A/S é global na porta `$80` (sem
mistura de texto com blocos), o painel vai em letras de
bloco e o **EMU1000 não renderiza SG6** — use o MAME4droid
ou hardware real para essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`,
Play e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM e matriz
de teclado via AY com reg7 reescrito a cada varredura) e
confere **BSS < $4000** (limite de 16 KB) nos seis: CG6
`$29BB`/`$2B99`, RG6 `$29E2`/`$2BC0`, SG6
`$2AF0`/`$2CCE` (gaming/BASIC).
`tests/smoke_z80.py <binário>` roda o mesmo roteiro, sem
pokes, em emulador Z80 genérico nas três versões (nível e
jogadores no título, ajuda, avanço/guarda e movimento pelo
teclado, piloto rebatedor seguindo a bola e batendo na
janela até o fim do innings de 30 bolas; o mesmo pelo
joystick, com Q=baixo guardando) e gera os previews PNG:
**21/21 verificações nas três versões**. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso
fica para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.

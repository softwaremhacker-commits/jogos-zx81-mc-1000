# Midway Campaign — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 74 do conjunto "ZX 81 - MC 1000".

## Troca declarada

O título pedido era **Factorio**, mas não há edição ZX81
confirmada em descrições públicas: é um jogo moderno de PC
(construção de fábricas). O substituto é **Midway Campaign**,
confirmado para o ZX81 (1983, Avalon Hill; consta da lista
pública de jogos do ZX81) e ainda não convertido neste
conjunto. Implementação original que recria as regras de
descrições públicas, sem baixar ROM nem copiar código ou
arte originais.

## O jogo

Wargame da Batalha de Midway, de 4 a 7 de junho de 1942.
Você comanda a TF-16 (Enterprise e Hornet), a TF-17
(Yorktown) e a base de Midway contra a força japonesa
(Akagi, Kaga, Soryu e Hiryu), num mapa de 12×12 pontos.
Cada turno é uma hora de operações: ajuste os cursos das
forças-tarefa, ponha caças em CAP (patrulha de combate
aéreo) para proteger os navios, arme aviões no convés
(eles ficam abaixo do convés, armados no convés, em CAP
ou no ar em ataque) e lance o grupo de ataque quando os
PBY Catalina avistarem os japoneses e eles estiverem ao
alcance (máximo 4 casas). O ataque se resolve na hora
seguinte, com perdas para os Zeros; os japoneses também
atacam quando avistam suas forças — CAP reduz o dano.
A partida termina quando os porta-aviões de um lado são
afundados, uma força sai do mapa ou o prazo acaba
(72 horas), com pontos de vitória por dano e afundamentos,
descontadas as suas perdas. Escala declarada: partida de
até 72 horas de jogo, dano simplificado por navio.

No mapa: **M** = Midway, **6** = TF-16, **7** = TF-17,
**J** = força japonesa (só aparece depois de avistada).

## Controles

Quem começa escolhe o controle: **M** (ou espaço/ENTER)
começa no teclado; o **fogo do joystick 1** começa no
joystick. Não misture os dois no meio da partida.

- **I / Q**: sobe/desce no menu (Q é o baixo do joystick 1)
- **O / P** (teclado) ou esquerda/direita do joystick:
  ajusta curso (de 45 em 45 graus) ou troca o
  porta-aviões/base selecionado
- **M** (teclado) ou **fogo** (joystick): executa o item
  do menu — curso TF-16, curso TF-17, CAP, armar convés,
  lançar ataque ou avançar 1 hora
- Título: **A** muda a dificuldade (1–3), **H** ajuda,
  **T** volta ao título durante a partida

## Versões e fitas

Três versões, cada uma em modo de jogo (TLOAD) e em BASIC
(LOAD + RUN), fitas WAV e CAS gravadas com `-Cz--fast`
(12 fitas no total):

- **CG6 colorida** 128×192 (`$80=$98`):
  `midway-campaign-zx81.wav/.cas` e `-basic`
- **RG6 monocromática fiel** 256×192 (`$80=$9E`):
  `midway-campaign-zx81-mono.wav/.cas` e `-mono-basic`
- **SG6 de blocos** 64×48 (`$80=$60`, A/S global na porta
  `$80`, sem mistura de texto e blocos; placar e menu em
  letras de bloco; o EMU1000 não renderiza SG6):
  `midway-campaign-zx81-sg6.wav/.cas` e `-sg6-basic`

Para carregar: copie o WAV para a pasta das ROMs, inicie
a máquina até o prompt do BASIC, monte e rebobine a fita,
digite `TLOAD` e aperte Play. Alternativa: monte a fita
`-basic`, digite `LOAD`, aperte Play e depois `RUN`.

Limite de 16 KB respeitado: BSS abaixo de `$4000` nos seis
builds (conferido no `build.sh`).

## Arquivos

- `src/midway-campaign-zx81.c` — fonte única (três versões
  por `-DMONO`/`-DSG6`)
- `build.sh` — recompila os seis builds e confere o BSS
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, mesmo roteiro nas três versões, teclado e
  joystick, sem pokes para o essencial
- binários, `.map`, 12 fitas (WAV+CAS) e 6 previews PNG
  (título e partida de cada versão)

# Racehorse Trainer — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 75 do conjunto "ZX 81 - MC 1000".

## Troca declarada

O título pedido era **Europa Universalis IV**, mas não há
edição ZX81 confirmada em descrições públicas: é um jogo
de grande estratégia para PC lançado em 2013 pela Paradox
(Windows, Mac e Linux). O substituto é **Racehorse
Trainer**, confirmado para o ZX81 em descrições públicas
(simulação de temporada de corridas de cavalos) e ainda
não convertido neste conjunto. Implementação original que
recria as regras de descrições públicas, sem baixar ROM
nem copiar código ou arte originais.

## O jogo

Você é o treinador de uma cocheira de puro-sangues numa
temporada de **20 semanas**, começando com **25.000**
(libras) e buscando terminar com lucro. Compete contra
15 treinadores rivais com 35 cavalos. Cada cavalo seu tem
**classe** (linhagem), **forma**, **stamina** e
**distância ideal** (5 a 14 furlongs), e os atributos são
atualizados depois de cada corrida: a forma cai com o
esforço, a classe sobe se ele se colocar e cai se ficar
entre os últimos.

Toda semana há uma corrida anunciada, com distância,
prêmio e taxa de inscrição. No menu você pode, uma vez
por semana, **treinar** o cavalo selecionado (custa 400,
sobe forma e stamina) ou fazê-lo **descansar** (recupera
forma), **trocar** o cavalo por outro (custa 3.000),
**inscrever e correr** ou **passar a semana**. A corrida
é desenhada da esquerda para a direita, com o seu cavalo
na raia 1 contra 7 rivais; quem rende melhor é quem tem
classe e forma altas, distância ideal perto da da corrida
e stamina para o trecho final. Prêmio inteiro para o
1º, um terço para o 2º e um sexto para o 3º. Ao fim de
cada semana são pagas as despesas de cocheira, comida e
veterinário. A temporada acaba na semana 20 ou se o
dinheiro ficar negativo; terminar acima dos 25.000
iniciais é temporada lucrativa. Escala declarada:
cocheira de 4 cavalos seus e 7 rivais por corrida.

## Controles

Quem começa escolhe o controle: **M** (ou espaço/ENTER)
começa no teclado; o **fogo do joystick 1** começa no
joystick. Não misture os dois no meio da partida.

- **I / Q**: sobe/desce no menu (Q é o baixo do joystick 1)
- **O / P** (teclado) ou esquerda/direita do joystick:
  troca o cavalo selecionado
- **M** (teclado) ou **fogo** (joystick): executa o item
  do menu — treinar, inscrever e correr, descansar,
  trocar cavalo ou passar a semana; durante a corrida,
  segurar o fogo acelera a cena
- Título: **A** muda a dificuldade (1–3, rivais mais
  fortes e despesas maiores), **H** ajuda, **T** volta
  ao título durante a partida

## Versões e fitas

Três versões, cada uma em modo de jogo (TLOAD) e em BASIC
(LOAD + RUN), fitas WAV e CAS gravadas com `-Cz--fast`
(12 fitas no total):

- **CG6 colorida** 128×192 (`$80=$98`):
  `racehorse-trainer-zx81.wav/.cas` e `-basic`
- **RG6 monocromática fiel** 256×192 (`$80=$9E`):
  `racehorse-trainer-zx81-mono.wav/.cas` e `-mono-basic`
- **SG6 de blocos** 64×48 (`$80=$60`, A/S global na porta
  `$80`, sem mistura de texto e blocos; placar e menu em
  letras de bloco; o EMU1000 não renderiza SG6):
  `racehorse-trainer-zx81-sg6.wav/.cas` e `-sg6-basic`

Para carregar: copie o WAV para a pasta das ROMs, inicie
a máquina até o prompt do BASIC, monte e rebobine a fita,
digite `TLOAD` e aperte Play. Alternativa: monte a fita
`-basic`, digite `LOAD`, aperte Play e depois `RUN`.

Limite de 16 KB respeitado: BSS abaixo de `$4000` nos seis
builds (conferido no `build.sh`).

## Arquivos

- `src/racehorse-trainer-zx81.c` — fonte única (três
  versões por `-DMONO`/`-DSG6`)
- `build.sh` — recompila os seis builds e confere o BSS
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, mesmo roteiro nas três versões, teclado e
  joystick, sem pokes para o essencial
- binários, `.map`, 12 fitas (WAV+CAS) e 6 previews PNG
  (título e corrida de cada versão)

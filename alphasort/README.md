# Alphasort - ZX81 -> CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada

O titulo cogitado, **Camptown Races** (cantiga infantil), nao
tem edicao ZX81/TS1000 confirmada nas buscas feitas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff e
INDEX TSLIB/NVG). Por isso houve troca declarada para
**Alphasort**, listagem de *70 Games for the Timex/Sinclair
1000 and 1500* (Tim Hartnell, Addison-Wesley, 1983, p. 189),
secao educacional. O slug `alphasort` estava livre no
catalogo, no repo e na sequencia 149 (conferido antes de
fixar o substituto e de novo antes de escrever os arquivos);
a pasta foi renomeada de `camptown-races/` para `alphasort/`.

## O jogo

Mecanica recriada do titulo e da secao, com adaptacoes
declaradas; nenhum codigo, arte ou texto do original foi
copiado. Textos em pt-BR sem acentos.

- 12 pecas de letras embaralhadas numa grade 4x3.
- A sequencia certa (ordem alfabetica) aparece por alguns
  segundos e some; reproduza trocando pecas de lugar.
- M (ou fogo) marca uma peca; mover e apertar de novo
  troca as duas. Apertar na mesma peca desmarca.
- Letra no lugar certo fica em cor de destaque.
- K espia a sequencia por 1 segundo, custando 25 pontos
  (joystick: fogo+baixo).
- Completar a rodada vale 100 pontos + bonus do tempo
  restante. O tempo acabando custa 1 vida (3 no total) e
  embaralha de novo, mostrando a sequencia outra vez.
- Cada rodada usa uma sequencia nova e menos tempo de
  vista. Vence quem completar a meta de rodadas.

Opcoes no titulo: **A** tempo de vista (longo/normal/curto),
**B** meta de rodadas (3 ou 5), **H** ajuda.

## Controles

- Teclado: O/P/A/Z move o cursor, M marca e troca,
  K espia, T pausa, R recomeca. Q e inerte no teclado
  (e o baixo do joystick 1).
- Joystick 1: move e o fogo marca/troca; fogo+baixo espia.
- Quem comeca (teclado ou fogo do joystick) escolhe o
  controle da partida; nao misture os dois no meio.

## Versoes e fitas

Tres versoes, cada uma com fita principal (modo de jogo,
`TLOAD`) e reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS, todas abaixo de 16 KB (BSS_END < $4000).

| Versao | Principal | Reserva |
|---|---|---|
| CG6 colorida | `alphasort.wav/.cas` | `alphasort-basic.wav/.cas` |
| RG6 monocromatica fiel (preto sobre branco) | `alphasort-mono.wav/.cas` | `alphasort-mono-basic.wav/.cas` |
| SG6 em blocos (tela toda, placar em blocos) | `alphasort-sg6.wav/.cas` | `alphasort-sg6-basic.wav/.cas` |

Na SG6 o A/S e global (porta $80): nao ha mistura de texto
com blocos, entao placar e mensagens sao desenhados em
blocos. O EMU1000 nao renderiza SG6 e nao ha teste em
hardware real dessa versao.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, inicie a maquina ate o prompt do BASIC, monte
e rebobine a fita (Gerenciador de Arquivos > Cassette),
digite `TLOAD` e aperte Play no Controle da Fita. Na
reserva, monte o WAV `-basic`, digite `LOAD`, Play, e
depois `RUN`. Rebobine antes de tentar de novo.

## Build

`./build.sh` recompila os 6 builds com o z88dk local
(+mc1000) e confere BSS_END < $4000 em todos.

BSS_END medidos: alphasort $2675, alphasort-basic $2853,
alphasort-mono $269F, alphasort-mono-basic $287D,
alphasort-sg6 $2694, alphasort-sg6-basic $2872.

## Smoke

`tests/smoke_z80.py` roda cada binario num emulador Z80
generico, sem pokes (so leitura de simbolos do `.map`):
opcoes, ajuda, Q inerte no teclado, memorizar, cursor nos
quatro sentidos, marcar/desmarcar/trocar pecas, espiar,
completar a rodada lendo a ordem certa, pausa, recomecar,
relogio, joystick e fogo+baixo. Resultado: **42/42 nas
tres versoes** (CG6, RG6 e SG6), gerando os 6 previews
(`preview*.png`, incluindo os de titulo).

O que o smoke **nao** prova: carregamento da fita, cores
exatas, ritmo e leitura de teclado/joystick no MAME4droid
real sao teste de Marcelo no aparelho. A SG6 nao tem teste
em hardware e o EMU1000 nao a renderiza.

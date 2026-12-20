# Champions! — ZX 81 - MC 1000 (sequência 93)

Preparado por Marcelo Coelho Silva.

Gestão de futebol para o CCE MC-1000, recriação original
inspirada em *Champions!* (Peaksoft, ZX81): treine o
time, compre craques, gerencie moral e dinheiro e suba
da 4ª divisão até a 1ª — campeão da 1ª disputa a final
europeia. Sem ROM, código ou arte copiados do original.

## Troca declarada

O pedido era *Ghost of Yotei* (Sucker Punch/Sony,
2025), jogo de PlayStation 5 sem edição ZX81. No lugar
dele, entrou este clássico de ZX81 confirmado e ainda
não convertido: *Champions!*, da Peaksoft, simulação
de gestão de futebol em que o time sobe da 4ª para a
1ª divisão e busca a Copa Europeia. O slug
`champions` não constava dos 368 títulos do
repositório nem da sequência 93 e foi reservado nela.

## Como jogar

- 4 divisões de 8 times; temporada de 7 rodadas, um
  adversário por semana.
- A cada semana, uma decisão: treino de ataque (+2 na
  partida), treino de defesa (+2), comprar craque
  (reforço permanente, preço sobe) ou descanso
  (moral +2).
- A partida roda animada no campo, com relógio até
  90 minutos; ataque, defesa, força do rival e moral
  decidem os gols.
- Bilheteria e prêmios entram no caixa; vitória e
  derrota mexem na moral.
- Ao fim da temporada: os 2 primeiros sobem, os 2
  últimos caem. Campeão da 1ª divisão joga a final
  europeia — vencê-la encerra a carreira como campeão.
- Contrato de 6 temporadas; a pontuação de carreira
  soma gols, resultados, acessos e o título europeu.
- Três níveis de habilidade (força dos rivais e
  dinheiro inicial) e 1 ou 2 jogadores alternando as
  semanas do mesmo clube.

## Controles

Quem começa escolhe o controle e ele vale a partida
toda: M/espaço/ENTER começa pelo teclado, o fogo do
joystick 1 começa pelo joystick.

- Teclado: O/P esquerda/direita, A/Z cima/baixo no
  cursor, M confirma.
- Joystick 1: Y/1 esquerda/direita, I cima, Q baixo
  (o baixo do joystick), 9/fogo confirma.
- No título: H ajuda, A gira o nível, 2 alterna
  1/2 jogadores. T volta ao título.

## Versões e fitas

| Versão | Modo | Fita principal (TLOAD) | Alternativa (BASIC) |
|---|---|---|---|
| Colorida | CG6 128x192, 4 cores | `champions.wav` / `.cas` | `champions-basic.wav` / `.cas` |
| Monocromática fiel | RG6/HGR 256x192, entidades pretas sobre fundo branco | `champions-mono.wav` / `.cas` | `champions-mono-basic.wav` / `.cas` |
| Semigráfica | SG6 64x48 blocos | `champions-sg6.wav` / `.cas` | `champions-sg6-basic.wav` / `.cas` |

Na colorida, gramado verde, linhas e nosso time
amarelos, rival vermelho. Na monocromática, entidades
pretas sobre branco: nosso time cheio, rival vazado.
Na semigráfica, campo em blocos verdes sobre preto,
nosso time amarelo e rival vermelho; o SG6 é tela
cheia (pino A/S global), sem mistura de texto com
blocos, e o EMU1000 não renderiza SG6.

Fita principal: `TLOAD` no modo de jogo. Alternativa:
`LOAD` + `RUN` no BASIC. As 12 fitas (6 WAV + 6 CAS)
foram geradas com `-Cz--fast`.

## Construção e teste

`./build.sh` recompila as três versões nas variantes
gaming e BASIC com o z88dk `+mc1000` e confere
BSS < `$4000` nos seis builds:

- `champions.bin` 14644 bytes, BSS_END `$3A34`
- `champions-basic.bin` 14397 bytes, BSS_END `$3C12`
- `champions-mono.bin` 14754 bytes, BSS_END `$3AA2`
- `champions-mono-basic.bin` 14507 bytes, BSS_END `$3C80`
- `champions-sg6.bin` 14567 bytes, BSS_END `$39E7`
- `champions-sg6-basic.bin` 14320 bytes, BSS_END `$3BC5`

Smoke test em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três
versões, sem pokes): título, porta de vídeo, nível e
jogadores, ajuda, cursor do menu pelo teclado
(O/P/A/Z) e pelo joystick (Y/1/I/Q, com Q=baixo),
bot gestor que compra craque/treina, sobe de divisão
e chega ao fim de jogo sem pokes, sem violação de
direção do AY (registrador 7 reescrito a cada
varredura da matriz). Resultado: **22/22 verificações
nas três versões** (CG6, RG6 e SG6). Os previews
`preview*.png` (6) saem desse teste.

O smoke não prova carga de fita, cores exatas, ritmo
nem leitura real de teclado/joystick no aparelho;
isso só o teste no MC-1000/MAME4droid confirma.

IRQ própria, teclado lido direto da matriz via
AY-3-8910, desenho incremental e nenhuma soma de
comparações booleanas no código.

Preparado por Marcelo Coelho Silva.

# Domestic Accounts Program — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 268 era **"The Old Lion"**
(fábula de Esopo). Nas buscas não apareceu edição
ZX81/TS1000 confirmada desse título — só a fábula.
Sem edição confirmada, foi feita a troca declarada
por um type-in ZX81 ainda não convertido.

**Substituto: Domestic Accounts Program**, de
George Baldwin, type-in ZX81 publicado em *Home
Computing Weekly* nº 3, **22 de março de 1983,
pp. 22–24**. O índice de type-ins da revista foi
conferido: a máquina do programa é ZX81 — não é
type-in só de Spectrum nem de ZX80. Dois candidatos
foram descartados na conferência: *Save the Fleet*
(da mesma revista) tem corpo só de Spectrum, e
*Pattern I* já tinha pasta igual de outro conversor
na sequência 268, então foi abandonado sem tocar
na pasta alheia.

O slug `domestic-accounts-program` estava livre no
catálogo, em `repo/` e em todas as `sequencia-*/`
(conferido antes de fixar, incluindo variantes com
e sem hífen, título e fonte). A pasta reservada
`the-old-lion/` foi renomeada para
`domestic-accounts-program/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
o utilitário de contas da casa virou jogo, com a
mecânica recriada a partir do título e as
adaptações declaradas abaixo.

## Como jogar

Um saldo inicial e um lançamento aparecem na tela:
**+ RECEITA** soma, **− DESPESA** subtrai. Gire o
chute do novo saldo com **O/P** (de 1 em 1) ou
**A/Z** (salto de 10) e confirme com **M** (ou
fogo). Acerto vale +100 mais o tempo restante em
segundos. Confirmar o saldo errado custa uma das
3 vidas e mantém o lançamento; deixar o relógio
zerar também custa uma vida e troca o lançamento.
Na metade da cota vem uma vida extra, e cumprir a
cota dá bônus de +300, mais +100 por vida
restante.

- **A** no título: nível (fácil/normal/difícil) —
  fácil tem valor múltiplo de 10, 50 segundos e
  dica "sobe/desce"; normal, múltiplo de 5 e 30
  segundos; difícil, valor qualquer de 3 a 77 e
  20 segundos, sem dica.
- **B** no título: cota de 4 ou 6 fechamentos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: o
utilitário de contas domésticas vira jogo de fechar
o saldo, com saldo e lançamento sorteados de listas
próprias por nível, giro do chute de 1 em 1 e salto
de 10, confirmação com M/fogo, erro e tempo
esgotado custando vida, dica no fácil, 3 vidas,
pontuação com bônus de tempo, cota com bônus,
níveis, pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** gira o chute de 1 em 1,
**A/Z** salta 10, **M** confirma. Joystick 1:
esquerda/direita gira, cima/baixo salta 10, fogo
confirma. A tecla **Q** é inerte no teclado, pois é
o "baixo" do joystick 1. Textos em pt-BR sem
acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `domestic-accounts-program.wav` / `.cas` | `domestic-accounts-program-basic.wav` / `.cas` |
| RG6 fiel (preto sobre branco) | `domestic-accounts-program-mono.wav` / `.cas` | `domestic-accounts-program-mono-basic.wav` / `.cas` |
| SG6 em blocos | `domestic-accounts-program-sg6.wav` / `.cas` | `domestic-accounts-program-sg6-basic.wav` / `.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| domestic-accounts-program | $2868 |
| domestic-accounts-program-basic | $2A46 |
| domestic-accounts-program-mono | $288D |
| domestic-accounts-program-mono-basic | $2A6B |
| domestic-accounts-program-sg6 | $2996 |
| domestic-accounts-program-sg6-basic | $2B74 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só o que muda
é redesenhado). Na CG6: fundo azul, textos e chute
amarelos, saldo e lançamento vermelhos. Na SG6 cada
bloco tem uma cor só, então o placar e os desenhos
são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 102/102, RG6 103/103
(com a checagem extra de preto sobre branco) e SG6
102/102. O roteiro cobre título, A nível, B cota, H
ajuda, início no teclado, girar o chute com P/O e
saltar com A/Z, Q inerte, piloto que gira até o
saldo certo e confirma até cumprir a cota (com
vida extra na metade), vitória e bônus, derrota no
difícil por tempo esgotado e por confirmações
erradas até zerar as vidas, pausa com ENTER/R/T,
cota 6 e joystick 1 (inclusive o baixo via Q)
cumprindo a cota, além de porta de vídeo, ausência
de violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação
Z80; não prova carga de fita, som, teclado/joystick
físicos nem temporização em hardware real.
Ressalvas: a SG6 é global (não mistura texto e
blocos célula a célula) e o EMU1000 não renderiza
SG6; as fitas foram geradas com `-Cz--fast`, e para
hardware real pode ser preciso recompilar sem essa
opção. O comportamento é descrito de forma neutra,
sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/domestic-accounts-program.c`,
`tests/smoke_z80.py`, 6 previews e, por build (6),
executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.

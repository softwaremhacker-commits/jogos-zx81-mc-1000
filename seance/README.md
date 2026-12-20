# Seance — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 265 era **"The Monkey and the
Fishermen"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Seance**, type-in ZX81 do livro *Creepy
Computer Games* (Usborne, 1983), que traz listagem
para o ZX81 (corpo da edição conferido na descrição
pública do livro; página não localizada). No original
os espíritos acendem letras num anel de 26 letras,
uma a uma, e o jogador repete a mensagem na ordem;
erro irrita os espíritos e três erros encerram a
sessão.

O slug `seance` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes, título e fonte). A pasta
reservada `the-monkey-and-the-fishermen/` foi
renomeada para `seance/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública,
com as adaptações declaradas abaixo.

## Como jogar

O espírito acende as letras da mensagem no anel, uma
a uma. Depois a prancheta anda pelo anel e você
escolhe as letras na mesma ordem com **M** (ou fogo),
antes que o relógio acabe. Letra certa vale +10;
mensagem completa vale +50, mais bônus pelo tempo que
sobrar. Letra errada ou tempo esgotado irrita os
espíritos e custa uma das 3 vidas. Na metade da cota
vem uma vida extra. Cumprir a cota dá bônus de +300,
mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — a
  mensagem tem 3–4, 4–5 ou 5–6 letras, o espírito
  acende mais depressa e o relógio dá 45, 35 ou 25
  segundos por mensagem.
- **B** no título: cota de 6 ou 10 mensagens.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a
prancheta anda pelo anel e escolhe a letra com
M/fogo, em vez de digitar a mensagem; letra errada
ou tempo esgotado custa uma vida na hora, relógio
por mensagem, pontuação, cota com bônus, níveis,
pausa e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** gira a prancheta pelo anel
e **A/Z** também volta/avança, **M** escolhe a letra.
Joystick 1: direções giram a prancheta, fogo escolhe.
A tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `seance.wav` / `seance.cas` | `seance-basic.wav` / `seance-basic.cas` |
| RG6 fiel (preto sobre branco) | `seance-mono.wav` / `seance-mono.cas` | `seance-mono-basic.wav` / `seance-mono-basic.cas` |
| SG6 em blocos | `seance-sg6.wav` / `seance-sg6.cas` | `seance-sg6-basic.wav` / `seance-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| seance | $2CA7 |
| seance-basic | $2E85 |
| seance-mono | $2CD1 |
| seance-mono-basic | $2EAF |
| seance-sg6 | $2CE1 |
| seance-sg6-basic | $2EBF |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a letra que
muda é redesenhada). Na CG6: fundo azul, letras
amarelas, espírito e prancheta vermelhos, mesa verde
com velas. Na SG6 cada bloco tem uma cor só, então o
placar e os desenhos são em blocos semigrafados sobre
fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 92/92, RG6 93/93 (com a
checagem extra de preto sobre branco) e SG6 92/92.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, prancheta girando nas quatro
direções, Q inerte, piloto que espera o espírito
falar e repete as mensagens até cumprir a cota (com
vida extra na metade), vitória e bônus, derrota
escolhendo a letra errada no difícil até zerar as
vidas, pausa com ENTER/R/T, cota 10 e joystick 1
(inclusive o baixo via Q) cumprindo a cota, além de
porta de vídeo, ausência de violação de direção do
AY reg7 e BSS < $4000.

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
`src/seance.c`, `tests/smoke_z80.py`, 6 previews e,
por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.

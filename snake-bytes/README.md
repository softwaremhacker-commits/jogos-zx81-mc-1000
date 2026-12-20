# Snake Bytes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 266 era **"The Mountain in
Labour"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Snake Bytes**, de Sophie Sharp, de
Preston, type-in ZX81 publicado em *Sinclair
Programs*, **março de 1985**, seção Beginners (corpo
da edição conferido: Patrick, a cobra, enrola e
desenrola pela tela e o jogador sopra ervilhas de
uma zarabatana para acertar Patrick na cabeça; no
original atirava-se com qualquer tecla. A descrição
cita "screen of your Spectrum" por aparente engano,
mas declara em seguida que o programa foi escrito
para o ZX-81. A página exata não foi localizada no
texto da edição consultado, por isso não é citada).

O slug `snake-bytes` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, título, autora e fonte). A pasta reservada
`the-mountain-in-labour/` foi renomeada para
`snake-bytes/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

Patrick cruza a tela serpenteando, da esquerda para
a direita, com o corpo seguindo a cabeça em onda.
A zarabatana fica embaixo: posicione-a, ajuste a
inclinação e sopre a ervilha para acertar a cabeça
dele. Acerto na cabeça vale +100, mais bônus por
acertar cedo na travessia. Acertar o corpo, perder
a ervilha ou deixar Patrick sair pela direita conta
erro: 3 erros custam uma das 3 vidas. Na metade da
cota vem uma vida extra. Cumprir a cota dá bônus de
+300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — a
  velocidade da cobra muda.
- **B** no título: cota de 8 ou 12 acertos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: no
original atirava-se com qualquer tecla; aqui a
zarabatana anda embaixo com mira e inclinação
ajustável da ervilha, e a travessia é em 16 colunas
com corpo de cinco segmentos. Erro que custa vida,
3 vidas, pontuação, cota com bônus, níveis, pausa
e ajuda no padrão das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** move a zarabatana,
**A/Z** ajusta a inclinação, **M** sopra a ervilha.
Joystick 1: direções movem e inclinam, fogo sopra.
A tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `snake-bytes.wav` / `snake-bytes.cas` | `snake-bytes-basic.wav` / `snake-bytes-basic.cas` |
| RG6 fiel (preto sobre branco) | `snake-bytes-mono.wav` / `snake-bytes-mono.cas` | `snake-bytes-mono-basic.wav` / `snake-bytes-mono-basic.cas` |
| SG6 em blocos | `snake-bytes-sg6.wav` / `snake-bytes-sg6.cas` | `snake-bytes-sg6-basic.wav` / `snake-bytes-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB),
conferidos no `build.sh`:

| Build | BSS_END |
|---|---|
| snake-bytes | $2BF6 |
| snake-bytes-basic | $2DD4 |
| snake-bytes-mono | $2C1B |
| snake-bytes-mono-basic | $2DF9 |
| snake-bytes-sg6 | $2CA2 |
| snake-bytes-sg6-basic | $2E80 |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a
cada varredura e desenho incremental (só a cobra,
a ervilha e a zarabatana que mudam são redesenhadas).
Na CG6: jardim azul, Patrick verde e amarelo,
zarabatana vermelha e ervilha amarela. Na SG6 cada
bloco tem uma cor só, então o placar e os desenhos
são em blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo
verde nas três versões: CG6 88/88, RG6 89/89 (com a
checagem extra de preto sobre branco) e SG6 88/88.
O roteiro cobre título, A nível, B cota, H ajuda,
início no teclado, zarabatana e inclinação nas
quatro direções, Q inerte, piloto que acompanha a
cabeça, posiciona a zarabatana à frente dela e
sopra a ervilha até cumprir a cota (com vida extra
na metade), vitória e bônus, derrota soprando longe
da cabeça no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 12 e joystick 1 (inclusive o baixo
via Q) cumprindo a cota, além de porta de vídeo,
ausência de violação de direção do AY reg7 e
BSS < $4000.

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
`src/snake-bytes.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map`
e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.

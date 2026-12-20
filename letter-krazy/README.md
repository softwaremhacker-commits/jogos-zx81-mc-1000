# Letter Krazy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 262 era **"The Lion in
Love"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a
fábula (o leão apaixonado pela filha do caçador).
Sem edição confirmada, foi feita a troca declarada
por um type-in ZX81 ainda não convertido.

**Substituto: Letter Krazy**, de J Parkins, type-in
ZX81 de 1K publicado em *Sinclair Programs*,
**abril de 1985**, na seção Beginner (corpo da
edição conferido no texto digitalizado: a letra
aparece à direita, anda rapidamente para a esquerda
e apertar a tecla correspondente marca ponto, com
dificuldade 1 ou 2; a página não foi localizada no
OCR da edição). As edições de janeiro a março de
1985 da mesma revista foram conferidas no corpo e
os type-ins ZX81 delas já estavam convertidos ou
tinham título duplicado.

O slug `letter-krazy` estava livre no catálogo, em
`repo/` e em todas as `sequencia-*/` (conferido
antes de fixar, incluindo variantes com e sem
hífen, a grafia `letter-crazy` e a fonte
revista+edição+autor; não há outro Letter Krazy
convertido). A pasta reservada `the-lion-in-love/`
foi renomeada para `letter-krazy/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública
do type-in, com as adaptações declaradas abaixo.

## Como jogar

Uma letra aparece à direita de uma de três pistas e
anda para a esquerda, em direção à parede. Aperte a
tecla igual à letra antes que ela bata na parede:
cada acerto vale 50 pontos mais um bônus pela
posição (quanto mais à direita, maior). Tecla
errada custa 25 pontos; se a letra bater na parede,
você perde uma vida (são 3) e vem uma letra nova.
Na metade da cota a letra acelera. Cumprir a cota
dá bônus de +300, mais +100 por vida restante. A
letra Q não entra no sorteio, pois é inerte no
teclado.

- **A** no título: nível (fácil/normal/difícil) —
  a letra anda mais depressa.
- **B** no título: cota de 12 ou 20 letras.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: as
três pistas, a parede com vidas, o bônus de
posição, o custo da tecla errada, a cota de letras
com bônus, a aceleração na metade da cota, os
níveis, a pausa e a ajuda no padrão das conversões;
e, para o joystick 1, um seletor de letras na parte
de baixo da tela (esquerda/direita move, fogo
confirma a letra selecionada).

Controles: quem começa escolhe o controle e não se
mistura. Teclado: a tecla da própria letra. Joystick
1: esquerda/direita move o seletor, fogo confirma.
A tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `letter-krazy.wav` / `letter-krazy.cas` | `letter-krazy-basic.wav` / `letter-krazy-basic.cas` |
| RG6 fiel (preto sobre branco) | `letter-krazy-mono.wav` / `letter-krazy-mono.cas` | `letter-krazy-mono-basic.wav` / `letter-krazy-mono-basic.cas` |
| SG6 em blocos | `letter-krazy-sg6.wav` / `letter-krazy-sg6.cas` | `letter-krazy-sg6-basic.wav` / `letter-krazy-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| letter-krazy | $2790 |
| letter-krazy-basic | $296E |
| letter-krazy-mono | $27B8 |
| letter-krazy-mono-basic | $2996 |
| letter-krazy-sg6 | $28BE |
| letter-krazy-sg6-basic | $2A9C |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só a letra, o
seletor e o placar que mudam são redesenhados). Na
CG6: fundo verde, letra em caixa vermelha com a
letra amarela, textos amarelos, parede vermelha,
pistas azuis e seletor amarelo com a letra escolhida
em vermelho. Na SG6 a cor é por bloco 2×3, então a
letra é amarela sobre fundo preto, sem caixa atrás,
e o placar é em blocos semigrafados.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 85/85, RG6 86/86 (com a checagem
extra de preto sobre branco) e SG6 85/85. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, letra lançada à direita em pista válida e
sem Q no sorteio, Q inerte, tecla errada custando
sem acertar, piloto que aperta a tecla da letra até
cumprir a cota (com metade da cota), vitória e
bônus, derrota parado no difícil até zerar as vidas
(letra batendo na parede), pausa com ENTER/R/T,
cota 20 e joystick 1 (seletor, inclusive o baixo via
Q) cumprindo a cota, além de porta de vídeo,
ausência de violação de direção do AY reg7 e
BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80;
não prova carga de fita, som, teclado/joystick físicos
nem temporização em hardware real. Ressalvas: a SG6 é
global (não mistura texto e blocos célula a célula) e o
EMU1000 não renderiza SG6; as fitas foram geradas com
`-Cz--fast`, e para hardware real pode ser preciso
recompilar sem essa opção. O comportamento é descrito
de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/letter-krazy.c`, `tests/smoke_z80.py`, 6 previews
e, por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.

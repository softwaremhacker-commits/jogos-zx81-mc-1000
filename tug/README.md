# Tug — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 264 era **"The Miller, His Son
and Their Ass"** (fábula de Esopo). Nas buscas não
apareceu edição ZX81/TS1000 confirmada desse título —
só a fábula. Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Tug**, de Peter Brett, type-in ZX81 1K
publicado em *Sinclair Programs*, **julho/agosto de
1982, p. 37** (corpo da edição conferido). Na descrição
pública, o objetivo é marcar o máximo possível antes
que uma linha, avançando da direita para a esquerda,
chegue ao fim da tela: para segurar a linha é preciso
repetir o número sorteado que aparece na tela, e cada
resposta errada deixa a linha avançar. Eram 9 níveis de
habilidade, com o 9 sendo o mais fácil.

O slug `tug` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen, título, autor e
fonte). A pasta reservada
`the-miller-his-son-and-their-ass/` foi renomeada para
`tug/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Um dígito grande sorteado aparece no centro da tela, com
uma barra de tempo no topo. Aperte a tecla do mesmo
número antes que a barra acabe: acerto vale +100, mais
bônus pela rapidez, e surge outro dígito. Errar o número
ou demorar demais faz a corda avançar um passo para a
esquerda, rumo à bandeira; se ela chegar ao fim (20
passos), custa uma das 3 vidas e a corda volta ao
começo. Na metade da cota vem uma vida extra. Cumprir a
cota dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — muda o
  tempo para responder cada dígito.
- **B** no título: cota de 15 ou 25 acertos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: dígito
grande desenhado na tela com barra de tempo, erro ou
demora avançando a corda 20 passos até custar 1 das 3
vidas, pontuação com bônus de rapidez, cota com bônus,
3 níveis no padrão das conversões no lugar dos 9 do
original, pausa e ajuda.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: aperte diretamente a tecla do número
(**0** a **9**). Joystick 1: esquerda/direita gira a
escolha na fileira de dígitos e o fogo confirma. A tecla
**Q** é inerte no teclado, pois é o "baixo" do joystick
1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tug.wav` / `tug.cas` | `tug-basic.wav` / `tug-basic.cas` |
| RG6 fiel (preto sobre branco) | `tug-mono.wav` / `tug-mono.cas` | `tug-mono-basic.wav` / `tug-mono-basic.cas` |
| SG6 em blocos | `tug-sg6.wav` / `tug-sg6.cas` | `tug-sg6-basic.wav` / `tug-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| tug | $29B0 |
| tug-basic | $2B8E |
| tug-mono | $29D5 |
| tug-mono-basic | $2BB3 |
| tug-sg6 | $2A7E |
| tug-sg6-basic | $2C5C |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só o que muda é
redesenhado; a barra de tempo é a única faixa atualizada
durante a espera). Na CG6: fundo azul, dígito e corda em
vermelho e amarelo, textos amarelos. Na SG6 cada bloco
tem uma cor só, então o placar e os desenhos são em
blocos semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 93/93, RG6 94/94 (com a checagem
extra de preto sobre branco) e SG6 93/93. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, acerto apertando a tecla do dígito alvo, Q
inerte, erro avançando a corda, piloto que repete o
número até cumprir a cota (com vida extra na metade),
vitória e bônus, demora no difícil avançando a corda,
derrota errando de propósito até a corda chegar ao fim
e zerar as vidas, pausa com ENTER/R/T, cota 25 e
joystick 1 (girando a escolha com a direita, baixo via
Q e fogo confirmando) cumprindo a cota, além de porta de
vídeo, ausência de violação de direção do AY reg7 e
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
`src/tug.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.

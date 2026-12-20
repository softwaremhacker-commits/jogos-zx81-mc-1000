# 1K Invaders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 254 era **"The Young Man and the
Swallow"** (fábula de Esopo). Nas buscas não apareceu edição
ZX81/TS1000 confirmada desse título — só a fábula (o jovem
vende o manto ao ver uma andorinha precoce e o frio volta;
uma andorinha não faz verão). Sem edição confirmada, foi
feita a troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: 1K Invaders**, de **G Brooks**, type-in para
**1K ZX-81** publicado em *Sinclair Programs*, **maio de
1983, p. 38** (seção ZX-81 do sumário, conferido no corpo da
edição, que o apresenta como jogo para o 1K ZX-81). A
descrição pública da revista diz, em resumo: os invasores vêm
vindo; você é o defensor condenado da Terra, atirando
bravamente contra o poder esmagador dos venenosos venusianos;
eles são imparáveis, mas você está decidido a encher o céu
de carcaças fumegantes; move-se para a esquerda e a direita
com 5 e 8 e atira os raios de nêutrons com 0.

Candidato descartado da mesma edição: 1K Link (p. 29) é o
Link 4 já convertido; os demais type-ins ZX81 da edição já
constam do catálogo.

O slug `1k-invaders` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página). A pasta reservada
`the-young-man-and-the-swallow/` foi renomeada para
`1k-invaders/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

Você é o canhão amarelo na fileira de baixo de um campo de
16×9. Os venusianos vermelhos surgem um a um no topo e
descem, balançando de lado às vezes. Alinhe o canhão sob um
deles e atire o raio de nêutrons (um por vez): abate comum
vale +100 e o venusiano dourado (1 em 6) vale +300. Se um
venusiano pousar, perde uma vida (são 3) e o campo limpa,
mas os abates ficam.

Abata até cumprir a cota. Na metade da cota os venusianos
descem e surgem mais rápido, e a cada 5 abates a descida
acelera um pouco. Cumprir a cota dá bônus de +300, mais +100
por vida restante.

- **A** no título: nível (fácil/normal/difícil) — venusianos
  surgem e descem mais rápido no nível alto.
- **B** no título: cota de 15 ou 25 abates.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original de 1K: o campo
vira 16×9 com o canhão na fileira de baixo; os venusianos
surgem um a um, descem balançando e pousar custa uma vida,
com o campo limpo na sequência; um raio por vez, abate comum
+100, venusiano dourado +300, cota de abates, metade da cota
acelerando, vidas, níveis, pausa, ajuda e bônus seguem o
padrão das conversões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** esquerda/direita, **M** raio. Joystick 1:
esquerda/direita e fogo (raio). A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1; A/Z e cima/baixo do
joystick não movem o canhão. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `1k-invaders.wav` / `1k-invaders.cas` | `1k-invaders-basic.wav` / `1k-invaders-basic.cas` |
| RG6 fiel (preto sobre branco) | `1k-invaders-mono.wav` / `1k-invaders-mono.cas` | `1k-invaders-mono-basic.wav` / `1k-invaders-mono-basic.cas` |
| SG6 em blocos | `1k-invaders-sg6.wav` / `1k-invaders-sg6.cas` | `1k-invaders-sg6-basic.wav` / `1k-invaders-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| 1k-invaders | $2D42 |
| 1k-invaders-basic | $2F20 |
| 1k-invaders-mono | $2D64 |
| 1k-invaders-mono-basic | $2F42 |
| 1k-invaders-sg6 | $2E3A |
| 1k-invaders-sg6-basic | $3018 |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado
direta via AY-3-8910 com reg7 reescrito a cada varredura e
desenho incremental (só as células que mudam são
redesenhadas). Na CG6: fundo azul, canhão e textos amarelos,
venusianos vermelhos, dourado amarelo e raio verde. Na SG6
cada bloco tem uma cor só, então o placar e os desenhos são
em blocos semigrafados.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas
três versões: CG6 90/90, RG6 91/91 (com a checagem extra de
preto sobre branco) e SG6 90/90. O roteiro cobre título, A
nível, B cota, H ajuda, início no teclado, Q inerte,
movimentos O/P, A/Z sem mover o canhão, raio, venusiano
surgindo e descendo, piloto mirando no venusiano mais baixo
até cumprir a cota (com metade da cota), vitória e bônus,
derrota parado no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 25 e joystick 1 (inclusive o baixo via Q,
sem descer o canhão) cumprindo a cota, além de porta de
vídeo, ausência de violação de direção do AY reg7 e BSS <
$4000.

O smoke prova comportamento e desenho em simulação Z80; não
prova carga de fita, som, teclado/joystick físicos nem
temporização em hardware real. Ressalvas: a SG6 é global (não
mistura texto e blocos célula a célula) e o EMU1000 não
renderiza SG6; as fitas foram geradas com `-Cz--fast`, e para
hardware real pode ser preciso recompilar sem essa opção. O
comportamento é descrito de forma neutra, sem afirmação de
teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/1k-invaders.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.

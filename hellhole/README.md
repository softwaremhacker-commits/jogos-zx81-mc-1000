# Hellhole — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 256 era **"The Crab and the Fox"**
(fábula de Esopo). Nas buscas não apareceu edição ZX81/TS1000
confirmada desse título — só a fábula (o caranguejo deixa a
praia, vai ao prado e a raposa o come). Sem edição confirmada,
foi feita a troca declarada por um type-in ZX81 ainda não
convertido.

**Substituto: Hellhole**, de Nicholas Phillips, type-in ZX81
16K publicado em *Sinclair Programs*, **setembro de 1985**
(página não localizada; título grafado "HELLHOLE" no
cabeçalho da revista, confirmado no corpo da edição).
Descrição pública da revista: Fred, o Destemido, encurralou
Tom, o Terror, no Hell Hole e entra na caverna com 500 pontos
de poder, apostando poder nos combates contra os monstros
guardiões por pontos de tesouro, com o baú de tesouro atrás
de Tom.

Candidatos descartados por serem do Spectrum no corpo da
edição, apesar do sumário: Card Gambit (*Sinclair Programs*,
dezembro de 1983, p. 72, Spectrum 48K), Mole Attack, Cavern
Blaster e Ghost Monster (idem, agosto de 1984, Spectrum 16K)
e Tree Eaters (idem, janeiro de 1984, p. 29, Spectrum 16K).
Applejack (idem, abril de 1984, p. 50) já foi convertido como
Apple Jack, e Jail Break (idem, fevereiro de 1984, p. 61) como
Jailbreak.

O slug `hellhole` estava livre no catálogo, em `repo/` e em
todas as `sequencia-*/` (conferido antes de fixar, incluindo
variantes com e sem hífen, a grafia "Hell Hole" e a fonte
revista+edição; `othello-zx81` é outro jogo). A pasta
reservada `the-crab-and-the-fox/` foi renomeada para
`hellhole/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Você é Fred, o Destemido, na caverna do Hell Hole (arena
16×9, Fred na fileira de baixo, poder inicial de 500
anunciado na abertura). Baús de tesouro descem em sua
direção, ladeados por tochas: alinhe com o baú para abri-lo
— vale 50 pontos, mais 25 na aposta alta ou 10 na aposta
normal. Passar fora do baú custa uma vida (são 3). Demônios
e esqueletos também descem: desviar vale 10 pontos, ser pego
custa uma vida, e a espada mata o monstro da sua coluna nas
fileiras 4 a 7, valendo 75 na aposta alta, 50 na normal e 25
na guarda, com recarga entre golpes. Na metade da cota a
descida acelera e Tom, o Terror, desce uma vez: espada nele
vale 300, esquivar vale 50 e ser pego custa uma vida.
Cumprir a cota dá bônus de +300, mais +100 por vida restante.

- **A** no título: nível (fácil/normal/difícil) — descida mais
  rápida e surgimento mais frequente.
- **B** no título: cota de 8 ou 12 baús.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R recomeça,
  T volta ao título).

Adaptações declaradas em relação ao original: a caverna vira
arena de células com baús, demônios e esqueletos descendo em
direção a Fred; a aposta de pontos de poder vira a postura de
aposta (alta acelera os monstros e paga mais, guarda segura
e paga menos); Tom desce uma vez na metade da cota; a
pontuação de tesouro, a cota com bônus, vidas, níveis, pausa
e ajuda seguem o padrão das conversões.

Controles: quem começa escolhe o controle e não se mistura.
Teclado: **O/P** anda para esquerda/direita, **A/Z** muda a
aposta (alta/guarda), **M** usa a espada. Joystick 1:
esquerda/direita anda, cima/baixo muda a aposta, fogo usa a
espada. A tecla **Q** é inerte no teclado, pois é o "baixo"
do joystick 1. Textos em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita principal
(gaming/TLOAD) e fita reserva (BASIC, LOAD+RUN): 6 builds, 12
fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hellhole.wav` / `hellhole.cas` | `hellhole-basic.wav` / `hellhole-basic.cas` |
| RG6 fiel (preto sobre branco) | `hellhole-mono.wav` / `hellhole-mono.cas` | `hellhole-mono-basic.wav` / `hellhole-mono-basic.cas` |
| SG6 em blocos | `hellhole-sg6.wav` / `hellhole-sg6.cas` | `hellhole-sg6-basic.wav` / `hellhole-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos no
`build.sh`:

| Build | BSS_END |
|---|---|
| hellhole | $392D |
| hellhole-basic | $3B0B |
| hellhole-mono | $3957 |
| hellhole-mono-basic | $3B35 |
| hellhole-sg6 | $37BC |
| hellhole-sg6-basic | $399A |

Modo de jogo (gaming mode), IRQ própria, matriz de teclado
direta via AY-3-8910 com reg7 reescrito a cada varredura e
desenho incremental (só as células que mudam são redesenhadas).
Na CG6: caverna azul, Fred e paredes verdes, textos e baú
amarelos, demônio e Tom vermelhos. Na SG6 cada bloco tem
uma cor só, então o placar e os desenhos são em blocos
semigrafados sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde nas
três versões: CG6 93/93, RG6 94/94 (com a checagem extra de
preto sobre branco) e SG6 93/93. O roteiro cobre título, A
nível, B cota, H ajuda, início no teclado, Q inerte, andar
O/P, aposta A/Z, espada M, descida avançando, piloto
alinhando com os baús, desviando dos monstros e usando a
espada neles (com mortos contados e o Tom surgindo na metade
da cota) até cumprir a cota, vitória e bônus, derrota parado
no difícil até zerar as vidas, pausa com ENTER/R/T, cota 12 e
joystick 1 (inclusive o baixo via Q) cumprindo a cota, além
de porta de vídeo, ausência de violação de direção do AY reg7
e BSS < $4000.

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
`src/hellhole.c`, `tests/smoke_z80.py`, 6 previews e, por
build (6), executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos.

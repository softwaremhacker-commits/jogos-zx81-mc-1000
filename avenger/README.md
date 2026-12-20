# Avenger — CCE MC-1000

**Troca declarada.** O jogo pedido era *Lunar Jetman*,
mas não se confirmou edição ZX81 dele nas descrições
públicas: *Lunar Jetman* (Ultimate Play The Game,
1983) saiu para ZX Spectrum 48K e depois BBC Micro,
sem ZX81 nas listas de plataformas. No lugar entrou
**Avenger**, da Abacus Programs (ZX81 16K, 1982;
também Spectrum 16K). As resenhas da época o
descrevem como um Scramble sobre terreno montanhoso:
bombas e lasers contra o solo, mísseis guiados que
só são destruídos por bombas, fábricas e bases de
mísseis que caem com as duas armas, reator atômico
cuja explosão pode matar, interceptores que atacam
de todas as direções e só caem com laser, nave que
aguenta cinco impactos (impacto de míssil conta
dois), cinco níveis de dificuldade — no mais alto,
mais rápido, mais mísseis e interceptores e laser
mais curto — e vitória no planeta ao passar de
5.000 pontos. Não havia pasta `avenger` entre os 180
jogos já convertidos (sequências 01–45) nem entre os
outros da sequência 46 (Chuckie Egg, Atic Atac,
Bruce Lee), conferido em
`jogos-zx81-mc1000-github/repo/`.

Conversão homebrew em implementação original a partir
dessas descrições públicas. Nenhuma ROM foi baixada e
nenhum código ou desenho original foi copiado — a
nave, o terreno e as instalações são desenhados pelo
próprio programa.

Preparado por Marcelo Coelho Silva.

Sequência 46 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

No título, **D** escolhe o nível (1–5), **H** abre a
ajuda, **M**/espaço/ENTER começam pelo teclado e o
**fogo** do joystick começa no modo joystick — quem
começa escolhe o controle, sem misturar no meio (o
**Q** é o baixo do joystick 1).

Você voa sobre as montanhas de um planeta alienígena
enquanto as instalações passam pelo solo. Guie a nave
com **5/8/7/6** ou as direções do joystick, dispare o
**laser** para a frente com **M**/espaço e solte
**bombas** com **B** ou **N** — no joystick, o fogo
faz as duas coisas. Destrua **fábricas** (100 pontos),
**bases de mísseis** (150), **reatores atômicos**
(300), **plataformas de interceptores** (200) e
**bases de suprimento** (50 e restaura um escudo).
As bases lançam **mísseis guiados**, que perseguem a
nave e **só caem com bomba** (+150); as plataformas
lançam **interceptores**, que atacam pelo ar e **só
caem com laser** (+200). A nave tem **cinco escudos**:
míssel e explosão de reator próximo tiram dois,
interceptor e batida em instalação tiram um. Sem
escudos, perde-se uma das **cinco naves**. Passar de
**5.000 pontos num planeta** vence o planeta, restaura
os escudos e sobe o nível; vencer o planeta do nível
5 ganha o jogo. Nos níveis altos as instalações
passam mais depressa, surgem e lançam inimigos com
mais frequência, os interceptores voam mais rápido e
o laser encurta. Os pontos vão espelhados nas
variáveis de placar do modo de jogo. **P** pausa no
teclado, **fogo+baixo** pausa no joystick, **A**
encerra e **X** volta ao título (só no teclado).

Adaptações declaradas desta conversão: o terreno é
fixo e são as instalações que passam (rolagem
simulada), a base de suprimento restaurar um escudo,
os valores de pontos de cada alvo, as cinco naves com
cinco escudos cada (as descrições citam cinco
impactos e a quinta nave), o fogo do joystick
disparar laser e bomba juntos, interceptores também
surgirem pelo ar, a vitória final ao vencer o planeta
do nível 5 e as velocidades são valores próprios
desta conversão, pois as descrições públicas fixam o
voo sobre montanhas, as duas armas, os tipos de
instalação, o míssil só cair com bomba, o interceptor
só cair com laser, os cinco impactos, os cinco níveis
e a meta de 5.000 pontos, mas não as tabelas
numéricas completas.

## Versões e fitas

Três versões do mesmo fonte (`src/avenger.c`, z88dk
`+mc1000`, modo de jogo, IRQ própria, matriz de
teclado direta pelo AY com o registrador 7 reescrito
a cada varredura, desenho incremental), cada uma com
a fita principal de modo de jogo (**TLOAD**) e a
alternativa BASIC (**LOAD** + **RUN**), em WAV e CAS
gerados com `-Cz--fast` (para emulador; em hardware
real, regrave sem o `--fast`):

| versão | modo | gaming (TLOAD) | BASIC (LOAD+RUN) |
|---|---|---|---|
| colorida | CG6 128×192, 4 cores (`$80=$98`) | `avenger` — 14.869 bytes, BSS `$3B15` | `avenger-basic` — 14.622 bytes, BSS `$3CF3` |
| fiel | RG6/HGR monocromática 256×192 (`$80=$9E`) | `avenger-mono` — 14.910 bytes, BSS `$3B3E` | `avenger-mono-basic` — 14.663 bytes, BSS `$3D1C` |
| blocos | SG6 64×48 (`$80=$60`) | `avenger-sg6` — 15.344 bytes, BSS `$3CF0` | `avenger-sg6-basic` — 15.097 bytes, BSS `$3ECE` |

Limite duro de 16 KB respeitado: BSS abaixo de
`$4000` nos seis builds, conferido pelo `build.sh`.
Na versão colorida a nave é amarela sobre o céu azul,
o terreno verde e as instalações vermelhas com
detalhes amarelos; na fiel tudo é preto sobre branco.
Na versão SG6 o pino A/S é global — não há mistura de
texto com blocos, então os textos vão em letras de
bloco e o placar é encurtado; como a cor SG6 é por
bloco de 2×3 elementos, a nave e as instalações podem
tingir os elementos vizinhos do mesmo bloco. O
EMU1000 não renderiza SG6. Para carregar: monte o WAV
da versão escolhida, rebobine, digite `TLOAD` (ou
`LOAD` e depois `RUN`, na fita BASIC) e dê play na
fita.

## Testes

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões, na matriz de teclado simulada: título com a
nave e as instalações, ajuda, **D** girando os níveis
1–5 e voltando, início pelo teclado com cinco naves e
cinco escudos, movimento nas quatro direções, laser
destruindo interceptor e **não** destruindo míssil, o
míssel guiado atingindo e tirando dois escudos, bomba
destruindo míssil e fábrica, base de suprimento
restaurando escudo, reator explodindo perto tirando
dois escudos, base de mísseis e plataforma lançando
seus inimigos, nova instalação surgindo, passar de
5.000 pontos vencendo o planeta e subindo o nível,
vencer o planeta do nível 5 ganhando o jogo, **M**
jogando de novo, pausa com **P** congelando e
retomando, **X** para o título, **A** encerrando, a
perda da última nave encerrando e, em seguida, o modo
joystick (fogo começa, I/Q/Y/1 movem nas quatro
direções, fogo dispara laser e solta bomba,
fogo+baixo pausa e retoma). Resultado: **41/41
verificações nas três versões**, sem violação de
direção do AY. Os previews (`preview*.png`, título e
jogo das três versões) foram gerados pelo próprio
smoke e conferidos visualmente.

O que o smoke não prova: carregamento real da fita,
cores exatas, ritmo e leitura do teclado/joystick no
MAME4droid ou no hardware — isso só o teste no
aparelho confirma.

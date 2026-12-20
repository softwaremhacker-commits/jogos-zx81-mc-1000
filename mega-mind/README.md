# Mega Mind — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

## Original (troca declarada)

O cogitado **Mother May I** (brincadeira de rua de pedir
permissão para avançar) não tem edição ZX81/TS1000
confirmada nas buscas (NVG/WOS, INDEX TSLIB/NVG, Sinclair
Library, Timex/Sinclair Computers, zx81stuff) — só a
brincadeira tradicional e versões modernas de outras
plataformas. Substituto: **Mega Mind**, da Orbyte Software
para TS1000/ZX81 16K, resenhado na *Timex Sinclair User*
(1983) ao lado de The Nowotnik Puzzle e The Cube Game. Na
descrição pública, o jogador adivinha quais formas —
pintadas de preto, cinza e branco de dois jeitos — estão
em quais posições; o computador diz quantas estão certas
no lugar, quantas estão certas fora do lugar e quantas
são as formas erradas, em níveis de 1 (mais fácil) a 5
(mais difícil). Slug `mega-mind` conferido livre no
catálogo, no `repo/` e na sequência 134 antes de fixar e
antes de escrever (a pasta reservada `mother-may-i/` foi
renomeada). Recriação original das regras públicas, sem
ROM, código, arte ou textos copiados. É distinto do
Mastermind numérico e do Word Mastermind já convertidos:
aqui o código é de formas desenhadas.

## Mecânica

Código secreto de 4 formas. O nível (opção **A**, 1–5)
manda no repertório: nível 1 sorteia entre 4 formas,
nível 2 entre 5, nível 3 entre 6, níveis 4 e 5 entre 7 —
e nos níveis 4–5 a forma pode repetir no código (nos
demais, as 4 são distintas). Formas: círculo, quadrado,
triângulo, cruz, losango, estrela e coração, desenhadas
nesta conversão. Cada palpite confirmado entra no
histórico com pinos: pino cheio = forma certa no lugar,
pino oco = forma certa fora do lugar; o resto errou (o
placar também escreve "LUGAR n FORA m"). Quebrar o código
vale (tentativas restantes + 1) × 100 × nível pontos;
acabar as tentativas ou desistir revela o código.

Opções no título: **A** nível (1–5), **Z** tentativas
(10/12/8), **2** som ligado/desligado, **H** ajuda,
**M**/ENTER joga no teclado, fogo do joystick 1 joga no
joystick. No jogo: **O/P** muda a posição, **A/Z** troca
a forma da posição, **1–7** põe a forma direto e avança,
**M** confirma a linha (joystick: esquerda/direita
posição, cima/baixo forma, fogo confirma), **D** desiste
e revela, **:** pausa. Teclado e joystick não se
misturam; **Q** é o baixo do joystick 1, não é tecla de
movimento.

Adaptações declaradas: das descrições públicas sobrevivem
formas com sombreado, retorno em três contagens e níveis
1–5; o repertório de 7 formas desenhadas (em vez do
preto/cinza/branco do original monocromático), código de
4 posições, repetição só nos níveis 4–5, tentativas
10/12/8, pinos cheio/oco, histórico na tela e pontuação
são desta conversão para dar partida completa.

## Versões e builds

Três versões, cada uma com fita principal (modo de jogo,
`TLOAD`) e reserva BASIC (`LOAD` + `RUN`): 6 builds,
12 fitas WAV/CAS.

- CG6 colorida: `mega-mind` (+ `-basic`)
- RG6 fiel monocromática, pretas sobre branco:
  `mega-mind-mono` (+ `-mono-basic`)
- SG6 em blocos (tela toda em blocos; no MC-1000 o
  SG4/SG6 é global via porta $80, sem mistura
  texto+blocos célula a célula; placar em letras de bloco):
  `mega-mind-sg6` (+ `-sg6-basic`)

`./build.sh` recompila os seis com o z88dk `+mc1000`
(toolchain local do Freeway) e confere BSS_END < $4000
(cabe em 16 KB) em todos:

| build | BSS_END |
|---|---|
| mega-mind | $2728 |
| mega-mind-basic | $2906 |
| mega-mind-mono | $274A |
| mega-mind-mono-basic | $2928 |
| mega-mind-sg6 | $28D2 |
| mega-mind-sg6-basic | $2AB0 |

Modo de jogo, desenho incremental sem flicker, teclado
direto da matriz AY (reg7 reescrito a cada varredura),
textos em pt-BR sem acentos. Previews: `preview.png`,
`preview-mono.png`, `preview-sg6.png` e os três
`preview-title*.png`, conferidos visualmente (mono preto
sobre branco; SG6 em blocos com formas e pinos visíveis).

## Smoke

`tests/smoke_z80.py` (sem pokes, mesmo roteiro nas três
versões): **36/36** em CG6, **36/36** em RG6 e **36/36**
em SG6 — opções do título (nível, tentativas, som),
ajuda, cursor e troca de forma, palpite errado com
retorno lugar/fora conferido contra o cálculo do teste,
código certo digitado e vitória com pontos, nova partida,
pausa, desistência com revelação, volta ao título e
joystick 1 montando e confirmando o código (Q = baixo),
sem violação de direção do AY reg7.

O smoke não prova: carga de fita, cores exatas, ritmo e
leitura de teclado/joystick no MAME4droid real são teste
de Marcelo; a versão SG6 não tem teste em hardware e o
EMU1000 não renderiza SG6. O caminho de tentativas
esgotadas não é exercitado pelo smoke, que vence e
desiste; ele segue a mesma revelação da desistência.

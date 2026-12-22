# Polar Lines — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 546 da frente ZX 81 - MC 1000. Jogo de mira polar:
gire o ângulo, ajuste o raio R e trace a linha até a estrela —
o fim da linha vira a nova origem, como no original.

## Origem e troca declarada

O cogitado da sequência era **Sheridanmen Apprentice Rat**, sem
edição ZX81/TS1000 confirmada nas buscas. Pela regra da frente,
foi convertido um type-in ZX81 confirmado ainda não convertido,
com a troca declarada aqui e no cabeçalho do fonte:

- **Polar Lines**, de Christopher D. Marsh, type-in ZX81/TS1000
  na coluna *Just for Fun* da revista *SYNC*, vol. 4, nº 2,
  março/abril de 1984, pp. 10–12. O corpo da edição foi
  conferido: entra-se o ponto de partida, o comprimento R e o
  ângulo THETA, a linha é traçada no plano de eixos e onde ela
  termina vira o novo ponto de partida. Não é Spectrum nem ZX80
  (a coluna traz as versões ZX81/TS1000).
- Anti-duplicado rigoroso de título, slug e variantes com/sem
  hífen (`polar-lines` livre) e de fonte+edição+página no
  `CATALOGO-ZX81.md`, no `repo/` e em todas as `sequencia-*/`.
  Títulos próximos já convertidos são distintos em fonte e
  mecânica (Polaris é outro jogo).
- Candidatos descartados por já convertidos, vários da mesma
  edição da SYNC: ZX Maze, Meteors, Knight's Tour, Parcle,
  Boule, The Circle Game, An Assortment of Sorts, Faster Random
  Numbers, The Anatomy of a Program Line, The Array Advantage
  e ZX/TS ROM and RAM Addressing.
- A pasta reservada `cogitado-sheridanmen-apprentice-rat/` foi
  renomeada para `polar-lines/` só depois de confirmar o
  destino livre, sem colisão com as pastas paralelas da
  sequência.
- Sem ROM, código, arte ou listagem copiados; a mecânica foi
  recriada a partir do corpo da edição, com as adaptações
  abaixo.

## Como jogar

- Você é o quadrado de origem no plano de eixos; a estrela é o
  alvo. O painel mostra ângulo (ANG), raio (R), tempo (T) e
  quantos traços restam.
- **O/P** gira o ângulo, **A/Z** muda o raio R e **M** traça a
  linha. No joystick 1: esquerda/direita gira, cima/baixo muda
  o raio e o fogo traça. Quem começa escolhe o controle, sem
  misturar; **Q é inerte no teclado** (é o "baixo" do joystick
  1).
- Se o fim da linha cair dentro da tolerância da estrela, é
  acerto: 100 pontos, mais 20 por traço restante e bônus pelo
  tempo. Errar gasta um traço — e o fim da linha vira a nova
  origem mesmo assim, como no original, então a próxima mira
  parte de onde você parou.
- Ficar sem traços ou sem tempo custa uma vida e um alvo novo
  aparece. São 3 vidas.
- **A** no título: nível fácil/normal/difícil — passo do
  ângulo 15°/10°/5°, tolerância 4/3/2, traços 5/4/3, tempo
  60/45/30 s e mira fantasma (o fim previsto) só no fácil. O
  alvo sempre nasce na grade de mira do nível, então a solução
  exata existe.
- **B** no título: cota de **4 ou 6 alvos**. Na metade da cota
  ganha uma vida extra; cumprir a cota rende bônus de 300 mais
  100 por vida restante.
- **H** ajuda. **ESPAÇO** pausa: ENTER volta, R recomeça, T
  título.
- Textos em pt-BR sem acentos.

## Adaptações declaradas

O original é uma demonstração de desenho de linhas polares sem
objetivo. Nesta conversão ele vira jogo de mira em tempo real:
alvo, traços e tempo por nível, cota de 4/6 alvos, vidas,
pontos e bônus, mantendo a regra central do original — o fim
de cada linha é o começo da próxima. Desenho, fonte 3x5 e sons
são próprios do conjunto MC-1000.

## Versões e fitas

Mesmo fonte C (`src/polar-lines.c`), três versões, cada uma com
build gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12
fitas WAV/CAS, com `.bin` e `.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `polar-lines` | `polar-lines-basic` |
| RG6 fiel preto sobre branco (`-DMONO`) | `polar-lines-mono` | `polar-lines-mono-basic` |
| SG6 em blocos (`-DSG6`) | `polar-lines-sg6` | `polar-lines-sg6-basic` |

## Técnica

- z88dk `+mc1000`, `-Cz--audio -Cz--fast`, máquina de 16 KB.
- Modo de jogo (gaming mode), IRQ própria, matriz de teclado
  direta via AY-3-8910 com registrador 7 reescrito a cada
  varredura.
- Desenho incremental: a arena só é redesenhada quando muda
  (ângulo, raio, linha traçada, alvo); placar e linhas de
  informação só quando o conteúdo muda. Na SG6 o placar também
  é em blocos.
- `BSS_END` dos 6 builds, todos abaixo de `$4000`:
  CG6 gaming `$3017`, CG6 BASIC `$31F5`, RG6 gaming `$303C`,
  RG6 BASIC `$321A`, SG6 gaming `$312F`, SG6 BASIC `$330D`.

## Previews e smoke

6 previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py`, sem pokes, com piloto que calcula
o ângulo e o raio exatos até a estrela a partir da origem e do
alvo, joga pelo teclado até cumprir a cota, joga pelo
joystick, testa erro com gasto de traço, derrota gastando os
tracos, pausa ENTER/R/T, Q inerte, vida extra na metade e
bônus:

- CG6: **90/90**
- RG6: **91/91** (checagem extra preto sobre branco)
- SG6: **90/90**

## Ressalvas

- SG6 é tela cheia em blocos; o texto do painel é em blocos
  3x3, legível mas grosseiro, como no restante do conjunto.
- As fitas usam `-Cz--fast`; em hardware real, se a carga
  falhar, usar a reserva BASIC ou regravar em velocidade
  normal.
- Pasta final com 40 itens, sem `__pycache__`.

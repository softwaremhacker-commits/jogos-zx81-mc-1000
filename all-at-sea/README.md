# All at Sea — ZX81 → MC-1000 (sequência 341)

Preparado por Marcelo Coelho Silva.

Simulação de volta ao mundo a vela para o CCE MC-1000: mapa-múndi em
grade 20×10, rota de 6 portos em ordem, dias, mantimentos, casco,
pesca, tempestades à deriva e recifes junto à costa. Cota de 2 ou 3
voltas completas ao mundo.

## Origem e troca declarada

- Cogitado da sequência: a fábula de Esopo **"The Dog and the Bear"**.
  Não foi localizada edição ZX81/TS1000 confirmada do cogitado (é
  fábula, sem jogo ZX81 conhecido), portanto vale a regra de troca.
- Substituto convertido: **All at Sea**, type-in ZX81 de
  **Eric Hutchinson**, revista ***ZX Computing***, edição de
  **abril/maio de 1984**, página **124**. A descrição pública da
  edição apresenta o programa como velejar ao redor do mundo no
  conforto de casa, uma simulação fascinante para o ZX81; o índice
  de type-ins da revista registra o programa como ZX81, educacional,
  em BASIC.
- Anti-duplicado: título e slug `all-at-sea` livres no catálogo, em
  `repo/` e em todas as `sequencia-*/` quando conferidos. Descartados
  na triagem, entre outros: Horse Race (sequência 113), Micromouse
  (equivalente ao Micro-Mouse da sequência 298), Ganeymede II (já
  convertido como Xylenium Search, sequência 271), One Armed Bandit
  (o corpo da edição indica versão ZX80, não ZX81) e Burglars
  (reivindicado por outro conversor da mesma sequência; abandonado
  sem tocar no trabalho alheio). A pasta reservada foi renomeada para
  `all-at-sea` só após confirmar o destino livre.
- Nenhuma ROM, código, arte ou listagem foi copiada. A mecânica foi
  recriada do título e da descrição pública, com as adaptações
  declaradas abaixo; o OCR acessível da edição não permitiu recuperar
  detalhes finos do programa original.

## Como jogar

- Título: **A** alterna o nível, **B** alterna a cota (2 ou 3
  voltas), **H** abre a ajuda. ENTER/M/ESPAÇO começa no teclado; uma
  tecla do joystick 1 começa no joystick. Quem começa escolhe o
  controle, sem misturar.
- Teclado: **O/P/A/Z** veleja casa a casa, **M** pesca. **Q** é
  inerte no teclado. Joystick 1: direções velejam, fogo pesca.
- Rota em ordem, saindo de Lisboa e voltando a Lisboa para fechar a
  volta: **Lisboa → Recife → Cabo → Bombaim → Sydney → Honolulu →
  Lisboa**. O porto alvo aparece em amarelo e o HUD mostra "RUMO
  <porto>", dias (D), mantimentos (M) e casco (C).
- Cada casa velejada custa 1 dia e 1 mantimento e vale 1 ponto.
  Terra bloqueia sem custo ("TERRA A VISTA!"). Porto alvo alcançado:
  +100 pontos, mantimentos reabastecidos ao teto e casco reparado em
  +1 (até 3). Porto fora de ordem não avança a rota nem reabastece
  ("PORTO ERRADO!").
- **Pesca** (M/fogo): +4 mantimentos até o teto, custa 2 dias.
- **Tempestades** à deriva (2/3/4 conforme o nível) movem-se pelo
  mapa; o encontro custa 4 mantimentos e 2 dias. **Recifes** junto à
  costa (4/6/8, sorteados por rodada) danam o casco ao serem
  pisados, com invulnerabilidade temporária após o dano.
- Perde-se uma vida se o casco chega a 0 ("CASCO PARTIU!"), se os
  mantimentos acabam ("SEM MANTIMENTOS!") ou se os dias acabam
  ("PRAZO ESGOTADO!"). São 3 vidas; vida extra ao cumprir metade da
  cota, uma vez.
- Volta completa: +300 pontos e +2 por dia restante. Cota cumprida:
  bônus de 300 + 100 por vida restante.
- Níveis: fácil 110 dias, teto de mantimentos 44, 2 tempestades,
  4 recifes; normal 95 dias, teto 36, 3 tempestades, 6 recifes;
  difícil 80 dias, teto 30, 4 tempestades, 8 recifes.
- Pausa com **ESPAÇO**: ENTER volta, **R** recomeça, **T** volta ao
  título.
- Textos em pt-BR sem acentos. Crédito apenas "Preparado por Marcelo
  Coelho Silva." / "MARCELO COELHO SILVA".

## Adaptações declaradas

Mapa-múndi esquemático 20×10, rota Lisboa–Recife–Cabo–Bombaim–
Sydney–Honolulu, navegação casa a casa com custo de dia e
mantimento, pesca, tempestades à deriva, recifes, casco, níveis,
cota de voltas, vidas, metade da cota, bônus, pausa e as três
versões gráficas são desenho desta conversão, não do programa
original.

## Versões e fitas

Mesmo fonte C (`src/all-at-sea.c`), três versões, cada uma em
gaming/TLOAD e reserva BASIC: 6 builds, 12 fitas WAV/CAS, com `.bin`
e `.map` de cada build.

| Versão | Builds | Fitas |
|---|---|---|
| CG6 colorida | `all-at-sea`, `all-at-sea-basic` | WAV + CAS de cada um |
| RG6 fiel preto sobre branco (`-DMONO`) | `all-at-sea-mono`, `all-at-sea-mono-basic` | WAV + CAS de cada um |
| SG6 em blocos (`-DSG6`) | `all-at-sea-sg6`, `all-at-sea-sg6-basic` | WAV + CAS de cada um |

- CG6: oceano azul, continentes verdes, portos vermelhos, porto alvo
  e navio amarelos, tempestades e recifes vermelhos, HUD amarelo e
  vermelho.
- RG6: tudo preto sobre branco, fiel ao espírito monocromático do
  ZX81.
- SG6: tela cheia em blocos coloridos, placar também em blocos.

## Técnica

z88dk `+mc1000` local do Freeway, `-Cz--audio -Cz--fast`, builds
gaming com `-subtype=gaming` e reserva BASIC. Modo de jogo com IRQ
própria, matriz AY direta com reg7 reescrito, desenho incremental
por células alteradas. `BSS_END < $4000` conferido no `build.sh`.

| Build | BSS_END |
|---|---|
| `all-at-sea` | `$391A` |
| `all-at-sea-basic` | `$3AF8` |
| `all-at-sea-mono` | `$3906` |
| `all-at-sea-mono-basic` | `$3AE4` |
| `all-at-sea-sg6` | `$38CB` |
| `all-at-sea-sg6-basic` | `$3AA9` |

## Previews e smoke

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py`, sem pokes (o piloto lê a grade e os
portos e navega por BFS), verde nas três versões:

- CG6: **61/61**
- RG6: **62/62** (checagem extra de preto sobre branco)
- SG6: **61/61**

O smoke cobre título, A/B/H, início por teclado e por joystick sem
misturar, Q inerte, terra bloqueando sem custo, pesca, pausa
ENTER/R/T, duas voltas completas com vida extra na metade da cota,
bônus e tela de vitória, volta pelo joystick e derrota por prazo
esgotado pescando.

## Ressalvas

O smoke não prova fita, som, teclado físico nem temporização em
hardware. SG6 é tela cheia em blocos e o placar também é em blocos; o
EMU1000 não renderiza SG6. `-Cz--fast` pode exigir recompilação para
hardware real. Pasta completa com 40 itens, sem `__pycache__`.

# Unvader — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 283 da frente ZX 81 - MC 1000. Invaders ao
contrário: você é o invasor descendo do topo para pousar
no planeta hostil, e a base de tiro persegue a sua coluna
atirando para cima.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Ape”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Unvader**, de **M. Hampson**, type-in ZX81 na seção
  **Just for Fun** da revista ***SYNC***, volume 2, número
  6, **novembro/dezembro de 1982**, pp. **19-22**;
- a descrição pública confere a mecânica: nos invaders
  comuns as naves descem sobre a sua base; em Unvader
  joga-se do outro lado — você é o atacante vindo do topo
  da tela, o ZX81 tenta derrubá-lo, e a missão é pousar a
  nave com segurança na superfície do planeta hostil
  desviando dos tiros, com as teclas 5 e 8 para esquerda
  e direita e a tecla 6 para descer.

Anti-duplicado: slug `unvader`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Candidatos descartados: Moon Lander
(Sinclair Programs, fevereiro de 1984, p. 8) é de Spectrum
no corpo da edição, apesar do sumário; Codebreaker
colide com o **Code Breaker** já convertido. A pasta
reservada `the-fox-and-the-ape/` foi renomeada para
`unvader/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pousos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A **nave** começa no topo e desce devagar sozinha.
  **O/P** move para esquerda/direita e **Z** desce mais
  rápido (no joystick 1, direções e baixo fazem o mesmo).
- A **base** no solo persegue a coluna da nave e atira
  **mísseis** para cima. Míssil que acerta a nave custa
  uma vida; míssil que passa e sai pelo topo vale **+10**
  no pouso.
- **Pousar** é chegar ao solo **fora da base** (a base
  ocupa três casas): pousar sobre ela também custa vida.
  Pouso vale **100 + combustível restante + 10 por míssil
  desviado** na descida.
- O **combustível** de cada descida é o relógio da tela:
  15 s no fácil, 12 s no normal, 10 s no difícil. Acabar
  sem pousar custa uma vida. O nível também muda a
  velocidade de descida, da perseguição da base e dos
  mísseis.
- **Cota:** 6 pousos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas, e a linha
  de info mostra o tempo e os pousos (`TEMPO 7 P 0`).

## Adaptações declaradas

- Do original vêm o invasor descendo do topo, a base do
  computador atirando para derrubá-lo, desviar dos tiros
  e pousar na superfície, com esquerda/direita/descer.
- A base que persegue a coluna da nave, pouso proibido
  sobre a base, combustível por descida, pontos por
  pouso e desvio, níveis, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, Z ou joystick 1), no lugar
  das teclas 5/8/6 do ZX81.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/unvader.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `unvader.wav` / `unvader.cas` | `unvader-basic.wav` / `unvader-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `unvader-mono.wav` / `unvader-mono.cas` | `unvader-mono-basic.wav` / `unvader-mono-basic.cas` |
| SG6 em blocos | `unvader-sg6.wav` / `unvader-sg6.cas` | `unvader-sg6-basic.wav` / `unvader-sg6-basic.cas` |

Na CG6, céu azul, nave amarela, base e mísseis vermelhos,
solo verde e estrelas vermelhas. Na RG6, desenho preto
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `unvader` | `$3082` |
| `unvader-basic` | `$3260` |
| `unvader-mono` | `$3011` |
| `unvader-mono-basic` | `$31EF` |
| `unvader-sg6` | `$2F86` |
| `unvader-sg6-basic` | `$3164` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  espera a base atirar, desvia do míssil, pousa fugindo
  da base, cai de propósito sobre ela, fecha a cota de 6
  pousos pelo teclado, deixa o combustível acabar, além
  de pausa, cota 10, nível difícil e derrota pelo
  joystick 1:
  - CG6: **99/99**;
  - RG6: **100/100** (checagem extra preto sobre branco);
  - SG6: **99/99**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

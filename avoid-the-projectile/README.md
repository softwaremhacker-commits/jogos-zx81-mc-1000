# Avoid the Projectile — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 600 da frente ZX 81 - MC 1000, fila A. Do canto
superior da arena, alcance a base no canto inferior sem ser
atingido pelo projétil autoguiado que persegue você passo a
passo.

## Origem e troca declarada

O cogitado reservado da sequência era **“Rockspringsmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Avoid the Projectile**, type-in **ZX81 1K** de
  **J. Southward**;
- revista ***Computer and Video Games***, **nº 7, maio de
  1982**, página **59**, na seção *Sinclair Selection*
  (quatro jogos de 1K para o ZX81 sem expansão, pp. 56–59:
  Ski, Grand Prix, Earth v. Flying Saucers e este);
- o corpo da edição confere a mecânica: fugir de um
  **projétil autoguiado** tentando alcançar a **base**;
  mover do canto superior da tela até embaixo sem ser
  atingido; uma grade 15×15 deixa o jogo mais difícil; as
  teclas originais são V/N (sobe/desce) e B/M
  (esquerda/direita); escapar soma pontos e ser atingido é
  “BOOM”. Não é Spectrum nem ZX80.

Anti-duplicado: slug `avoid-the-projectile`, título,
variantes com e sem hífen e fonte revista+edição+página
foram conferidos nos três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e
em todas as pastas `sequencia-*/` das três faixas, incluindo
as sequências 599 e 600 reconferidas antes de finalizar —
livres. Plotting a Projectile é outro jogo, já convertido.
Candidatos descartados na busca por já convertidos ou por
variante coberta: Cannon Master, Chicken, Dodgems, Fox at
Dusk, Mole, Racer, Walk the Plank, War of the Worlds,
Horserace (= Horse Race) e Climber. A pasta reservada
`cogitado-rockspringsmen-apprentice-rat/` foi renomeada para
`avoid-the-projectile/` logo após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fugas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o homem pela arena 20×10 (ou as direções
  do joystick 1), do canto superior esquerdo até a **base**
  amarela no canto inferior direito. O **projétil** vermelho
  parte do canto superior direito e persegue você, um passo
  de cada vez na sua direção. **M** (ou fogo) **salta** 2
  casas na última direção, se o caminho estiver livre.
- **Rochas** verdes bloqueiam o homem e o projétil;
  **estrelas** valem +20 ao passar por elas. Chegar à base
  fecha a fuga: +100 mais 5 por segundo restante. Ser
  atingido pelo projétil ou ficar **sem tempo** custa uma
  vida, e a fuga recomeça.
- Nível (A): tempo 60/50/40, rochas 3/5/7, estrelas 6/7/8 e
  projétil a cada 26/19/13 quadros conforme
  fácil/normal/difícil, acelerando 1 quadro por fuga feita
  (piso 7).
- **Cota:** 6 fugas (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; as linhas de
  informação mostram fuga e estrelas restantes
  (`FUGA 1 EST 6`) e tempo/rochas (`T57 ROCHAS 3`).

## Adaptações declaradas

- Do original vêm o projétil autoguiado, a travessia do
  canto superior até a base, os pontos por escapar e o
  “BOOM” ao ser atingido. Arena 20×10, rochas, estrelas,
  salto de 2 casas, tempo por fuga, níveis, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1), no lugar
  das teclas V/N/B/M do original.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/avoid-the-projectile.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `avoid-the-projectile.wav` / `avoid-the-projectile.cas` | `avoid-the-projectile-basic.wav` / `avoid-the-projectile-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `avoid-the-projectile-mono.wav` / `avoid-the-projectile-mono.cas` | `avoid-the-projectile-mono-basic.wav` / `avoid-the-projectile-mono-basic.cas` |
| SG6 em blocos | `avoid-the-projectile-sg6.wav` / `avoid-the-projectile-sg6.cas` | `avoid-the-projectile-sg6-basic.wav` / `avoid-the-projectile-sg6-basic.cas` |

Na CG6, arena azul, projétil e textos de informação
vermelhos, homem, base, estrelas e textos amarelos, rochas e
bordas verdes. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da arena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `avoid-the-projectile` | `$367E` |
| `avoid-the-projectile-basic` | `$385C` |
| `avoid-the-projectile-mono` | `$362F` |
| `avoid-the-projectile-mono-basic` | `$380D` |
| `avoid-the-projectile-sg6` | `$363D` |
| `avoid-the-projectile-sg6-basic` | `$381B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade da arena e navega por busca em largura desviando das
  rochas e do projétil — salto de 2 casas, fecha a cota de 6
  fugas pelo teclado e uma fuga pelo joystick 1, além de
  pausa, cota 10 e derrota sendo atingido pelo projétil:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

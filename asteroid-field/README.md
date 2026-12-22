# Asteroid Field — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 594 da frente ZX 81 - MC 1000. No campo de radar,
cace os asteroides espalhados ao acaso antes que o
combustível acabe — e desvie das minas verdes.

## Origem e troca declarada

O cogitado reservado da sequência era **“Meridianmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um programa ZX81/TS1000 confirmado ainda
não convertido:

- **Asteroid Field**, programa para **ZX81/TS1000** do
  acervo **Timex/Sinclair Computers** (lista de software
  descarregável para ZX81, TS1000 e TS1500; autor e ano não
  registrados no acervo);
- a descrição pública do acervo confere a mecânica: jogo de
  radar que usa manipulação direta do display file e
  `INKEY$` para caçar asteroides espalhados ao acaso ao
  longo de **10 passadas**, pelo recorde.

Anti-duplicado: slug `asteroid-field`, título e fonte foram
conferidos nos três catálogos, em `repo/` e em todas as
pastas `sequencia-*/` das três faixas, incluindo variantes
de grafia com e sem hífen — livres. Asteroids, Asteroid
Belt, Asteroid Adventure e Crossing the Asteroid Belt são
outros jogos, já convertidos. Candidatos descartados na
busca: Vampire Village e Ghost Town (o corpo das fontes
prova que são de Spectrum), Pinning the Tail on a Donkey
(já convertido como Pin the Tail, da mesma fonte) e Ghost
Guzzler (já convertido). A pasta reservada
`cogitado-meridianmen-apprentice-rat/` foi renomeada para
`asteroid-field/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 campos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move a nave pelo campo de radar 20×10 (ou as
  direções do joystick 1). Encostar num **asteroide**
  vermelho o quebra (+20); **M** (ou fogo) dispara o
  **pulso**, que quebra um asteroide vizinho (+30). A coluna
  verde que varre o campo é a varredura do radar.
- Quebrar todos os asteroides do campo fecha a passada:
  +100 mais 5 por segundo de combustível restante. O campo
  seguinte espalha um asteroide a mais (teto 12).
- **Minas** verdes custam uma vida ao pisar nelas; ficar
  **sem combustível** também. Nível (A): combustível
  75/60/45, minas 3/5/7 e asteroides-base 6/7/8 conforme
  fácil/normal/difícil.
- **Cota:** 6 campos (padrão) ou 10 — as 10 passadas do
  original. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, campos/cota e vidas; as linhas de
  informação mostram campo e asteroides restantes
  (`CAMPO 1 AST 4`) e combustível/minas (`COMB 74 MINAS 3`).

## Adaptações declaradas

- Do original vêm o radar, a caça aos asteroides espalhados
  ao acaso, as 10 passadas (cota B) e a busca pelo recorde.
  Campo 20×10, minas, combustível, pulso, níveis, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/asteroid-field.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `asteroid-field.wav` / `asteroid-field.cas` | `asteroid-field-basic.wav` / `asteroid-field-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `asteroid-field-mono.wav` / `asteroid-field-mono.cas` | `asteroid-field-mono-basic.wav` / `asteroid-field-mono-basic.cas` |
| SG6 em blocos | `asteroid-field-sg6.wav` / `asteroid-field-sg6.cas` | `asteroid-field-sg6-basic.wav` / `asteroid-field-sg6-basic.cas` |

Na CG6, espaço azul, asteroides vermelhos, nave, estrelas e
textos amarelos, minas, varredura e bordas verdes. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar também
em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `asteroid-field` | `$3350` |
| `asteroid-field-basic` | `$352E` |
| `asteroid-field-mono` | `$3310` |
| `asteroid-field-mono-basic` | `$34EE` |
| `asteroid-field-sg6` | `$3359` |
| `asteroid-field-sg6-basic` | `$3537` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade do radar e navega por busca em largura desviando das
  minas — pulso em vizinho, fecha a cota de 6 campos pelo
  teclado e um campo pelo joystick 1, além de pausa, cota 10
  e derrota pisando em minas:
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

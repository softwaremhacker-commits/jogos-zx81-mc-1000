# Invincible — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 377 da frente ZX 81 - MC 1000. O herói invencível
percorre os setores da arena recolhendo os núcleos de
energia com o pulso do escudo, antes que o tempo acabe e
sem gastar as cargas do escudo em pulsos vazios, enquanto a
sentinela cruza o alto roubando segundos.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Doctor and the
Rat"** (conto/fábula). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Invincible**, de **David Price**, type-in **ZX81**;
- publicado na ***ZX Computing***, **agosto/setembro de
  1983**, **p. 42**;
- o índice de type-ins da revista (The Type Fantastic)
  classifica a entrada como jogo ZX81 em BASIC (`[G/1/B]`,
  em que 1 = ZX81, distinto de 0 = ZX80 e S = Spectrum) —
  ou seja, há edição ZX81 confirmada.

Anti-duplicado: slug `invincible`, título e fonte (revista +
edição + página) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo a variante
`invencivel` — livres (**Invincible Island**, de outra
fonte, é jogo distinto). Candidatos descartados na
conferência: **3-Dimensional Cubes** já convertido como
Three-Dimensional Cubes, **Cheque Book Balancer** é variante
do Checkbook Balance já convertido, **Circle** colide com
The Circle Game, **Four in a Row** é o Connect Four já
convertido, **Fireman** colide com The Fireman, **Ghost
Hunt**, **Crazy Balloon**, **Derby Day** e **Fruit Machine**
já convertidos, e **Lining Up Numbers** cai na mesma página
74 de agosto/setembro de 1982 já usada pelo Spy Time. A
pasta reservada `cogitado-doctor-rat/` foi renomeada para
`invincible/` só após confirmar que o destino não existia;
nenhum outro conversor da sequência 377 reivindicou o
substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 setores), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra o setor (`SETOR ALFA`), o tempo e as
  cargas do escudo (`TEMPO 45 ESC 6`), a arena com os
  **núcleos** vermelhos em losango, o **herói**, uma estrela
  voando no alto e, embaixo, as barras de núcleos
  recolhidos e de escudo restante.
- **O/P** e **A/Z** movem o herói pela arena e **M** (ou
  fogo) dispara o **pulso**. Pulsar sobre um núcleo o
  recolhe e vale **10 pontos**; pulsar fora de núcleo gasta
  **1 carga do escudo**; pulsar núcleo já recolhido não
  gasta nada. Limpar o setor vale **50 + 25 por nível +
  segundos restantes**.
- **Nível A:** fácil tem **6 núcleos**, 6 cargas e 45 s;
  normal, **8 núcleos**, 5 cargas e 35 s; difícil, **10
  núcleos**, 4 cargas, 25 s e os núcleos piscando. Os
  setores rodam entre Alfa, Beta, Gama, Delta, Omega e Zeta.
- A **sentinela** cruza o alto da tela de tempos em tempos e
  **rouba 5 segundos** ao chegar do outro lado. Ficar sem
  escudo ou sem tempo custa uma vida.
- **Cota:** 6 setores (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, setores/cota e vidas.

## Adaptações declaradas

- Do título original vem o herói invencível; a arena de
  setores com núcleos de energia, o pulso que gasta o
  escudo quando erra, a sentinela que rouba segundos,
  níveis, vidas, pontos, cota e bônus são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/invincible.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `invincible.wav` / `invincible.cas` | `invincible-basic.wav` / `invincible-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `invincible-mono.wav` / `invincible-mono.cas` | `invincible-mono-basic.wav` / `invincible-mono-basic.cas` |
| SG6 em blocos | `invincible-sg6.wav` / `invincible-sg6.cas` | `invincible-sg6-basic.wav` / `invincible-sg6-basic.cas` |

Na CG6, céu e arena azuis, muros e herói amarelos, núcleos
e sentinela vermelhos, núcleos recolhidos, torres e piso
verdes. Na RG6, desenhos pretos sobre fundo branco, com a
arena branca dentro dos muros pretos. Na SG6, os mesmos
elementos em blocos sobre fundo preto (arena preta, muros e
herói azuis, núcleos vermelhos, recolhidos verdes), com o
placar também em blocos.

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
| `invincible` | `$3574` |
| `invincible-basic` | `$3752` |
| `invincible-mono` | `$3517` |
| `invincible-mono-basic` | `$36F5` |
| `invincible-sg6` | `$349B` |
| `invincible-sg6-basic` | `$3679` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  núcleos da grade, leva o herói a cada um e pulsa — fecha a
  cota de 6 setores pelo teclado e um setor pelo joystick 1,
  além de pulso fora do núcleo gastando escudo, sentinela
  roubando tempo, tempo esgotado, pausa, cota 10, difícil e
  derrota sem escudo:
  - CG6: **105/105**;
  - RG6: **106/106** (checagem extra preto sobre branco);
  - SG6: **105/105**.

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

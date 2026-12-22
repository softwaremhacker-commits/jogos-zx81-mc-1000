# Bolt — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 561 da frente ZX 81 - MC 1000. Na oficina,
o eletricista segue entre seis faixas desviando das
faíscas que vêm ao encontro dele — e catando os
parafusos que aparecem pelo caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **"Lagrandemen
Apprentice Rat"**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Bolt**, de **Steven Reid**, para ZX81 16K, de
  **1984**, listado na Sinclair Library
  (zx-spectrum-archive.uk) como MIA (missing in
  action); a editora e a mecânica original não constam
  das descrições públicas localizadas;
- a fonte foi conferida: é entrada ZX81 16K — não é
  Spectrum nem ZX80. Candidatos conferidos e
  descartados no corpo das edições: *Tree Eaters* e
  *BMX* (Sinclair Programs, janeiro de 1984) e
  *Dinosaur Muncher*, *Safari* e *London Raid* (julho
  de 1984) são Spectrum; *Armada* no sumário de agosto
  de 1984 é *Armida* no corpo, já convertido.

Anti-duplicado: slug `bolt`, título, variantes com e
sem hífen e fonte+edição foram conferidos nos três
catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência
561 — livres. É distinto de *Thunderbolt*, já
convertido. A pasta reservada
`cogitado-lagrandemen-apprentice-rat/` foi renomeada
para `bolt/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade e o ritmo das
  faíscas), **B** alterna a cota (6 ou 10 parafusos),
  **H** abre a ajuda com um exemplo, e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- O eletricista fica à esquerda da oficina, numa de
  **6 faixas**. **A** sobe e **Z** desce de faixa (ou
  cima/baixo do joystick 1). As **faíscas** vêm da
  direita na faixa delas: se uma encostar, é choque e
  perde uma vida (com um respiro de invulnerabilidade
  depois). Faísca que passa sem chocar vale **10**
  pontos.
- **Parafusos** descem pela oficina de tempos em
  tempos: pegue-os ficando na mesma faixa quando
  chegarem — cada um vale **50** pontos e conta para a
  cota.
- **M** (ou o fogo do joystick 1) aciona o
  **isolante**: faísca na mesma faixa, perto, apaga e
  vale **15** pontos; o isolante tem recarga de alguns
  segundos.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o "baixo" do joystick 1.
- O placar mostra pontos, parafusos/cota e vidas; a
  linha de informação mostra parafusos, metros da
  jornada e faíscas na tela.

## Adaptações declaradas

- Do original vêm só o título e a plataforma: como o
  jogo é MIA e a mecânica não consta das descrições
  públicas, a oficina de 6 faixas, as faíscas a evitar,
  os parafusos da cota, o isolante que apaga faísca, os
  pontos por faísca que passa e os metros da jornada
  são recriação a partir do título ("bolt" =
  parafuso/raio), para dar objetivo e partida solo
  curta.
- Níveis, cota 6/10, vidas, vida extra na metade e
  bônus de cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (A/Z e M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/bolt.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bolt.wav` / `bolt.cas` | `bolt-basic.wav` / `bolt-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bolt-mono.wav` / `bolt-mono.cas` | `bolt-mono-basic.wav` / `bolt-mono-basic.cas` |
| SG6 em blocos | `bolt-sg6.wav` / `bolt-sg6.cas` | `bolt-sg6-basic.wav` / `bolt-sg6-basic.cas` |

Na CG6, oficina azul, faixas verdes, faíscas vermelhas,
textos amarelos e destaque vermelho. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só faíscas, parafuso,
  eletricista e linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bolt` | `$3467` |
| `bolt-basic` | `$3645` |
| `bolt-mono` | `$3488` |
| `bolt-mono-basic` | `$3666` |
| `bolt-sg6` | `$3551` |
| `bolt-sg6-basic` | `$372F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  faixa e o valor do parafuso, joga pelo teclado
  desviando das faíscas e catando parafusos até cumprir
  a cota de 6 (com vida extra na metade), testa
  pausa/R/T, cota 10, Q inerte e sobe/desce, e pelo
  joystick 1 sobe/desce de faixa e depois entra de
  propósito na faixa das faíscas até perder as vidas:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre branco);
  - SG6: **79/79**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

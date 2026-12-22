# Blastoff — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 570 da frente ZX 81 - MC 1000. Lance o
foguete na hora certa da contagem regressiva e guie a
subida pegando estrelas.

## Origem e troca declarada

O cogitado reservado da sequência era **“Hinesmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Blastoff**, de **Glenn A. Osborn**, coluna
  *Just for Fun*, revista **SYNC**, vol. 3, n. 2,
  março/abril de 1983, pp. 84, 86, 89-90 (páginas da
  coluna);
- o corpo da edição foi conferido: o programa usa
  SCROLL com gráficos para 16K, tem contagem
  regressiva, pergunta se está pronto (“ARE YOU
  READY”), mostra “BLASTOFF” e “A-OK”, e avisa quando
  é tarde demais — é ZX81, não Spectrum nem ZX80.

Anti-duplicado: slug `blastoff`, título, variantes
`blastoff`/`blast-off` e fonte+edição+página foram
conferidos nos três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
as paralelas da sequência 570 — livres. É distinto de
*Blaster* e de *Starblasters*, já convertidos. A pasta
reservada `cogitado-hinesmen-apprentice-rat/` foi
renomeada só após confirmar que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o ritmo da contagem), **B** alterna
  a cota (3 ou 5 lançamentos), **H** abre a ajuda com
  um exemplo, e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- A contagem desce de **100 a 0**, com barra e marcas
  nas zonas boa e perfeita. **M** (ou o fogo do
  joystick 1) **lança**: com a contagem em **8 ou
  menos**, lançamento perfeito **A-OK, +100**; de **9 a
  25**, lançamento bom, **+50**. Lançar **cedo demais**
  (acima de 25) ou deixar zerar sem apertar (**tarde
  demais**) tira uma das **3 vidas**.
- Na subida, **O/P** (ou esquerda/direita do joystick
  1) guia o foguete; estrela encostada vale **25**.
  Completar a subida vale **100** e conta um
  lançamento. Na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, lançamentos/cota e vidas; a
  linha de informação mostra a contagem ou a altitude
  e as estrelas da subida.

## Adaptações declaradas

- Do original vêm a contagem regressiva com rolagem de
  gráficos, o lançamento, o “A-OK” e o aviso de tarde
  demais. As zonas cedo/bom/perfeito com pontos, a
  subida guiada com estrelas e as vidas são acréscimos
  para dar objetivo e partida solo curta.
- Níveis, cota 3/5, vida extra na metade e bônus de
  cota são acréscimos do padrão da frente.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (M e O/P ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/blastoff.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `blastoff.wav` / `blastoff.cas` | `blastoff-basic.wav` / `blastoff-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `blastoff-mono.wav` / `blastoff-mono.cas` | `blastoff-mono-basic.wav` / `blastoff-mono-basic.cas` |
| SG6 em blocos | `blastoff-sg6.wav` / `blastoff-sg6.cas` | `blastoff-sg6-basic.wav` / `blastoff-sg6-basic.cas` |

Na CG6, céu azul, foguete amarelo com bico e aletas
vermelhos, torre vermelha, chão verde e textos
amarelos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só foguete, estrelas, barra e
  linhas alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `blastoff` | `$2D08` |
| `blastoff-basic` | `$2EE6` |
| `blastoff-mono` | `$2D09` |
| `blastoff-mono-basic` | `$2EE7` |
| `blastoff-sg6` | `$2E6A` |
| `blastoff-sg6-basic` | `$3048` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere a
  contagem pública, lança no A-OK pelo teclado, guia
  com O/P, cumpre a cota de 3 (com vida extra na
  metade), testa pausa/R/T, cota 5 e Q inerte, e pelo
  joystick 1 lança e guia, depois nunca lança e perde
  as vidas por tarde demais:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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

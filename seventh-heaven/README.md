# Seventh Heaven — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 300 da frente ZX 81 - MC 1000. Aposte de 1
a 6 fichas que a soma de dois dados fica menor que 7,
igual a 7 ou maior que 7: menor/maior pagam o valor
da aposta, o sete paga 4 vezes a aposta e o erro
perde a aposta. Complete as mesas batendo a meta de
fichas antes de as mãos acabarem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Deer and
the Lion”** (fábula de Esopo). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só a
fábula. Pela regra de troca da frente, ele foi
substituído por uma listagem ZX81 confirmada ainda
não convertida. (O primeiro substituto cogitado,
Dodge City, foi abandonado: outro conversor da mesma
sequência já ocupava a pasta `dodge-city/`.)

- **Seventh Heaven**, listagem **ZX81** de **Tim
  Hartnell**;
- livro ***Getting Acquainted With Your ZX81***
  (Creative Computing Press, **1982**; copyright UK
  1981), páginas **79-80**, na seção de números
  aleatórios;
- o corpo do livro confere a mecânica: é o jogo de
  dados Under and Over 7, com banca inicial de 30 e
  aposta de 1 a 6 em soma menor que 7, igual a 7 ou
  maior que 7; menor/maior devolvem o valor da
  aposta e o 7 paga 4 vezes a aposta (anunciado como
  “5 por 1”).

Anti-duplicado: slug `seventh-heaven`, título e fonte
livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `the-deer-and-the-lion/` foi renomeada para
`seventh-heaven/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 mesas), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar.
- Cada mão começa na categoria **sete**. **O/P**
  escolhe a categoria (menor que 7, sete, maior que
  7), **A/Z** ajusta a aposta de 0 a 6 e **M** (ou
  fogo) confirma. No joystick 1, as direções e o fogo
  fazem o mesmo.
- Confirmada a aposta, os **dois dados giram**: **M/
  fogo trava o dado 1** e depois **trava o dado 2**,
  que gira mais rápido e ao contrário. Se a soma
  cair na categoria apostada, a banca soma a aposta
  (menor/maior) ou **4 vezes a aposta** (sete); se
  cair fora, a banca **perde a aposta**.
- **Aposta 0 passa** a mão (troca os dados, sem
  ganhar nem perder). Deixar o **tempo** da mão acabar
  (30/25/20 segundos por nível) também passa a mão.
- Cada **mesa** começa com banca de **30 fichas** e
  tem **meta** (60/72/84 fichas por nível) e limite
  de **mãos** (12/10/8). Bater a meta vence a mesa e
  rende 150 pontos mais a banca; zerar a banca ou
  acabar as mãos perde a mesa e **custa uma vida**.
  O giro acelera com o nível.
- Acerto vale 50 pontos mais 5 por ficha apostada,
  bônus pela sequência de acertos e 100 extras no
  sete.
- **Cota:** 2 mesas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, mesas/cota e vidas; as
  linhas de informação mostram mesa e mão
  (`MESA1/2 MAO3/12`) e meta/categoria (`META60 >7`);
  na cena, os dois dados, a escala das somas de 2 a
  12 com a zona escolhida acesa, fichas da banca e da
  aposta, barra da meta e barra de tempo.

## Adaptações declaradas

- O original sorteia os dados sem interferência;
  aqui eles **giram e o jogador trava** cada um com
  M/fogo, o segundo mais rápido e ao contrário, para
  a mão depender de tempo de reação além da escolha
  de categoria e aposta.
- **Aposta 0 passa** a mão e o tempo esgotado também
  passa — no original toda mão exige aposta de 1 a 6.
- Mesas com meta de fichas e limite de mãos, mesa
  perdida custando vida, cota de 2/3 mesas, níveis,
  vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm as
  três categorias, a aposta de 1 a 6, os pagamentos
  (valor da aposta e 4 vezes no sete), a perda da
  aposta e a banca inicial de 30.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/seventh-heaven.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `seventh-heaven.wav` / `seventh-heaven.cas` | `seventh-heaven-basic.wav` / `seventh-heaven-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `seventh-heaven-mono.wav` / `seventh-heaven-mono.cas` | `seventh-heaven-mono-basic.wav` / `seventh-heaven-mono-basic.cas` |
| SG6 em blocos | `seventh-heaven-sg6.wav` / `seventh-heaven-sg6.cas` | `seventh-heaven-sg6-basic.wav` / `seventh-heaven-sg6-basic.cas` |

Na CG6, fundo azul, mesa verde, dados amarelos,
fichas e zona escolhida vermelhas. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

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
| `seventh-heaven` | `$3DD7` |
| `seventh-heaven-basic` | `$3FB5` |
| `seventh-heaven-mono` | `$3DD7` |
| `seventh-heaven-mono-basic` | `$3FB5` |
| `seventh-heaven-sg6` | `$39AD` |
| `seventh-heaven-sg6-basic` | `$3B8B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê categoria, aposta, banca e meta, passa com aposta
  0, acerta um sete apostando 1 (confere o pagamento
  de 4 vezes), aposta 6 em maior que 7 travando os
  dados na zona segura — fecha a cota de 2 mesas pelo
  teclado, joga uma mão pelo joystick 1 e perde de
  propósito apostando 6 no sete e travando soma baixa,
  além de pausa, cota 3 e parâmetros dos três níveis:
  - CG6: **104/104**;
  - RG6: **105/105** (checagem extra preto sobre branco);
  - SG6: **104/104**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

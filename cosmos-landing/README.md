# Cosmos Landing — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 592 da frente ZX 81 - MC 1000. Um drone desce do
topo da tela e a base de pouso vai e volta no chão: guie o
drone para pousar nela, nave após nave, sem bater no chão.

## Origem e troca declarada

O cogitado reservado da sequência era **“Troutdalemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Cosmos Landing**, type-in **ZX81** da revista
  ***Computer & Video Games***, **nº 4, fevereiro de 1982**,
  páginas **54–55 e 57**;
- o sumário da edição confere a mecânica: são dez naves para
  pousar numa plataforma ZX81 em movimento constante; a
  descrição pública do programa confere o drone guiado para a
  esquerda e para a direita enquanto desce até a plataforma
  que quica no rodapé, os níveis de velocidade de descida e a
  nota de piloto ao fim das dez tentativas.

Anti-duplicado: slug `cosmos-landing`, título, variantes com
e sem hífen e fonte revista+edição+página foram conferidos
nos três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`
e `catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/` das três faixas — livres. Candidatos
descartados conferindo o corpo da edição: Ol'Faithful é
programa de ZX80 no corpo da *Sinclair Programs* de
julho/agosto de 1982 (apesar do sumário), e Quasimodo
(*Sinclair Programs*, novembro de 1983) e Beetle Run
(*Sinclair Programs*, junho de 1983) são da seção Spectrum.
A pasta reservada `cogitado-troutdalemen-apprentice-rat/` foi
renomeada para `cosmos-landing/` só após confirmar que o
destino não existia; sequências 591 e 592 reconferidas sem
colisão de slug.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do sumário da edição e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pousos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** guia o drone para a esquerda/direita enquanto ele
  desce; no joystick 1, esquerda/direita fazem o mesmo.
- **A** (ou cima no joystick) **freia** a descida pela
  metade; **Z** (ou baixo) **acelera** a queda e pontua 1
  por instante de risco.
- **M** (ou fogo) **estabiliza**: congela a descida por
  instantes enquanto a base continua se movendo. São **3
  cargas** por partida.
- A **base tem 4 células** e vai e volta no chão, quicando
  nas bordas. Pousar nela vale **100 pontos**; pousar nas
  duas células do **centro vale 150**. Bater no chão fora da
  base custa uma vida.
- **Nível (A):** fácil/normal/difícil muda a velocidade da
  descida do drone e a da base.
- **Cota:** 6 pousos (padrão) ou 10 — o número de naves do
  original. São 3 vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas; as linhas de
  informação mostram a nave e as tentativas (`NAVE 1 T0`) e a
  posição da base e as cargas (`BASE 5 EST2`).

## Adaptações declaradas

- Os comandos originais 1/0 viraram **O/P** (e joystick 1),
  como no padrão da frente; freio (A), aceleração pontuada
  (Z) e estabilizador com 3 cargas (M/fogo) são acréscimos
  declarados.
- A nota de piloto do original virou a cota de 6/10 pousos
  com pontos (100 na borda, 150 no centro), níveis, vidas,
  vida extra na metade e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm o drone que
  desce, a plataforma que se move e quica no rodapé, as dez
  naves (cota 10) e os níveis de velocidade de descida.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/cosmos-landing.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cosmos-landing.wav` / `cosmos-landing.cas` | `cosmos-landing-basic.wav` / `cosmos-landing-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cosmos-landing-mono.wav` / `cosmos-landing-mono.cas` | `cosmos-landing-mono-basic.wav` / `cosmos-landing-mono-basic.cas` |
| SG6 em blocos | `cosmos-landing-sg6.wav` / `cosmos-landing-sg6.cas` | `cosmos-landing-sg6-basic.wav` / `cosmos-landing-sg6-basic.cas` |

Na CG6, céu azul, drone e chão verdes, base e textos de
informação vermelhos, estrelas e placar amarelos. Na RG6,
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
| `cosmos-landing` | `$2DE5` |
| `cosmos-landing-basic` | `$2FC3` |
| `cosmos-landing-mono` | `$2DB3` |
| `cosmos-landing-mono-basic` | `$2F91` |
| `cosmos-landing-sg6` | `$2E06` |
| `cosmos-landing-sg6-basic` | `$2FE4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  coluna do drone e da base e guia o pouso no centro da base
  móvel — fecha a cota de 6 pousos pelo teclado e pousa pelo
  joystick 1, além de estabilizador, Q inerte, pausa, cota 10
  e derrota por três batidas no chão:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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

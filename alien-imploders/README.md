# Alien Imploders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 294 da frente ZX 81 - MC 1000. Uma fila de aliens
em letras espera no topo da tela, o canhão anda embaixo e
cada tiro que acerta implode o alien da coluna — e a fila
fecha fileiras para o centro, deriva de lado e desce sem
parar rumo ao pouso.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Partridge and
the Fowler"** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Alien Imploders**, listagem ZX81 de **Tim Hartnell** em
  ***Getting Acquainted With Your ZX81*** (Creative Computing
  Press, **1982**; copyright UK 1981), pp. **30–31**, na seção
  de arrays;
- o corpo da edição confere a mecânica: fila de aliens em
  letras (X, M, E) no topo, canhão que anda embaixo e atira
  para cima implodindo o alien da coluna, com placar e
  recorde na tela.

Anti-duplicado: slug `alien-imploders`, título e fonte foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres
(High Noon e Alien Shootout, já convertidos, são outros
jogos). A pasta reservada `the-partridge-and-the-fowler/` foi
renomeada para `alien-imploders/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 aliens), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A fila tem **14 aliens** (M X X M X E X X E X M X X M).
  **O/P** move o canhão; **M** (ou fogo) atira para cima.
  No joystick 1, esquerda/direita e fogo fazem o mesmo.
- O tiro que acerta **implode** o alien e a fila **fecha
  fileiras para o centro**. Valores: **X = 10, M = 25,
  E = 50**, mais 5 por nível. Abater uma bomba no ar vale 5;
  limpar a onda inteira vale 100 e traz uma fila nova.
- A fila **deriva de lado** e **desce um degrau** de tempos
  em tempos, soltando **bombas**. Se pousar na linha do
  canhão ou uma bomba acertar o canhão, custa uma vida; os
  aliens já implodidos continuam implodidos.
- **Nível fácil:** descida a cada 8 s. **Normal:** 6 s.
  **Difícil:** 4 s, com deriva e bombas mais rápidas.
- **Cota:** 12 aliens implodidos (padrão) ou 20. São 3
  vidas; na metade da cota ganha-se uma vida extra. Cumprir
  a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  "baixo" do joystick 1.
- O placar mostra pontos, implodidos/cota e vidas, onda,
  altura da fila e tempo até o pouso.

## Adaptações declaradas

- Do original vêm a fila de aliens em letras X/M/E, o canhão
  que anda e atira para cima implodindo o alien da coluna e
  o placar/recorde. Aqui a fila fecha fileiras para o centro
  a cada implosão (o "implodir" do título), deriva de lado,
  desce degrau a degrau e solta bombas — adaptações
  declaradas para dar pressão e movimento à fila parada do
  original.
- Valores por letra, bomba abatida, onda limpa, cota de
  aliens, vida extra na metade e bônus são acréscimos do
  padrão da frente.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/alien-imploders.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alien-imploders.wav` / `alien-imploders.cas` | `alien-imploders-basic.wav` / `alien-imploders-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `alien-imploders-mono.wav` / `alien-imploders-mono.cas` | `alien-imploders-mono-basic.wav` / `alien-imploders-mono-basic.cas` |
| SG6 em blocos | `alien-imploders-sg6.wav` / `alien-imploders-sg6.cas` | `alien-imploders-sg6-basic.wav` / `alien-imploders-sg6-basic.cas` |

Na CG6, espaço azul, aliens verdes/amarelos/vermelhos por
letra, canhão amarelo, paredes vermelhas e piso verde. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos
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
| `alien-imploders` | `$39BB` |
| `alien-imploders-basic` | `$3B99` |
| `alien-imploders-mono` | `$393D` |
| `alien-imploders-mono-basic` | `$3B1B` |
| `alien-imploders-sg6` | `$36FB` |
| `alien-imploders-sg6-basic` | `$38D9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  canhão/fila/bomba, mira no meio do bloco, desvia das
  bombas, implode aliens, fica embaixo da bomba de propósito,
  ganha a vida da metade, fecha a cota de 12 pelo teclado,
  além de pausa, cota 20, descida no nível difícil e derrota
  pelas bombas no joystick 1:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.

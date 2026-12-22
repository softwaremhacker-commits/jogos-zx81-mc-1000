# Chaining Programs — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 603 da frente ZX 81 - MC 1000, fila A. Sem MERGE
na ROM de 8K: guie o bloco protegido da fita até acima do
RAMTOP, desviando dos apagadores LOAD, para encadear os
dois programas.

## Origem e troca declarada

O cogitado reservado da sequência era **“Arvadamen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Chaining Programs**, type-in **ZX81/TS1000**;
- revista ***SYNC***, **vol. 4, nº 1, janeiro/fevereiro de
  1984**, páginas **52 e 55** (autor não consta no índice);
- o corpo da edição confere a mecânica: combinar dois
  programas (principal e sub-rotina) quando um está na
  memória e o outro em fita, sem o comando MERGE que a ROM
  de 8K não tem. O método protege o programa residente com
  uma cópia **acima do RAMTOP** via POKE — área que LOAD,
  SAVE e NEW não apagam —, carrega o outro programa com
  LOAD e faz POKE do original de volta logo acima do
  carregado. Passos incluem conferir os números de linha
  (linha repetida substitui a anterior), medir o tamanho
  `n` do programa, calcular o novo RAMTOP, ajustar os
  POKEs 16388/16389, apagar as linhas separadoras e, se
  quiser, restaurar o RAMTOP. Não é Spectrum nem ZX80.

Anti-duplicado: slug `chaining-programs`, título, variantes
com e sem hífen e fonte revista+edição+página foram
conferidos nos três catálogos (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as sequências
603 e 604 reconferidas antes de finalizar — livres. A pasta
reservada `cogitado-arvadamen-apprentice-rat/` foi renomeada
para `chaining-programs/` logo após confirmar que o destino
não existia (reserva imediata).

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 encadeamentos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **bloco protegido** sobe sozinho da fita, na parte
  inferior da arena 20×10 da memória, rumo ao **portão do
  RAMTOP** no topo. **O/P** desvia para a esquerda/direita
  (ou as direções do joystick 1), **Z** (baixo do joystick)
  **paira**, segurando a subida enquanto um apagador passa,
  e **M** (ou fogo) dá um **POKE** de impulso de 2 casas
  para cima.
- Os **apagadores LOAD** patrulham as faixas do meio,
  andando de um lado para o outro e invertendo nas bordas.
  **Bytes** valem +20 ao passar por eles. Alcançar o
  RAMTOP fecha o encadeamento: **+100**. Ser apagado custa
  **−50** e uma vida; a **fita acabar** (sem tempo) também
  custa uma vida, e o programa recomeça.
- Nível (A): tempo 60/50/40, apagadores 6/8/10, bytes
  6/7/8, apagadores a cada 34/26/19 quadros e subida a cada
  30/24/18 quadros conforme fácil/normal/difícil, com os
  apagadores acelerando 1 quadro por encadeamento feito
  (piso 9).
- **Cota:** 6 encadeamentos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, encadeados/cota e vidas; as
  linhas de informação mostram programa e bytes restantes
  (`PROG 1 BYT 6`) e tempo/apagadores (`T59 APAGA 6`).

## Adaptações declaradas

- Do original vêm o problema (LOAD apaga o residente, sem
  MERGE), a cópia protegida acima do RAMTOP, o POKE de ida
  e volta e o encadeamento dos dois programas. Arena 20×10,
  subida automática com POKE de impulso, apagadores em
  patrulha, bytes, tempo por programa, níveis, vidas, cota
  e bônus são acréscimos do padrão da frente para partida
  solo curta, transformando o procedimento em jogo.
- Controles do MC-1000 (O/P, Z para pairar, M ou joystick
  1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/chaining-programs.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `chaining-programs.wav` / `chaining-programs.cas` | `chaining-programs-basic.wav` / `chaining-programs-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `chaining-programs-mono.wav` / `chaining-programs-mono.cas` | `chaining-programs-mono-basic.wav` / `chaining-programs-mono-basic.cas` |
| SG6 em blocos | `chaining-programs-sg6.wav` / `chaining-programs-sg6.cas` | `chaining-programs-sg6-basic.wav` / `chaining-programs-sg6-basic.cas` |

Na CG6, fundo azul, apagadores e bordas verdes, bloco,
portão do RAMTOP, bytes e textos amarelos, textos de
informação vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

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
| `chaining-programs` | `$346E` |
| `chaining-programs-basic` | `$364C` |
| `chaining-programs-mono` | `$341F` |
| `chaining-programs-mono-basic` | `$35FD` |
| `chaining-programs-sg6` | `$342D` |
| `chaining-programs-sg6-basic` | `$360B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade da arena, desvia dos apagadores pairando quando
  preciso e fecha a cota de 6 encadeamentos pelo teclado e
  um pelo joystick 1, além de POKE, pausa, cota 10 e derrota
  por apagamento:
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

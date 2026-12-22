# ZX81 Module Selector — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 431 da frente ZX 81 - MC 1000.
Seletor de módulos do ZX81: a listagem do
apêndice do livro escolhe o módulo certo do
programa. O jogador escolhe a resposta certa
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Pashas Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da frente,
ele foi substituído por um título ZX81 confirmado
ainda não convertido:

- **ZX81 Module Selector**, apêndice B de
  **The ZX81 Pocket Book**, de **Trevor Toms**,
  **Phipps Associates**, **1981**, página
  **129**;
- o sumário do livro foi conferido: a listagem
  do seletor de módulos do ZX81 fica entre a
  conversão ZX80–ZX81 (apêndice A) e as
  soluções dos problemas (apêndice C).

Anti-duplicado: slug `zx81-module-selector`,
título e fonte livro+ano+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres. Na
mesma sequência, um primeiro substituto,
Going Further (Usborne Introduction to Machine
Code for Beginners, p. 40), foi abandonado por
colisão de slug com outro conversor, e este foi
o substituto final.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40): quantos bytes têm os
  módulos dados (8 bytes cada); quantos módulos
  formam os bytes dados; quantos módulos de 10
  bytes formam os bytes dados; qual é a parte
  baixa, metade do endereço dado; quantos números
  de 2 bytes há nas somas dadas; quantos bytes
  têm os pares de 2 bytes; e quantos valores
  guardam N bits de 0 ou 1.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas dos números das somas e
  dos valores dos bits. **Cota:** 6 acertos (padrão)
  ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é a listagem do apêndice B do
  livro; virou partida solo curta: quiz de 4
  cartões sobre o seletor de módulos, 7 perguntas
  girando com valores sorteados, distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  são acréscimos do padrão da frente. Do
  original vêm o tema e a ideia de escolher o
  módulo certo.
- Os fatores 8 bytes por módulo, 10 bytes por
  módulo, parte baixa metade do endereço e
  2 bytes por número/par são valores redondos
  de exercício sobre esse conteúdo, declarados
  no enunciado de cada pergunta.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/zx81-module-selector.c`)
gera três versões, cada uma com fita gaming/TLOAD
e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zx81-module-selector.wav` / `.cas` | `zx81-module-selector-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zx81-module-selector-mono.wav` / `.cas` | `zx81-module-selector-mono-basic.wav` / `.cas` |
| SG6 em blocos | `zx81-module-selector-sg6.wav` / `.cas` | `zx81-module-selector-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `zx81-module-selector` | `$337C` |
| `zx81-module-selector-basic` | `$355A` |
| `zx81-module-selector-mono` | `$339F` |
| `zx81-module-selector-mono-basic` | `$357D` |
| `zx81-module-selector-sg6` | `$3520` |
| `zx81-module-selector-sg6-basic` | `$36FE` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, recalcula
  a resposta certa da forma e do valor
  perguntado, confere distratores distintos e
  na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota
  por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

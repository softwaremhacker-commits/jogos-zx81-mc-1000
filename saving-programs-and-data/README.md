# Saving Programs and Data — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 401 da frente ZX 81 - MC 1000. Guardar o programa
antes de desligar: listar no papel com `LLIST`, copiar a
tela com `COPY`, gravar na fita com `SAVE`, carregar com
`LOAD` pelo nome exato — e o jogador aponta o comando certo
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Carpenters
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título — só
o conto. Pela regra de troca da frente, ele foi substituído
por um programa ZX81 confirmado ainda não convertido:

- **Saving Programs and Data**, capítulo 15 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes, **1982**),
  páginas **45–49**;
- o corpo da edição confere a mecânica: `LLIST` e `LLIST n`
  listam o programa no papel da impressora ZX (ligada antes
  de ligar o ZX81) e `BREAK` para a impressão; `COPY` copia
  a tela inteira no papel, também como ordem dentro do
  programa; `SAVE "NOME"` grava na fita pelo MIC, com
  RECORD+PLAY e NEWLINE, 5 s de branco e listras na tela;
  `LOAD "NOME"` carrega pelo EAR, com volume a 3/4, agudos
  no máximo e graves no mínimo; com nome, o ZX81 ignora os
  outros programas e procura o certo — uma letra errada e
  nada carrega, e `LOAD ""` é menos seguro; os dados nas
  variáveis sobrevivem ao `SAVE` e voltam no `LOAD`, com
  `GOTO 100` mantendo `A=1 B=2 C=3` (`123GO`), enquanto
  `RUN`, `CLEAR` ou desligar apagam; deixar 5 s entre
  programas, programa de 1K grava em 15 a 20 s, o contador
  acha o início e a fita do ZX81 tem registro do conteúdo.

Anti-duplicado: slug `saving-programs-and-data`, título e
fonte livro+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo as
variantes `saving-programs`, `savingprogramsanddata` e
`saving programs and data` — livres. As irmãs da 401 que
reivindicaram `putting-in-data`, `sums-no-problem` e
`tidy-up-your-programs` em paralelo não colidem com este
(`putting-in-data` foi tentado antes e abandonado por já
estar reivindicado). A pasta reservada
`cogitado-carpenters-apprentice-rat/` foi renomeada para
`saving-programs-and-data/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 fitas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por um dos **7 temas**, em ciclo, com 4
  variantes cada e quatro linhas de situação:
  1. **LLIST NO PAPEL** — listar tudo ou desde a linha 30
     no papel, parar com `BREAK` e ligar a impressora
     `ANTES` de ligar o ZX81;
  2. **COPY DA TELA** — copiar a tela inteira no papel,
     `COPY` dentro do programa vale como `ORDEM` e o que
     sai é a `TELA`, não as linhas do `LLIST`;
  3. **SAVE NA FITA** — ligar MIC com MIC, apertar REC e
     PLAY e depois `ENTER`, os 5 s de `BRANCO` e as listras
     que dizem que está gravando (`SIM`);
  4. **LOAD DA FITA** — ligar EAR com EAR, nome errado
     carrega `NADA`, volume a `3/4` e graves no `MINIMO`;
  5. **NOME EXATO** — o `LOAD` com nome pula os outros e
     acha o `CERTO`, uma letra errada carrega `NADA`,
     `LOAD ""` é menos `SEGURO` e anotar o nome serve ao
     `LOAD`;
  6. **DADOS E GOTO** — depois de `SAVE` e `LOAD`, sair
     com `GOTO` (nunca `RUN`), o que apaga é `OFF`/`RUN`/
     `CLEAR` e `GOTO 100` imprime `123GO`;
  7. **ESPACO NA FITA** — deixar 5 s de `ESPACO` entre
     programas, 1K grava em 15 a 20 `SEG`, o contador acha
     o `INICIO` e a fita tem a `LISTA` do conteúdo.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` entre os **4 cartões** de comando em 2×2,
  embaralhados; **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra o comando certo
  (`ERA ...`).
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras nas variantes 1 e 3
  de cada tema. **Cota:** 6 fitas (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fitas/cota e vidas; a linha de
  informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro é um guia de impressora e fita para
  o ZX81; virou partida solo curta: 7 temas de 4 linhas
  com 4 variantes cada, cartões de comando, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do padrão da
  frente. Do original vêm `LLIST`/`LLIST n`/`BREAK`, o
  `COPY` da tela, o `SAVE` pelo MIC com RECORD+PLAY e
  NEWLINE, o `LOAD` pelo EAR com volume e tom ajustados, o
  nome exato que pula os outros programas, os dados que
  sobrevivem com `GOTO` e apagam com `RUN`/`CLEAR`/desligar,
  e os 5 s de espaço entre programas. As situações são
  novas e curtas para caber nos cartões; `NEWLINE` virou
  `ENTER` e desligar virou `OFF` nos cartões.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/saving-programs-and-data.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `saving-programs-and-data.wav` / `saving-programs-and-data.cas` | `saving-programs-and-data-basic.wav` / `saving-programs-and-data-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `saving-programs-and-data-mono.wav` / `saving-programs-and-data-mono.cas` | `saving-programs-and-data-mono-basic.wav` / `saving-programs-and-data-mono-basic.cas` |
| SG6 em blocos | `saving-programs-and-data-sg6.wav` / `saving-programs-and-data-sg6.cas` | `saving-programs-and-data-sg6-basic.wav` / `saving-programs-and-data-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (tema,
  situação, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `saving-programs-and-data` | `$34B5` |
| `saving-programs-and-data-basic` | `$3693` |
| `saving-programs-and-data-mono` | `$34D8` |
| `saving-programs-and-data-mono-basic` | `$36B6` |
| `saving-programs-and-data-sg6` | `$35E1` |
| `saving-programs-and-data-sg6-basic` | `$37BF` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tema e variante, recalcula o comando certo (LLIST, COPY,
  SAVE, LOAD, nome exato, dados/GOTO ou espaço na fita),
  confere que o cartão certo traz esse comando, move o
  cursor 2×2 nos quatro sentidos, confirma o comando certo
  até fechar a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e derrota
  por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

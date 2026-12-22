# A Little Punctuation Works Wonders — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 400 da frente ZX 81 - MC 1000. A página 3×5
está cheia de sinais de pontuação — `; , . : ? !` — e o
pedido no topo diz qual achar, pelo nome ou pelo efeito
que ele faz no `PRINT`, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bakers
Apprentice and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título —
só o conto. Pela regra de troca da frente, ele foi
substituído por um programa ZX81 confirmado ainda não
convertido:

- **A Little Punctuation Works Wonders**, capítulo 9 de
  **Robin Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **26–28**;
- o corpo da edição confere a mecânica: no `PRINT`, o
  ponto e vírgula cola o próximo item logo depois do
  anterior, sem mudar de linha; a vírgula salta para o
  começo da outra metade da linha (e vírgulas em grupo
  saltam de metade em metade); `TAB n;` salta para a
  coluna `n` (acima de 31, vale o resto da divisão por
  32); o ponto é o ponto decimal e `. : ?` nas cadeias
  são só literais, sem função especial.

Anti-duplicado: slug `a-little-punctuation-works-wonders`,
título e fonte livro+páginas 26–28 foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes com e sem hífen, com espaço e tudo
junto — livres. As irmãs da 400 reivindicaram em paralelo
`anyone-can-make-a-mistake`, `arrays-of-strings` e
`what-a-friendly-machine`, sem colisão com este. A pasta
reservada `cogitado-bakers-apprentice-rat/` foi renomeada
para `a-little-punctuation-works-wonders/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra a página 3×5 de sinais e o pedido no
  topo: **QUERO ;**, **QUERO ,**, **QUERO . PONTO**,
  **QUERO : 2 PONTOS**, **QUERO ?** ou **QUERO !**. No
  difícil, o pedido de `;` e de `,` pode vir pelo efeito:
  **COLA O PROXIMO** ou **SALTA MEIA LINHA**. O pedido
  nasce de uma casa sorteada, logo sempre há pelo menos
  um sinal certo — qualquer casa com o sinal pedido vale.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor
  `>` casa a casa pela grade 3×5; **M** (ou fogo) marca o
  sinal. Marcar sinal errado ou deixar o tempo acabar
  custa uma vida e mostra uma casa que servia.
- **Nível:** fácil dá 20 s e só 4 tipos de sinal
  (`; , . :`), normal 15 s e os 6 tipos, difícil 10 s, os
  6 tipos e pedidos pelo efeito.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10
  por acerto da sequência e 50 extras no pedido pelo
  efeito. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina a pontuação do `PRINT` no
  ZX81 BASIC; virou partida solo curta: a página 3×5 de
  sinais é a tela do jogo, e pedidos pelo nome ou pelo
  efeito, cursor casa a casa, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente. Do
  original vêm os efeitos do `;` (colar) e da `,` (saltar
  meia linha) e os literais `. : ?`. O `TAB n` do capítulo
  fica citado na origem, sem virar mecânica.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C
(`src/a-little-punctuation-works-wonders.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-little-punctuation-works-wonders.wav` / `a-little-punctuation-works-wonders.cas` | `a-little-punctuation-works-wonders-basic.wav` / `a-little-punctuation-works-wonders-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-little-punctuation-works-wonders-mono.wav` / `a-little-punctuation-works-wonders-mono.cas` | `a-little-punctuation-works-wonders-mono-basic.wav` / `a-little-punctuation-works-wonders-mono-basic.cas` |
| SG6 em blocos | `a-little-punctuation-works-wonders-sg6.wav` / `a-little-punctuation-works-wonders-sg6.cas` | `a-little-punctuation-works-wonders-sg6-basic.wav` / `a-little-punctuation-works-wonders-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pedido,
  grade, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `a-little-punctuation-works-wonders` | `$2E47` |
| `a-little-punctuation-works-wonders-basic` | `$3025` |
| `a-little-punctuation-works-wonders-mono` | `$2E6A` |
| `a-little-punctuation-works-wonders-mono-basic` | `$3048` |
| `a-little-punctuation-works-wonders-sg6` | `$2F73` |
| `a-little-punctuation-works-wonders-sg6-basic` | `$3151` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  pedido, casa alvo e grade, confere que o alvo tem o
  sinal pedido e que tipos/iguais batem, move o cursor
  3×5 nos quatro sentidos, marca o sinal certo até fechar
  a cota de 6 pelo teclado e um pelo joystick 1, além de
  Q inerte, pausa, cota 10 e derrota por erros:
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

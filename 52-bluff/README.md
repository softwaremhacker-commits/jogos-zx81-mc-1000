# 52 Bluff — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 290 da frente ZX 81 - MC 1000. Duas cartas
viradas na mesa: aposte quanto quiser que a terceira
carta cai entre as duas — acertando, a banca ganha o
dobro da aposta; errando, perde a aposta. Quebre a
banca sem zerar a sua.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Kid and
the Goat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **52 Bluff**, listagem **ZX81** de **Tim Hartnell**;
- livro ***Making the Most of Your ZX81*** (Reston,
  1981), capítulo **Strings and Ladders**, páginas
  **56–57**;
- o corpo do capítulo confere a mecânica: o computador
  vira duas cartas (valores de 1 a 13, distintas) e o
  jogador aposta quanto quiser — inclusive nada — que a
  terceira carta, também distinta das duas, cai entre
  elas; acertando, ganha o dobro da aposta; errando,
  perde a aposta; aposta zero é chamada de covarde. A
  banca inicial é 30 e quebrar a banca é passar de 199;
  ficar abaixo de 1 é falência. O texto destaca que dá
  para julgar a chance pelo tamanho do intervalo entre
  as cartas e ajustar a aposta, ou nem apostar.

Anti-duplicado: slug `52-bluff`, título e fonte
livro+capítulo+páginas foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados: Hot Sauce, do mesmo livro (outro conversor
da sequência 290 ficou com o slug durante o trabalho, e
o substituto foi abandonado conforme a regra da frente),
Hunting on a Grid, do mesmo livro (repete Hurkle e
3D Hunt já convertidos) e Snakes and Ladders e Road
Race, do mesmo capítulo (já convertidos). A pasta final
`52-bluff/` só foi criada após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo do capítulo, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 bancas quebradas), **H**
  abre a ajuda e **ENTER** começa no teclado. Começar
  pelo joystick 1 também é possível — quem começa escolhe
  o controle, sem misturar.
- Cada mão vira duas cartas distintas de **A a K**. A
  linha de opções mostra o intervalo (ex.: `ENTRE 5 E 10`)
  e a aposta atual. **O/P** ajusta a aposta de 1 em 1,
  **A/Z** de 10 em 10, entre **0 e a banca**; **M** (ou
  fogo) vira a terceira carta. No joystick 1, as direções
  e o fogo fazem o mesmo.
- Terceira carta **entre** as duas: a banca ganha o
  **dobro da aposta** e a mão vale 10 + aposta + 5 por
  carta do intervalo. **Fora**: perde a aposta. Aposta
  **zero** é covardia: não ganha nem perde, só passa a
  mão — útil quando as cartas saem coladas.
- A banca começa em **30**. Atingir a **meta** quebra a
  banca: **100** no fácil, **150** no normal e **200** no
  difícil (a meta original, passar de 199). Banca zerada
  ou tempo esgotado (**60/50/40 s** por rodada conforme o
  nível) custa uma vida. O **carteador** cruza o topo de
  tempos em tempos e rouba **5 s** do relógio.
- **Cota:** 2 bancas quebradas (padrão) ou 3. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bancas/cota e vidas; as linhas
  de informação mostram a meta e tempo/banca.

## Adaptações declaradas

- Metas de 100/150 por nível, tempo por rodada, o
  carteador que rouba 5 s, pontos por mão, vidas, cota
  de 2/3 bancas e bônus — acréscimos do padrão da frente
  para partida solo curta. Do original vêm as duas cartas
  distintas de 1 a 13, a aposta livre entre 0 e a banca,
  o pagamento em dobro, a perda da aposta, a covardia da
  aposta zero, a banca inicial de 30, a meta de passar de
  199 no difícil e a falência abaixo de 1.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) e
  cartas desenhadas próprias.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/52-bluff.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `52-bluff.wav` / `52-bluff.cas` | `52-bluff-basic.wav` / `52-bluff-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `52-bluff-mono.wav` / `52-bluff-mono.cas` | `52-bluff-mono-basic.wav` / `52-bluff-mono-basic.cas` |
| SG6 em blocos | `52-bluff-sg6.wav` / `52-bluff-sg6.cas` | `52-bluff-sg6-basic.wav` / `52-bluff-sg6-basic.cas` |

Na CG6, mesa azul, cartas amarelas com naipe e verso
vermelhos, fichas vermelhas e textos amarelos/vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `52-bluff` | `$326A` |
| `52-bluff-basic` | `$3448` |
| `52-bluff-mono` | `$31F9` |
| `52-bluff-mono-basic` | `$33D7` |
| `52-bluff-sg6` | `$3235` |
| `52-bluff-sg6-basic` | `$3413` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê as cartas, passa com aposta zero nas mãos ruins,
  aposta tudo nas boas e quebra as bancas pelo teclado e
  pelo joystick 1, além de aposta travada entre 0 e a
  banca, mão covarde, mão perdida pagando a aposta, mão
  ganha pagando o dobro, carteador roubando 5 s, tempo
  esgotado, pausa, cota 3, meta do difícil e derrota por
  falência:
  - CG6: **116/116**;
  - RG6: **117/117** (checagem extra preto sobre branco);
  - SG6: **116/116**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

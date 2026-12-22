# Useful Subroutines — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 392 da frente ZX 81 - MC 1000. A **seção de
subrotinas úteis** do livro original vira partida: a tela
mostra um valor **K** e uma fórmula de destino de chamada
— **GOSUB 10×K+50**, **GOSUB 100×K+900** ou
**GOSUB 1000−10×K** (na tela, “10XK”, pois a fonte de
blocos não tem asterisco) — e o jogador escolhe, entre
**quatro cartões**, a **linha destino exata** antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Milliner and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Useful Subroutines**, seção do livro **Making the
  Most of Your ZX81**, de Tim Hartnell (Reston, **1981**),
  páginas **97–99** (sumário, p. 97);
- o corpo da edição confere a mecânica: a seção reúne
  subrotinas úteis e mostra o destino de um GOSUB
  calculado por fórmula a partir de um número sorteado
  (o exemplo do livro é GOSUB 10×K+50, com a variante
  GOSUB 5×J e a observação de que a manipulação pode ser
  múltiplo, múltiplo mais soma ou subtração), além de
  READ/DATA por fatiamento de string e renumeração em
  passos de 10.

Anti-duplicado: slug `useful-subroutines`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`useful-subroutine`, `usefulsubroutines` e `subroutines`
(sem ocorrência como jogo convertido); as páginas 97–99
desse livro estavam livres para este título. A pasta
reservada `cogitado-milliner-rat/` foi renomeada para
`useful-subroutines/` só após confirmar que o destino não
existia; as irmãs da sequência 392 reivindicaram em
paralelo `indy-the-skater`, `sines` e `variance`, sem
colisão com este título. Candidatos descartados na
conferência do corpo: “Ladders” (Sinclair Programs,
junho/1984, p. 19) é Spectrum, e “Strings and Ladders”
do mesmo livro é seção que contém Snakes and Ladders,
Roadrace e 52 Bluff, já convertidos.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 chamadas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **“K = …”**, a fórmula da vez
  (“GOSUB 10XK+50”, “GOSUB 100XK+900” ou
  “GOSUB 1000-10XK”) e **quatro cartões** em grade 2×2
  com linhas destino (“L=…”) e o cursor “>” no cartão
  escolhido. Os três distratores são o destino mais ou
  menos um passo da fórmula (10 ou 100), dois passos e
  10 — sempre os quatro distintos e positivos, para
  haver uma só resposta certa.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e vem uma chamada nova.
  Erro ou tempo esgotado mostra “ERA OUTRA LINHA!”, zera
  a sequência e custa **uma vida**.
- **Nível (A):** no fácil, só GOSUB 10×K+50 com K de 1 a
  6 e 20 segundos; no normal, as três fórmulas sorteadas
  com K de 1 a 9 e 15 segundos; no difícil, as três
  fórmulas com K de 3 a 14 e 10 segundos.
- **Cota:** 6 chamadas certas (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número da chamada, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era uma seção de referência sem jogador: ele
  apresentava as subrotinas e os truques de destino
  calculado para o leitor usar nos próprios programas. O
  K sorteado, escolher a linha destino exata entre quatro
  cartões, os distratores por passo da fórmula, as três
  fórmulas por nível (a primeira é o exemplo do livro; as
  outras seguem as formas de múltiplo mais soma e de
  subtração que o livro descreve), o tempo por chamada,
  as vidas, a cota de 6/10 chamadas, os pontos e os bônus
  são acréscimos do padrão da frente para partida solo
  curta. Do original vêm o tema das subrotinas úteis e o
  destino de GOSUB calculado por fórmula.
- Na SG6 a tela vai em blocos, com fórmula, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/useful-subroutines.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `useful-subroutines.wav` / `useful-subroutines.cas` | `useful-subroutines-basic.wav` / `useful-subroutines-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `useful-subroutines-mono.wav` / `useful-subroutines-mono.cas` | `useful-subroutines-mono-basic.wav` / `useful-subroutines-mono-basic.cas` |
| SG6 em blocos | `useful-subroutines-sg6.wav` / `useful-subroutines-sg6.cas` | `useful-subroutines-sg6-basic.wav` / `useful-subroutines-sg6-basic.cas` |

Na CG6, fundo azul com fórmula e cartões amarelos e os
destaques em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (fórmula,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `useful-subroutines` | `$2DBA` |
| `useful-subroutines-basic` | `$2F98` |
| `useful-subroutines-mono` | `$2DE6` |
| `useful-subroutines-mono-basic` | `$2FC4` |
| `useful-subroutines-sg6` | `$2EE6` |
| `useful-subroutines-sg6-basic` | `$30C4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê K, tipo da fórmula, destino, cartões e cursor da
  memória e confere que o destino certo bate com a
  fórmula (10×K+50 no fácil; a fórmula da vez no normal),
  que os quatro cartões são distintos e que os
  distratores são o destino ±10 ou ±20 no fácil —
  movimentos do cursor nas quatro direções, Q inerte no
  teclado, cota de 6 chamadas pelo teclado com vida extra
  na metade, pausa, cota 10, acerto pelo joystick 1 e
  derrota por erros:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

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

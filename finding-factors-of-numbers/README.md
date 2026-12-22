# Finding Factors of Numbers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 381 da frente ZX 81 - MC 1000. Um número é
sorteado para fatorar por divisões sucessivas: o fator da
vez começa em 2 e você decide, a cada passo, se ele divide
o resto ou se passa ao próximo fator. Decisão errada, ou
tempo esgotado, custa uma vida. Resto 1 ou resto primo
completa o número.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Gardener and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Finding Factors of Numbers**, programa **ZX81 1K**
  número **7** do Apêndice 3 (*Programs for the ZX81*) de
  ***ZX81 BASIC Book***, de **Robin Norman**;
- editora **Newnes Microcomputer Books**, **1982**,
  páginas **128–129**;
- o corpo do livro confere a mecânica: fatoração por
  iteração, dividindo por 2 até não dar, depois por 3 e
  assim por diante, anunciando número primo se não houver
  fator além do próprio número; a versão melhorada do
  livro pula os pares depois do 2 e para na raiz quadrada
  do resto.

Anti-duplicado: slug `finding-factors-of-numbers`, título
e fonte livro+programa+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo as variantes com e sem hífen e tudo junto —
livres. *Factors*, de Sinclair Programs, já convertido, é
outro jogo. A pasta reservada `cogitado-gardener-rat/` foi
renomeada para `finding-factors-of-numbers/` só após
confirmar que o destino não existia e que as pastas irmãs
da sequência 381 não haviam reivindicado o título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 números), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- As linhas de informação mostram `FATORAR N` e
  `R resto F fator T tempo`. **M** (ou fogo) **divide** o
  resto pelo fator da vez; **P** (ou direita do joystick
  1) **passa ao próximo fator** — 2, depois só ímpares,
  como a versão melhorada do livro. Dividir certo vale
  **20 pontos** e mantém o mesmo fator, para dividir até
  não dar mais; passar certo vale **5 pontos**.
- O **quadro 0–99** marca em vídeo inverso os fatores já
  achados (o **1** já vem marcado, pois a fatoração
  começa por 1) e o cursor emoldura o fator da vez.
- Dividir por quem **não divide**, passar por quem
  **divide**, ou deixar o **tempo esgotar**, custa **uma
  vida** e sorteia um número novo. Resto **1** completa o
  número; se o fator ao quadrado passar do resto, o resto
  é **primo** e também completa, com **30 pontos** extras.
  Completar vale **100 pontos** mais o tempo restante
  dividido por 10.
- **Nível (A):** número sorteado como produto de dois
  fatores nas faixas 2–9 × 6–15 / 3–12 × 9–24 /
  6–19 × 15–40 e tempo por número de 45/40/30 segundos
  (fácil/normal/difícil).
- **Cota:** 6 números (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, números/cota e vidas.

## Adaptações declaradas

- O original recebia o número digitado e só imprimia a
  fatoração, sem decisão, pontuação nem tempo. O número
  sorteado, a decisão divide/passa a cada fator, o erro
  que custa vida, o tempo por número, os níveis, as
  vidas, a cota de 6/10 números, os pontos e os bônus são
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm a divisão sucessiva começando em 2, o
  anúncio do resto primo, pular os pares depois do 2 e
  parar na raiz quadrada do resto.
- O quadro 0–99 com fatores em vídeo inverso é a forma de
  mostrar os fatores achados; fator ou resto primo acima
  de 99 não aparece no quadro, mas vale normalmente.
- Na SG6 o quadro vai em blocos (ponto = número, bloco
  cheio = fator achado, vermelho = fator da vez) e resto,
  fator e tempo aparecem na linha de informação, pois
  dígitos de dois algarismos não cabem legíveis em blocos
  3×3.
- Controles do MC-1000 (M/P ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/finding-factors-of-numbers.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `finding-factors-of-numbers.wav` / `.cas` | `finding-factors-of-numbers-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `finding-factors-of-numbers-mono.wav` / `.cas` | `finding-factors-of-numbers-mono-basic.wav` / `.cas` |
| SG6 em blocos | `finding-factors-of-numbers-sg6.wav` / `.cas` | `finding-factors-of-numbers-sg6-basic.wav` / `.cas` |

Na CG6, quadro azul com números amarelos, fatores achados
invertidos em amarelo com dígitos azuis e fator da vez
emoldurado de vermelho. Na RG6, números pretos sobre
fundo branco, fatores invertidos em preto com dígitos
brancos. Na SG6, o quadro em blocos sobre fundo preto,
com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas do quadro
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `finding-factors-of-numbers` | `$2EDC` |
| `finding-factors-of-numbers-basic` | `$30BA` |
| `finding-factors-of-numbers-mono` | `$2EFD` |
| `finding-factors-of-numbers-mono-basic` | `$30DB` |
| `finding-factors-of-numbers-sg6` | `$2F00` |
| `finding-factors-of-numbers-sg6-basic` | `$30DE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  resto e fator da memória e decide divide/passa com
  M/P ou fogo/direita — erro proposital, cota de 6 números
  pelo teclado com vida extra na metade, pausa, cota 10,
  acerto pelo joystick 1 e derrota por erros:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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

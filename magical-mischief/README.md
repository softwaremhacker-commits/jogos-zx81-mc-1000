# Magical Mischief — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 338 da frente ZX 81 - MC 1000. Dois truques
alternados: deixe o quadrado 3×3 todo preto, menos o
centro branco, e depois vire o início da fila de números
até ela ficar de 1 a 9 — dentro dos movimentos e do tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Pig and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in confirmado ainda não convertido:

- **Magical Mischief**, de **Kar Wing Wong**, do Canadá;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1982** (volume 1, número 2),
  páginas **96–97**;
- o corpo da edição confere: são dois programas de
  quebrar a cabeça para **ZX80 1K** — **Magic Square** e
  **ZX Reverse** — com conversão fácil para o **ZX81**
  indicada no próprio artigo. No Magic Square, a grade
  3×3 parcialmente preta deve ficar toda preta, exceto o
  centro branco, apertando casas de 1 a 9: canto inverte
  seu quadrante, borda inverte o lado inteiro e centro
  inverte a cruz. No ZX Reverse, uma sequência embaralhada
  de 1 a 9 deve voltar à ordem virando o prefixo indicado
  pelo número escolhido, no menor número de movimentos.

Anti-duplicado: slug `magical-mischief`, título, os dois
programas (`magic-square` e `zx-reverse` também livres) e
a fonte revista+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas `sequencia-*/`,
incluindo variantes de grafia com e sem hífen — livres.
Candidato descartado: Pig Latin, da mesma revista, já
convertido como `pig-latin-generator`. A pasta reservada
`cogitado-pig-dog/` foi renomeada para
`magical-mischief/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 truques), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- As rodadas alternam os dois truques. **Magic Square**
  (rodadas ímpares): **O/P/A/Z** move o cursor na grade
  3×3 (a casa escolhida pisca) e **M** (ou fogo) aperta a
  casa — canto inverte o quadrante 2×2, borda inverte o
  lado inteiro, centro inverte a cruz. O alvo é tudo preto
  menos o centro branco. **ZX Reverse** (rodadas pares):
  os números 1 a 9 viram barras e a mensagem mostra a
  sequência (`VIRA5 678935421`); **O/P/A/Z** escolhe
  quantos do início viram (2 a 9, marcados no topo) e
  **M** (ou fogo) vira esse prefixo. O alvo é 123456789.
  No joystick 1, as direções e o fogo fazem o mesmo.
- Fechar o truque vale **100 pontos**, mais **2 por
  segundo** restante e **5 por movimento** que sobrou.
  Cada casa/número certo novo rende **10 pontos**.
- **Nível (A):** fácil embaralha com **3 apertos / 4
  viradas**, dá **20 movimentos** e **75 s**; normal,
  **5/6**, **16 movimentos** e **60 s**; difícil, **7/8**,
  **12 movimentos** e **45 s**. O embaralhamento parte do
  alvo, então sempre há solução dentro do orçamento.
  Sem movimentos ou sem tempo, perde-se uma vida.
- **Cota:** 6 truques (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, truques/cota e vidas; as linhas
  de informação mostram tempo e movimentos restantes
  (`TEMPO 74 MOV 20`) e a mensagem mostra a casa ou a
  sequência escolhida.

## Adaptações declaradas

- Os dois programas do artigo viraram rodadas alternadas
  de uma partida só, com cursor, embaralhamento a partir
  do alvo, orçamento de movimentos, tempo e níveis,
  cota de 6/10 truques, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta.
  Do original vêm a grade 3×3 com alvo tudo preto menos o
  centro, as três regras de inversão e a fila 1–9 virada
  pelo prefixo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/magical-mischief.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `magical-mischief.wav` / `magical-mischief.cas` | `magical-mischief-basic.wav` / `magical-mischief-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `magical-mischief-mono.wav` / `magical-mischief-mono.cas` | `magical-mischief-mono-basic.wav` / `magical-mischief-mono-basic.cas` |
| SG6 em blocos | `magical-mischief-sg6.wav` / `magical-mischief-sg6.cas` | `magical-mischief-sg6-basic.wav` / `magical-mischief-sg6-basic.cas` |

Na CG6, fundo azul, barras e casas vermelhas, verdes e
amarelas e textos amarelos e vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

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
| `magical-mischief` | `$3591` |
| `magical-mischief-basic` | `$376F` |
| `magical-mischief-mono` | `$3583` |
| `magical-mischief-mono-basic` | `$3761` |
| `magical-mischief-sg6` | `$35CC` |
| `magical-mischief-sg6-basic` | `$37AA` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a grade e a sequência, resolve o quadrado por busca e o
  reverso por busca bidirecional — fecha a cota de 6
  truques pelo teclado e um truque pelo joystick 1, além
  de metade da cota com vida extra, pausa, cota 10, tempo
  esgotado no difícil e derrota sem movimentos:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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

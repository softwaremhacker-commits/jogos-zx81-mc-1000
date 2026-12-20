# Owzat — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 291 da frente ZX 81 - MC 1000. Críquete de dado:
some corridas com o dado, mas o 5 é apelação — “Owzat!” — e
um segundo dado decide se o rebatedor está fora.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Lark and the
Young Ones”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Owzat**, de **Nick Gray**, type-in **ZX81** de **1K**;
- revista ***Sinclair Programs***, edição de
  **julho/agosto de 1982**, página **40**;
- o corpo da edição descreve o jogo de críquete de dado: a
  entrada de um time de 10 rebatedores corre até o total, o
  dado 5 dispara a apelação “Owzat” e um segundo dado decide
  “not out” (1–2) ou “out” (3–6); a revista confirma que o
  programa cabe no ZX81 de 1K.

Anti-duplicado: slug `owzat`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados na mesma edição: Ol' Faithful (no corpo é
programa ZX80, não ZX81), Cover the Box (é o Shut the Box já
convertido) e Morse Code (colide com o Morse Trainer já
convertido). A pasta reservada
`the-lark-and-the-young-ones/` foi renomeada para `owzat/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (60 ou 100 corridas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo joystick
  1 também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe a postura do rebatedor — **defesa**,
  **normal** ou **ataque** (os três cartões na parte de
  baixo da tela; **A** vai direto ao ataque e **Z** à
  defesa) — e **M** (ou fogo) lança o dado da bola. No
  joystick 1, as direções e o fogo fazem o mesmo.
- Dado **1, 2, 3, 4 ou 6** soma corridas: na defesa, no
  máximo 2; no ataque, o valor mais 2. Dado **5** é
  apelação **“OWZAT!”**: um segundo dado decide — se sair no
  limiar do nível ou acima, o rebatedor está fora; abaixo,
  “não fora” e o jogo segue sem corridas na bola.
- **Níveis:** fácil tem 90 bolas e limiar de apelação 5,
  normal tem 60 bolas e limiar 3 (o do original: fora com
  3–6 no segundo dado) e difícil tem 40 bolas e limiar 2. A
  defesa sobe o limiar em 2 (teto 6) e o ataque desce em 1
  (piso 1): atacar rende mais corridas, mas arrisca mais na
  apelação.
- São **10 rebatedores** (fileira no alto da tela: moldura
  espera, cruz está rebatendo, xis está fora). A partida é
  perseguir a **cota** de 60 ou 100 corridas antes de perder
  todos os rebatedores ou acabarem as bolas. Na metade da
  cota entra um rebatedor reserva. Cumprir a cota dá bônus
  de 300 mais 100 por rebatedor restante; cada corrida vale
  10 pontos, com 20 extras quando o dado mostra 4 ou 6.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, corridas/cota e rebatedores
  restantes; as linhas de informação mostram bolas
  restantes, rebatedores fora, o dado e a postura.

## Adaptações declaradas

- Do original vêm o críquete de dado, o time de 10
  rebatedores, o 5 como apelação e o segundo dado decidindo
  fora ou não fora, com o limiar 3 do nível normal igual ao
  da descrição da revista.
- O original corria sozinho até o fim da entrada e repetia
  para o time adversário. Aqui a partida solo é perseguir a
  cota de 60/100 corridas com bolas limitadas por nível; a
  postura defesa/normal/ataque, os limiares por nível e
  postura, o rebatedor reserva na metade da cota, pontos e
  bônus são acréscimos do padrão da frente para partida
  curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/owzat.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `owzat.wav` / `owzat.cas` | `owzat-basic.wav` / `owzat-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `owzat-mono.wav` / `owzat-mono.cas` | `owzat-mono-basic.wav` / `owzat-mono-basic.cas` |
| SG6 em blocos | `owzat-sg6.wav` / `owzat-sg6.cas` | `owzat-sg6-basic.wav` / `owzat-sg6-basic.cas` |

Na CG6, campo verde, rebatedores, dado e cartões amarelos,
textos de informação vermelhos e moldura vermelha na postura
escolhida. Na RG6, desenho preto sobre fundo branco. Na SG6,
peças amarelas em blocos sobre fundo preto, com o placar
também em blocos.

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
| `owzat` | `$327F` |
| `owzat-basic` | `$345D` |
| `owzat-mono` | `$3283` |
| `owzat-mono-basic` | `$3461` |
| `owzat-sg6` | `$2F92` |
| `owzat-sg6-basic` | `$3170` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  escolhe a postura de ataque e lança o dado até cumprir a
  cota de 60 corridas pelo teclado, lança pelo joystick 1,
  além de pausa, cota 100 e derrota no difícil com defesa
  (as 40 bolas acabam antes da cota de 100):
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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

# Insulter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 415 da frente ZX 81 - MC 1000. O psiquiatra do
consultório não quer curar ninguém: ele insulta o paciente no
divã, e você responde com espírito e calma, sem se submeter
nem perder a paciência.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Knights
Apprentice and the Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título — o jogo localizado com
nome parecido é *Knight's Apprentice: Memorick's Adventures*
(Xbox, 2004), sem rato e sem ZX81. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Insulter**, de **Simon Brodbeck**, type-in **ZX81 16K**;
- revista ***Sinclair Programs***, edição de **abril de
  1985**, página **52**;
- o corpo da edição confere a mecânica: um psiquiatra estilo
  Eliza, mas insultador — chama o paciente de “verme” logo de
  cara, zomba dos problemas dele e tenta antagonizar quem
  roda o programa, em conversa digitada.

É distinto do **Eliza** já convertido no conjunto (Sinclair
Softech, TS1000): título, autor e fonte são outros.

Anti-duplicado: slug `insulter`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidatos
descartados por já terem sido convertidos a partir da mesma
fonte com outro nome no sumário ou no corpo da edição: Inca
Tomb (é o Aztec Tomb de *Sinclair Programs*, abril/1984,
p. 18), Van Helsing and the Vampires (já convertido como
Vanhelsing, agosto/1984, p. 39), Star Score (é o Star Dodge
de Paul O'Kane, junho/1985) e Knockout Fred and the
Circlemen (já convertido como Knockout Fred, março/1985). A
pasta reservada `cogitado-knights-apprentice-rat/` foi
renomeada para `insulter/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública do
corpo da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 sessões), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A cada troca o psiquiatra solta um insulto e aparecem
  **3 respostas**. **A/Z** (ou cima/baixo, também O/P e
  esquerda/direita) escolhe, **M** ou fogo fala a resposta.
  No joystick 1, as direções e o fogo fazem o mesmo.
- Só uma resposta é a **espirituosa e calma**: ela conta
  acerto e vale 50 pontos mais 5 por segundo restante.
  Submeter-se (“DESCULPE”, “SOU MESMO”) ou revidar sem
  graça custa **paciência** — e deixar o tempo acabar
  também.
- **5 acertos fecham a sessão** (+200 mais 50 por ponto de
  paciência restante). Paciência zerada custa uma vida e a
  sessão recomeça.
- **Nível (A):** tempo por resposta de **15/10/7 segundos**
  e paciência de **4/3/2** (fácil/normal/difícil).
- **Cota (B):** 4 sessões (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, sessões/cota e vidas; as linhas de
  informação mostram o insulto e `AC 2/5 T15 P3` (acertos,
  tempo e paciência).

## Adaptações declaradas

- A conversa digitada do original virou **duelo de respostas
  com 3 opções**, para caber no controle por teclado/joystick
  do padrão da frente; as frases são próprias, em português
  sem acentos, sem copiar as do type-in.
- Sessões de 5 acertos, paciência, tempo por resposta,
  níveis, cota de 4/6 sessões, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta. Do
  original vêm o psiquiatra insultador estilo Eliza, o
  paciente no divã e o tom de zombaria dos problemas dele.
- Controles do MC-1000 (A/Z/O/P, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/insulter.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `insulter.wav` / `insulter.cas` | `insulter-basic.wav` / `insulter-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `insulter-mono.wav` / `insulter-mono.cas` | `insulter-mono-basic.wav` / `insulter-mono-basic.cas` |
| SG6 em blocos | `insulter-sg6.wav` / `insulter-sg6.cas` | `insulter-sg6-basic.wav` / `insulter-sg6-basic.cas` |

Na CG6, consultório azul, rostos e textos amarelos, corpos e
quadros vermelhos, divã e plantas verdes. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas, e as linhas de texto só quando mudam.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `insulter` | `$333F` |
| `insulter-basic` | `$351D` |
| `insulter-mono` | `$32E4` |
| `insulter-mono-basic` | `$34C2` |
| `insulter-sg6` | `$32A5` |
| `insulter-sg6-basic` | `$3483` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  insulto e a posição da resposta certa, escolhe com A/Z (ou
  joystick) e fala com M/fogo — fecha a cota de 4 sessões
  pelo teclado e uma sessão pelo joystick 1, além de
  resposta errada, tempo esgotado, pausa, cota 6 e derrota
  por paciência zerada:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre branco);
  - SG6: **94/94**.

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

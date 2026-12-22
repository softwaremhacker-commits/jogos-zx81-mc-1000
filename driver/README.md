# Driver — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 549 da frente ZX 81 - MC 1000. O carro anda
sozinho pela pista: inverta o sentido na hora certa,
desvie dos cones que descem e das bordas, e junte as
ultrapassagens da cota.

## Origem e troca declarada

O cogitado reservado da sequência era **“Beavertonmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Driver**, de **Neil Dewhurst**, na coluna **Just for
  Fun** da revista ***SYNC***, **vol. 3, no. 1,
  janeiro/fevereiro de 1983, pp. 16–19** (o Driver fecha a
  coluna, na p. 19; republicado de *The Ultimate Magazine*
  com permissão, segundo a própria edição);
- o corpo da edição confirma que é ZX81 — o texto diz que
  o programa usa os gráficos do ZX81 e o `SCROLL` para a
  pista em movimento — e confere a mecânica: você está ao
  volante de um carro de corrida numa pista perigosa, o
  carro **anda para a esquerda sozinho**, **qualquer tecla
  faz ele andar para o outro lado**, é preciso evitar os
  obstáculos a caminho da linha de chegada e o placar
  aparece quando você bate; qualquer tecla recomeça.

Anti-duplicado: slug `driver`, título, variantes de grafia
com e sem hífen e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Alley Driver, Night Driver e
Grand Prix Driver são outros jogos, já convertidos.
Candidatos descartados na conferência do corpo da edição:
Ol' Faithful e Stopwatch (são ZX80, apesar do sumário),
Generate e Pipeline (Spectrum), Alphabet Sort (= Alphabetical
Sorting, já convertido), Skittles e Space Shootdown (já
convertidos) e Weather Forecast (= Weather Predictor). A
pasta reservada `cogitado-beavertonmen-apprentice-rat/` foi
renomeada para `driver/` só após confirmar que o destino
não existia, sem colisão com as pastas paralelas da
sequência 549.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 ultrapassagens), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O carro fica na fileira de baixo da pista 20×10 e **anda
  sozinho**, um passo de cada vez, começando para a
  **esquerda**, como no original. **M** (ou fogo) **inverte
  o sentido** — é o “qualquer tecla” do type-in. **O/P** (ou
  esquerda/direita do joystick 1) aponta o sentido direto.
- Os **cones descem** a pista a cada passo do carro. Bater
  num cone ou numa **borda** da pista custa uma vida. Cone
  que passa pelo carro vale uma **ultrapassagem** e **25
  pontos**; cada passo vale 2 pontos.
- A cada 5 ultrapassagens desce uma **bandeira**: pegá-la
  vale **50 pontos**.
- **Nível:** fácil/normal/difícil muda a velocidade do passo
  e o teto de cones ao mesmo tempo na pista (3/4/5).
- **Cota:** 12 ultrapassagens (padrão) ou 20. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, ultrapassagens/cota e vidas; as
  linhas de informação mostram ultrapassagens e distância
  percorrida com as batidas (`DIST 6 B0`).

## Adaptações declaradas

- Do original vêm o carro que anda sozinho para a esquerda,
  a inversão de sentido por tecla, os obstáculos na pista
  com rolagem e o placar ao bater. Nesta conversão a pista
  virou vertical em arena 20×10, os obstáculos são cones que
  descem, a inversão ficou no **M/fogo** (com O/P apontando
  o sentido como acréscimo), e a linha de chegada virou a
  cota de ultrapassagens.
- Bandeira bônus, cota de 12/20 ultrapassagens, níveis,
  vidas, pontos e bônus são acréscimos do padrão da frente
  para partida solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1). Textos em
  português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/driver.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `driver.wav` / `driver.cas` | `driver-basic.wav` / `driver-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `driver-mono.wav` / `driver-mono.cas` | `driver-mono-basic.wav` / `driver-mono-basic.cas` |
| SG6 em blocos | `driver-sg6.wav` / `driver-sg6.cas` | `driver-sg6-basic.wav` / `driver-sg6-basic.cas` |

Na CG6, grama verde, pista azul, carro, bordas e faixa
amarelos, cones vermelhos. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a cena alterada é redesenhada a
  cada passo.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `driver` | `$2D9A` |
| `driver-basic` | `$2F78` |
| `driver-mono` | `$2DBD` |
| `driver-mono-basic` | `$2F9B` |
| `driver-sg6` | `$2DA2` |
| `driver-sg6-basic` | `$2F80` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  carro, sentido e cones e escolhe o sentido com busca de
  caminho seguro — fecha a cota de 12 ultrapassagens pelo
  teclado e uma ultrapassagem pelo joystick 1, além de carro
  andando sozinho, Q inerte, O/P apontando, M invertendo,
  metade com vida extra, pausa, cota 20 e derrota batendo na
  borda até zerar as vidas:
  - CG6: **87/87**;
  - RG6: **88/88** (checagem extra preto sobre branco);
  - SG6: **87/87**.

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

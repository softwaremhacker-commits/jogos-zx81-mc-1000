# A Chancy Business — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 395 da frente ZX 81 - MC 1000. O dado do
capítulo gira sem parar de **1 a 6** e o jogador o para
na **face pedida** — reflexo, não sorte pura: quem manda
é o instante do aperto.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Perfumer
and the Rat”** (conto/fábula clássica). Não foi
localizada edição ZX81/TS1000 confirmada desse título —
só o conto. Pela regra de troca da frente, ele foi
substituído por um programa ZX81 confirmado ainda não
convertido:

- **A Chancy Business**, capítulo 20 de **Robin Norman**,
  no livro **ZX81 BASIC Book** (Newnes, **1982**),
  páginas **66–69**;
- o corpo da edição confere a mecânica: o dado com
  `INT(RND*6+1)` dando de 1 a 6 (com a tabela
  RND → RND*6 → RND*6+1 → INT), o exercício da roleta
  de **0 a 36**, a constelação com `TAB RND*31`, o
  desvio aleatório entre o caminho bonito (“pretty
  way”) e o atalho (“shortcut”) na volta para casa e o
  saco de blocos pretos, cinzentos e xadrez sorteados
  por `GOTO` aleatório.

Anti-duplicado: slug `a-chancy-business`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes
sem hífen, com espaço e tudo junto — livres. Candidatos
descartados na conferência: *Lunar Landing* (vizinho do
`lunar-lander`/`moonlander`), *Number Crunching* (seção
cujos programas já foram convertidos, e vizinha do
`number-cruncher`), *Strings and Ladders* (capítulo cujos
jogos — *Snakes and Ladders*, *Roadrace* e *52 Bluff* —
já foram convertidos) e *Slot/Fruit Machines* (colide
com `slot-machine` e `fruit-machine`). As irmãs da 395
reivindicaram `change-speed-stop-and-pause`,
`peek-and-poke` e `strings-and-ladders`, sem colisão
com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela pede uma face (`PARE NO 5`), mostra a roleta da
  rodada (`ROL 7`, de 0 a 36), o caminho escolhido e o
  dado grande girando de 1 a 6. **M** (ou fogo) para o
  dado: acerta se a face parada é a pedida; erro ou
  tempo esgotado custa uma vida e mostra a face que
  saiu e a que era pedida.
- **A/Z** (ou cima/baixo do joystick 1) escolhe o
  caminho da volta para casa: **bonito** é o normal;
  **atalho** vale **+100** no acerto, mas o tempo cai
  em dobro. Se a roleta da rodada cair de **0 a 5**, o
  acerto paga **+50** extras.
- **Nível:** fácil gira devagar e dá 20 s por rodada,
  normal gira médio e dá 15 s, difícil gira rápido e dá
  10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e
  10 por acerto da sequência (fora atalho e roleta).
  **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro é sobre números aleatórios; virou
  partida solo curta: dado girando parado pelo jogador
  na face pedida, alvo sorteado por rodada, caminho
  bonito/atalho como escolha de risco, roleta 0–36 como
  bônus, níveis, tempo, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente. Do original vêm o
  dado de 1 a 6 do `INT(RND*6+1)`, a roleta de 0 a 36 e
  os dois caminhos de volta para casa.
- Controles do MC-1000 (A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente; os pontos do dado são desenhados com a letra
  O, pois a fonte de tela não tem asterisco nem barra
  vertical.

## Versões e fitas

O mesmo fonte C (`src/a-chancy-business.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-chancy-business.wav` / `a-chancy-business.cas` | `a-chancy-business-basic.wav` / `a-chancy-business-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-chancy-business-mono.wav` / `a-chancy-business-mono.cas` | `a-chancy-business-mono-basic.wav` / `a-chancy-business-mono-basic.cas` |
| SG6 em blocos | `a-chancy-business-sg6.wav` / `a-chancy-business-sg6.cas` | `a-chancy-business-sg6-basic.wav` / `a-chancy-business-sg6-basic.cas` |

Na CG6, fundo azul, dado e textos amarelos, destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só o dado, a tabela e as linhas
  alteradas são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `a-chancy-business` | `$2A90` |
| `a-chancy-business-basic` | `$2C6E` |
| `a-chancy-business-mono` | `$2AB3` |
| `a-chancy-business-mono-basic` | `$2C91` |
| `a-chancy-business-sg6` | `$2BB8` |
| `a-chancy-business-sg6-basic` | `$2D96` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  espera a face girando igualar a pedida (ou diferir,
  para a derrota) e para o dado com M/fogo — fecha a
  cota de 6 pelo teclado, acerta pelo joystick 1 e
  perde as 3 vidas parando fora da face, além de Q
  inerte, caminho bonito/atalho, pausa, cota 10 e
  níveis:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

# B-52 Bomb-Run — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 341 da frente ZX 81 - MC 1000. O bombardeiro está
perdendo altitude sobre uma fileira de torres: atire na
diagonal para aparar as torres e limpar a pista antes de
bater nelas — ou no solo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Horse and the
Bear”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **B-52 Bomb-Run**, de **S A Nicholls**, type-in **ZX81 1K**
  em código de máquina;
- revista ***Your Computer***, edição de **setembro de
  1982**, página **50**;
- o corpo da edição confere a mecânica: o B-52 perde
  altitude rapidamente e a única esperança de pouso é
  nivelar o solo atirando nas torres que bloqueiam o caminho;
  a tela é do tipo com volta (wrap-around, o avião está
  sempre visível), o jato aparece no alto com **55 tiros**
  mostrados no corpo, qualquer tecla atira (tiro único ou
  salva conforme o tempo de tecla), os tiros viajam a 45°
  para baixo ao dobro da velocidade do avião e destroem a
  torre a partir do ponto de contato, e as torres têm altura
  e caracteres aleatórios.

Anti-duplicado: slug `b52-bomb-run`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. **Bomb Run**
(Sinclair Programs, setembro/outubro de 1982) é outro jogo,
já convertido, e não colide com este título/fonte. A pasta
reservada `cogitado-horse-bear/` foi renomeada para
`b52-bomb-run/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 pousos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O avião cruza a tela da esquerda para a direita **com
  volta** e **desce um andar a cada passagem**. **M** (ou
  fogo) atira; **segurar** dispara em salva, até 6 tiros no
  ar. Cada tiro cai na **diagonal para a direita**, mais
  rápido que o avião, e **apara a torre** abaixo do ponto de
  impacto — acertar baixo destrói mais blocos de uma vez.
- São **16 torres** de altura aleatória por nível: **1–3**
  no fácil, **2–5** no normal, **3–6** no difícil (o avião
  também anda mais rápido nos níveis altos). São **55 tiros**
  por pouso, como no original.
- **Limpar todas as torres** libera a pista e fecha o pouso
  (+200 e 5 por tiro restante). Bloco destruído vale 10
  pontos e derrubar a torre inteira vale +25.
- Bater numa torre ou no solo, ou ficar sem tiros com torre
  de pé, custa uma vida. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas; as linhas de
  informação mostram blocos restantes e altura (`BLOCOS 20
  ALT9`) e tiros restantes e torres derrubadas (`TIROS 47
  OK 3`).

## Adaptações declaradas

- O campo virou uma fileira fixa de **16 torres** em grade
  20×10; o impacto **apara a torre abaixo do ponto atingido**
  (a parte de cima some), leitura jogável do “destruir do
  ponto de contato” do original, e limpar tudo fecha o pouso
  na hora, sem esperar a descida final.
- Limite de **6 tiros simultâneos** e cadência da salva;
  níveis com alturas/velocidades próprias, cota de 2/3
  pousos, vidas, pontos e bônus — acréscimos do padrão da
  frente para partida solo curta. Do original vêm o avião
  que desce com volta, os **55 tiros**, a salva ao segurar, o
  tiro diagonal a 45° mais rápido que o avião, as torres de
  altura aleatória e o objetivo de limpar a pista.
- Controles do MC-1000 (M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/b52-bomb-run.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `b52-bomb-run.wav` / `b52-bomb-run.cas` | `b52-bomb-run-basic.wav` / `b52-bomb-run-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `b52-bomb-run-mono.wav` / `b52-bomb-run-mono.cas` | `b52-bomb-run-mono-basic.wav` / `b52-bomb-run-mono-basic.cas` |
| SG6 em blocos | `b52-bomb-run-sg6.wav` / `b52-bomb-run-sg6.cas` | `b52-bomb-run-sg6-basic.wav` / `b52-bomb-run-sg6-basic.cas` |

Na CG6, céu azul, avião, nuvens e textos amarelos, torres e
tiros vermelhos, solo verde. Na RG6, desenhos pretos sobre
fundo branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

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
| `b52-bomb-run` | `$32BF` |
| `b52-bomb-run-basic` | `$349D` |
| `b52-bomb-run-mono` | `$3260` |
| `b52-bomb-run-mono-basic` | `$343E` |
| `b52-bomb-run-sg6` | `$3255` |
| `b52-bomb-run-sg6-basic` | `$3433` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  prevê o impacto diagonal de cada tiro, atira só quando o
  tiro apara alguma torre e fecha a cota de 2 pousos pelo
  teclado e um pouso pelo joystick 1, além de ajuda, pausa,
  cota 3, Q inerte e derrota batendo nas torres até zerar as
  vidas:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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

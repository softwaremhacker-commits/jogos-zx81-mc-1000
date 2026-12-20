# Dogfight — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 279 da frente ZX 81 - MC 1000. A tela é o
para-brisa do seu avião, com a mira fixa no centro: o
inimigo cruza o céu para a direita e descendo, e você
empurra o curso dele até pô-lo na mira — mas não dá
para empurrá-lo para baixo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cat and the
Cock”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Dogfight**, de **Robert Graves**, de Londres,
  type-in **ZX81 1K**;
- revista ***Sinclair Programs***, edição de
  **maio/junho de 1982**, página **39**;
- o corpo da edição confere a mecânica: a tela vira o
  para-brisa do avião, com a mira indicada no centro; o
  avião inimigo voa em curso aleatório pela tela,
  movendo-se inexoravelmente para a direita e para
  baixo; as teclas de cursor alteram o curso dele na
  tentativa de pô-lo na frente da mira, e a tecla O
  atira; o autor limitou o controle de propósito — não
  dá para mover o avião inimigo para baixo, e é isso
  que torna o jogo mais difícil do que parece.

Anti-duplicado: slug `dogfight`, variantes
`dog-fight`/`dog fight`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/` — livres.
Distintos já convertidos: Pirate Dogfight (Usborne,
*Computer Battlegames*) e Night Gunner (substituto de
Cosmic Dogfight). Candidato descartado: Duckshoot, da
mesma revista, por ser variante de grafia de Duck
Shoot, já convertido. A pasta reservada
`the-cat-and-the-cock/` foi renomeada para `dogfight/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (8 ou 12 abates), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O inimigo entra pela esquerda, anda para a **direita**
  um passo de cada vez e **desce a cada 3 passos**.
  **O/P** empurram o inimigo para a esquerda/direita e
  **A** empurra para cima; **Z não desce** — como no
  original, não há como empurrá-lo para baixo: se ele
  está acima da mira, segure-o à esquerda até descer
  sozinho. No joystick 1, as direções fazem o mesmo.
- **M** (ou fogo) atira. A zona da mira tem **3 células**
  no centro da tela: abater no centro vale **100
  pontos**, nas laterais **50**, mais 25 por nível.
  Errar gasta um tiro e custa 10 pontos.
- **Munição por passagem:** 10 tiros no fácil, 8 no
  normal e 6 no difícil; o passo do inimigo também
  acelera conforme o nível. Ficar sem munição, ou
  deixar o inimigo fugir pela direita ou por baixo,
  custa uma vida.
- **Cota:** 8 abates (padrão) ou 12. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a
  cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, abates/cota e vidas; as
  linhas de informação mostram tiros, abates, munição
  e a altura do inimigo.

## Adaptações declaradas

- No original atira-se com a tecla **O**; aqui **O/P/A**
  empurram o inimigo (padrão de controles da frente) e
  **M** atira. A limitação fiel é mantida: **Z não
  desce**.
- A zona da mira de 3 células, a munição por passagem,
  a fuga custando vida, os pontos por distância do
  centro, a cota de 8/12 abates, os níveis, as vidas e
  o bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm o para-brisa com
  mira fixa no centro, o inimigo cruzando para a
  direita e para baixo em curso aleatório, o controle
  que altera o curso dele e a impossibilidade de
  movê-lo para baixo.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/dogfight.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dogfight.wav` / `dogfight.cas` | `dogfight-basic.wav` / `dogfight-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dogfight-mono.wav` / `dogfight-mono.cas` | `dogfight-mono-basic.wav` / `dogfight-mono-basic.cas` |
| SG6 em blocos | `dogfight-sg6.wav` / `dogfight-sg6.cas` | `dogfight-sg6-basic.wav` / `dogfight-sg6-basic.cas` |

Na CG6, céu azul, nuvens, mira e textos amarelos,
inimigo e destaques vermelhos, chão verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `dogfight` | `$3157` |
| `dogfight-basic` | `$3335` |
| `dogfight-mono` | `$30E6` |
| `dogfight-mono-basic` | `$32C4` |
| `dogfight-sg6` | `$2F06` |
| `dogfight-sg6-basic` | `$30E4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  empurra o inimigo para a mira (segurando à esquerda
  quando ele está acima, já que não desce) e atira —
  fecha a cota de 8 abates pelo teclado e um abate pelo
  joystick 1, além de tiro errado, Z que não desce, Q
  inerte, pausa, cota 12 e derrota por fugas:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

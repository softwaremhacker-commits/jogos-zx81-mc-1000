# The Ashes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 299 da frente ZX 81 - MC 1000. Inglaterra contra
Austrália pela urna das cinzas: rebata bola após bola,
some corridas e erga a urna ao cumprir a cota — sem
perder todos os wickets pelo caminho.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Boar and the
Ass”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por uma
listagem ZX81 confirmada ainda não convertida:

- **The Ashes**, listagem **ZX81** de **Tim Hartnell**;
- livro ***Getting Acquainted With Your ZX81*** (Creative
  Computing Press, **1982**; copyright UK 1981), página
  **51**, conforme o sumário do livro;
- o título é a série de cricket entre Inglaterra e
  Austrália disputada pela urna das cinzas (the Ashes).

Anti-duplicado: slug `the-ashes`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia com e sem hífen — livres. A pasta reservada
`the-boar-and-the-ass/` foi renomeada para `the-ashes/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (60 ou 100 corridas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada bola, o lançador australiano corre e solta a bola
  numa **linha** do pitch, anunciada pelo **marcador**
  vermelho. **O/P** move o rebatedor para alinhar o bate
  à linha e **M** (ou fogo) rebate. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **A** (ou cima) escolhe o **tiro alto** e **Z** (ou
  baixo) a **defesa**; o tiro escolhido aparece no painel
  (`NORMAL`/`ALTO`/`DEFESA`) e vale para a bola seguinte.
- A qualidade do golpe depende da distância do bate à
  linha e do instante do golpe — o ideal é rebater com a
  bola já perto do rebatedor:
  - **perfeito**: limite de **4 corridas** (ou **6** no
    tiro alto);
  - **bom**: 2–3 corridas (tiro alto apenas razoável é
    **pego** no campo);
  - **razoável**: 1 corrida;
  - **fraco**: defesa sem corrida;
  - **borda** do bate: pego atrás do wicket.
- Rebater cedo demais desperdiça o golpe. Bola na linha
  do **toco** (colunas centrais, aviso `NO TOCO!`) sem
  toque derruba o wicket (**bowled**). **Bola larga**
  deixada passar vale **1 corrida** e não conta no over
  de 6 bolas.
- Cada **queda** (pego ou bowled) custa uma vida. São 3
  vidas; na metade da cota ganha-se uma vida extra.
- **Cota:** 60 corridas (padrão) ou 100. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante. Pontos:
  10 por corrida, com bônus nos limites (4 vale 60
  pontos, 6 vale 90).
- O nível muda a velocidade da bola e o **efeito lateral**
  no meio do percurso: fácil sem efeito, normal às vezes,
  difícil sempre.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, corridas/cota e vidas; as
  linhas de informação mostram over e bola (`OVER1
  BOLA3/6`) e alvo/faltam (ou `BOLA LARGA`/`NO TOCO!`);
  na cena, campo com corda do limite, pitch, defesa
  australiana, urnas nos cantos, torcida com bandeiras do
  progresso e o toco atrás do rebatedor.

## Adaptações declaradas

- Do original vêm o tema e o confronto Inglaterra ×
  Austrália pela urna. O rebater em tempo real com linha
  anunciada, tiro normal/alto/defesa, bola larga valendo
  1, overs de 6 bolas, cota de 60/100 corridas, níveis,
  vidas, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-ashes.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-ashes.wav` / `the-ashes.cas` | `the-ashes-basic.wav` / `the-ashes-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-ashes-mono.wav` / `the-ashes-mono.cas` | `the-ashes-mono-basic.wav` / `the-ashes-mono-basic.cas` |
| SG6 em blocos | `the-ashes-sg6.wav` / `the-ashes-sg6.cas` | `the-ashes-sg6-basic.wav` / `the-ashes-sg6-basic.cas` |

Na CG6, campo verde, pitch e Inglaterra amarelos,
Austrália, bola e corda vermelhos, torcida azul. Na RG6,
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
| `the-ashes` | `$3DF5` |
| `the-ashes-basic` | `$3FD3` |
| `the-ashes-mono` | `$3DFD` |
| `the-ashes-mono-basic` | `$3FDB` |
| `the-ashes-sg6` | `$3856` |
| `the-ashes-sg6-basic` | `$3A34` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê linha/posição da bola e posição do bate, alinha o
  rebatedor e rebate no instante certo — fecha a cota de
  60 corridas pelo teclado (com metade/vida extra e
  limites conferidos), uma bola pelo joystick 1 e a
  derrota por três tiros altos pegos, além de pausa, cota
  100 e parâmetros dos três níveis:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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

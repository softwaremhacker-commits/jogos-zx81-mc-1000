# Designs on your VDU — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 294 da frente ZX 81 - MC 1000. Um tapete é
tecido na tela, motivo a motivo, com nome-código de cinco
letras; quando fica pronto, você conta quantos losangos,
cruzes ou pontos ele tem e escolhe o cartão com o número
certo — enquanto a lançadeira cruza a franja e a traça
tenta roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Peacock and
Juno”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Designs on your VDU**, seção ZX81 de **Tim Hartnell**
  em ***Making the Most of Your ZX81*** (Reston, **1981**),
  **pp. 60–61**;
- o corpo da seção confere a mecânica: o programa gera um
  desenho de tapete (“carpet design”) com um **nome-código**
  aleatório em letras inversas e enche a tela de caracteres
  gráficos aleatórios, rolando como um tapete sem fim.

Anti-duplicado: slug `designs-on-your-vdu`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes com e sem
hífen — livres. Dois candidatos anteriores do mesmo livro
foram abandonados: “Doing it in Your Head” (pp. 66–67) já
era a fonte do Echo Chamber, e “First Steps Towards the
Stars” (p. 62) foi criado antes por outro conversor da
mesma sequência. A pasta reservada `the-peacock-and-juno/`
foi renomeada para `designs-on-your-vdu/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 tapetes), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada tece o tapete célula a célula na grade 20×10,
  com franja, borda, trama e motivos sorteados — **losangos**
  amarelos, **cruzes** vermelhas e **pontos** verdes — e
  mostra o **nome-código** de cinco letras (“CODIGO XXXXX”),
  como no original. Os cartões ficam escondidos (“?”) até o
  tapete ficar pronto.
- Pronto o tapete, o jogo pede um motivo (“CONTE LOSANGOS”,
  “CONTE AS CRUZES” ou “CONTE OS PONTOS”) e surgem **quatro
  cartões** com números: o certo e três vizinhos. **O/P** e
  **A/Z** movem o cursor entre os cartões e **M** (ou fogo)
  confirma. No joystick 1, as direções e o fogo fazem o
  mesmo.
- **Nível fácil:** 4–7 motivos pedidos, poucos outros,
  cartões afastados (+3/−2/+5), 30 s para responder.
  **Normal:** 7–11 pedidos, cartões +2/−2/+4, 25 s.
  **Difícil:** 10–15 pedidos, muitos outros motivos,
  cartões colados (+1/−1/+2), 20 s.
- O apelido sobe com os acertos — **NOVATO, ESPERTO, MESTRE,
  GENIO**.
- Acertar vale **50 + 25 por nível + segundos restantes**;
  errar ou deixar o tempo acabar custa uma vida e mostra
  quantos eram (“ERAM …”).
- A **traça** cruza a franja de tempos em tempos (aviso
  “TRACA VEM!”); se atravessar o tapete antes da sua
  resposta, rouba **5 s** do relógio. A **lançadeira** cruza
  a franja o tempo todo.
- **Cota:** 6 tapetes (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas, o código ou
  o motivo pedido, e apelido, tempo e acertos
  (`NOVATO T25 0`).

## Adaptações declaradas

- Do original vêm o tapete de caracteres aleatórios e o
  nome-código em letras. Aqui o desenho vira grade de
  motivos contáveis (losangos, cruzes e pontos sobre trama,
  com franja e borda), tecido célula a célula em vez de
  rolando sem fim, e o nome-código tem cinco letras fixas.
- Contar o motivo pedido entre quatro cartões, o relógio
  por rodada, a lançadeira, a traça que rouba tempo,
  pontos, vidas, cota e bônus são acréscimos do padrão da
  frente. Desenhos próprios.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/designs-on-your-vdu.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `designs-on-your-vdu.wav` / `designs-on-your-vdu.cas` | `designs-on-your-vdu-basic.wav` / `designs-on-your-vdu-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `designs-on-your-vdu-mono.wav` / `designs-on-your-vdu-mono.cas` | `designs-on-your-vdu-mono-basic.wav` / `designs-on-your-vdu-mono-basic.cas` |
| SG6 em blocos | `designs-on-your-vdu-sg6.wav` / `designs-on-your-vdu-sg6.cas` | `designs-on-your-vdu-sg6-basic.wav` / `designs-on-your-vdu-sg6-basic.cas` |

Na CG6, fundo azul, losangos e cartões amarelos, cruzes e
cursor vermelhos, pontos, trama e borda verdes. Na RG6,
desenhos pretos sobre fundo branco, motivos pela forma. Na
SG6, os motivos viram blocos coloridos sobre fundo preto
(trama invisível para não esconder a contagem), com o
placar também em blocos e os cartões em fonte de blocos
3×5.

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
| `designs-on-your-vdu` | `$37EE` |
| `designs-on-your-vdu-basic` | `$39CC` |
| `designs-on-your-vdu-mono` | `$3780` |
| `designs-on-your-vdu-mono-basic` | `$395E` |
| `designs-on-your-vdu-sg6` | `$35E0` |
| `designs-on-your-vdu-sg6-basic` | `$37BE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/cartão certo, confere na grade quantos motivos do
  tipo pedido foram tecidos, espera a traça cruzar e roubar
  tempo, acerta e erra de propósito, fecha a cota de 6
  tapetes pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 10, nível difícil e derrota pelo joystick 1:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

# Coney Island — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 376 da frente ZX 81 - MC 1000. Barraca de tiro ao
alvo da feira: um coelhinho voa pelo topo da tela e você tem
só 10 tiros por série para acertá-lo o bastante — mire na
frente dele, porque o tiro leva tempo para subir.

## Origem e troca declarada

O cogitado reservado da sequência era **“The King and the
Rat”** (conto/fábula clássica). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Coney Island**, type-in **ZX81** do livro ***49 Explosive
  Games for the ZX81***, editado por **Tim Hartnell**
  (Interface, 1981), página **21**;
- o corpo da edição confere a mecânica: atirar no
  coelhinho (*coney*) que voa pelo topo da tela, movendo o
  canhão para a esquerda e para a direita, com apenas **10
  tiros** por partida; **5 ou mais acertos** é um resultado
  muito bom.

Anti-duplicado: slug `coney-island`, título e fonte
livro+página foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo a variante sem
hífen `coneyisland` — livres. A pasta reservada
`cogitado-king-rat/` foi renomeada para `coney-island/` só
após confirmar que o destino não existia, e nenhum outro
conversor da sequência 376 reivindicou o mesmo substituto.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 séries), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move o canhão pela base da barraca e **M** (ou
  fogo) atira. No joystick 1, esquerda/direita e fogo fazem
  o mesmo. Só há um tiro no ar por vez.
- O coelho cruza o topo em uma de **3 alturas**, em direção
  sorteada, a uma velocidade conforme o nível (7/6/5 quadros
  por célula). O tiro sobe devagar: **mire na frente** do
  coelho. Acerto comum vale **100 pontos**; de vez em quando
  aparece um **coelho dourado**, que vale **300**.
- **Série:** 10 tiros para alcançar o alvo de acertos do
  nível — **4 no fácil, 5 no normal** (o “muito bom” do
  original) **e 6 no difícil**. Fechar a série vale 500
  pontos mais 50 por tiro que sobrar. Se os tiros acabarem
  abaixo do alvo, ou o coelho **fugir 7 vezes** na mesma
  série, perde-se uma vida.
- **Cota:** 2 séries (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, séries/cota e vidas; as linhas de
  informação mostram tiros e acertos (`T 8 ACERTOS 1/4`) e
  alvo e fugas (`ALVO4 FUGAS 0/7`).

## Adaptações declaradas

- Do original vêm o coelho que voa pelo topo, o canhão que
  se move para os lados, os **10 tiros** e o marco de **5
  acertos** como resultado muito bom (aqui, o alvo do nível
  normal).
- Série com alvo por nível (4/5/6), 3 alturas e direção
  sorteadas, velocidade por nível, coelho dourado, limite de
  7 fugas, cota de 2/3 séries, vidas, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/coney-island.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `coney-island.wav` / `coney-island.cas` | `coney-island-basic.wav` / `coney-island-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `coney-island-mono.wav` / `coney-island-mono.cas` | `coney-island-mono-basic.wav` / `coney-island-mono-basic.cas` |
| SG6 em blocos | `coney-island-sg6.wav` / `coney-island-sg6.cas` | `coney-island-sg6-basic.wav` / `coney-island-sg6-basic.cas` |

Na CG6, céu azul, barracas, bandeirinhas e tiro vermelhos,
coelho e chão verdes, canhão, roda-gigante e textos
amarelos (coelho dourado amarelo). Na RG6, desenhos pretos
sobre fundo branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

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
| `coney-island` | `$30B1` |
| `coney-island-basic` | `$328F` |
| `coney-island-mono` | `$3051` |
| `coney-island-mono-basic` | `$322F` |
| `coney-island-sg6` | `$307B` |
| `coney-island-sg6-basic` | `$3259` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição/direção do coelho e do canhão, mira na frente do
  voo e atira no ponto certo — fecha a cota de 2 séries pelo
  teclado e uma série pelo joystick 1, além de pausa, cota 3
  e derrota gastando os tiros longe do coelho:
  - CG6: **84/84**;
  - RG6: **85/85** (checagem extra preto sobre branco);
  - SG6: **84/84**.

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

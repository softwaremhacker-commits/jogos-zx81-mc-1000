# Pelmanism — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 589 da frente ZX 81 - MC 1000.
O jogo de memória das cartas viradas: 8 cartas
numeradas de 1 a 8 escondem os pares A, B, C e D;
viram-se duas cartas por jogada — par igual sai da
mesa e conta, carta diferente volta para baixo.
Mesas seguidas, contra o tempo, até fechar a cota
de pares.

## Origem e troca declarada

O cogitado reservado da sequência era **"Elmiramen
Apprentice Rat"**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas — sem
jogo ZX81 localizado com esse título. Pela regra de
troca da frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **Pelmanism**, **Programa 6** (ROM 8K, a do ZX81;
  mais de 1K de RAM) do artigo **The PEEK Function
  and the POKE Command**, revista **SYNC**, vol. 1
  n. 5, **setembro/outubro de 1981**, pp. **20–23**
  (autor não consta na página do artigo). No corpo
  da edição: 8 cartas viradas para baixo, valores
  A, B, C e D em pares; o jogador escolhe duas
  cartas pelo número (1 a 8); par igual é removido
  da mesa e conta 1; diferente volta para baixo;
  aos 4 pares, "WELL DONE". O Programa 5 do mesmo
  artigo é a versão para a ROM 4K (ZX80); a
  convertida é a da ROM 8K (ZX81).
- Conferência de corpo feita: não é o Pelmanism de
  Simon White da ZX Computing de fevereiro/março de
  1984, p. 121, que é para o Spectrum — é o
  Pelmanism da SYNC de 1981, para ZX80/ZX81, na
  versão da ROM 8K.

Anti-duplicado: slug `pelmanism`, título e fonte
revista+edição+páginas (SYNC vol. 1 n. 5, pp.
20–23, Programa 6) foram conferidos nos 3 catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes com e
sem hífen (`pelmanism` — nenhuma ocorrência) e as
pastas paralelas das sequências 589 e 590 — livres.
A pasta reservada
`cogitado-elmiramen-apprentice-rat/` foi renomeada
para o slug final logo ao decidir o substituto,
como reserva imediata, e as pastas de
`sequencia-589/` e `sequencia-590/` foram
reconferidas antes de finalizar, sem slug igual de
outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível
  (fácil/normal/difícil), **B** alterna a cota (6 ou
  10 pares), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada mesa tem **8 cartas** viradas (`?`), numeradas
  de 1 a 8 em 2 fileiras de 4, escondendo os pares
  **A, B, C e D** embaralhados. **O/P/A/Z** (ou as
  direções do joystick 1) move o cursor `>` e **M**
  (ou fogo) vira a carta. Virada a primeira, a tela
  pede o par dela ("ACHE O PAR DE A"); virada a
  segunda, par igual **sai da mesa** e conta,
  diferente volta para baixo depois de um instante
  — memorize onde cada carta estava.
- **Nível:** fácil dá 90 s por mesa, normal 60 s e
  difícil 40 s. Tempo esgotado custa uma vida e a
  mesa é reembaralhada.
- Par vale 100 pontos, mais 2 por segundo restante
  da mesa e 10 por par da sequência. Erro zera a
  sequência; **3 erros custam uma vida**. **Cota:**
  6 pares (padrão) ou 10, somando mesas seguidas
  (4 pares por mesa). São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o "baixo" do joystick 1.
- O placar mostra pontos, pares/cota e vidas; a
  linha de informação mostra mesa, tempo e
  sequência (`ROD1 T83 SEQ0`), e a mesa mostra
  pares achados e erros rumo à vida
  (`PAR 1/4 ERR 1/3`).

## Adaptações declaradas

- O original é uma mesa só, sem tempo, vidas nem
  pontos: 4 pares e "WELL DONE". Virou partida solo
  curta do padrão da frente: mesas seguidas até a
  cota de 6 ou 10 pares, tempo por mesa conforme o
  nível, 3 erros ou tempo esgotado custando vida,
  vida extra na metade da cota, pontos por par e
  bônus de 300 + 100/vida. Do original vêm as 8
  cartas numeradas, os pares A–D, virar duas por
  jogada, o par removido da mesa e o "MUITO BEM!"
  final.
- A escolha da carta pelo número digitado virou
  cursor sobre as cartas (O/P/A/Z e M, ou joystick
  1), como nos demais jogos da frente.
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/pelmanism.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pelmanism.wav` / `.cas` | `pelmanism-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pelmanism-mono.wav` / `.cas` | `pelmanism-mono-basic.wav` / `.cas` |
| SG6 em blocos | `pelmanism-sg6.wav` / `.cas` | `pelmanism-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (cartas, placar, mensagens) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `pelmanism` | `$30BE` |
| `pelmanism-basic` | `$329C` |
| `pelmanism-mono` | `$30E1` |
| `pelmanism-mono-basic` | `$32BF` |
| `pelmanism-sg6` | `$3262` |
| `pelmanism-sg6-basic` | `$3440` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê os valores das cartas da memória, confere
  os pares A–D embaralhados e as 8 cartas viradas,
  move o cursor 4×2 nos quatro sentidos, vira pares
  até fechar a cota de 6 pelo teclado (com um erro
  no caminho e a vida extra da metade) e um par
  pelo joystick 1, além de Q inerte, pausa, cota 10
  e derrota por erros repetidos:
  - CG6: **94/94**;
  - RG6: **95/95** (checagem extra preto sobre
    branco);
  - SG6: **94/94**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos.
  O EMU1000 não renderiza SG6; para essa versão,
  use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

# Earth Vs The Flying Saucers — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 603 da frente ZX 81 - MC 1000. Uma frota de
discos voadores desce sobre a Terra e só o seu jato, à
esquerda da tela, está no caminho: suba, desça e dispare
mísseis ar-ar antes que os discos passem.

## Origem e troca declarada

O cogitado reservado da sequência era **“Centennialmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título. Pela regra de troca da frente, ele
foi substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Earth Vs The Flying Saucers**, type-in **ZX81 1K** de
  **D. E. Healey**;
- revista ***Computer and Video Games***, **nº 7, maio de
  1982**, seção *Sinclair Selection*, páginas **56–58**
  (no sumário, “Earth v. Flying Saucers”, um dos quatro
  jogos de 1K para o ZX81 sem expansão);
- o corpo da edição confere a mecânica: a frota invasora
  de discos voadores desce sobre a Terra, o jato aparece
  no lado esquerdo da tela e se move para cima e para
  baixo, e uma tecla controla os mísseis ar-ar.

Anti-duplicado: slug `earth-vs-the-flying-saucers`, título,
variantes com e sem hífen (`earth-v-flying-saucers`,
`earthvstheflyingsaucers`, `flying-saucers`) e fonte
revista+edição+seção foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/` das três faixas — livres. A pasta reservada
`cogitado-centennialmen-apprentice-rat/` foi renomeada para
o slug final logo ao decidir o substituto, como reserva
imediata, e as pastas de `sequencia-603/` e
`sequencia-604/` foram reconferidas antes de finalizar,
sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (10 ou 20 discos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- **A/Z** sobe e desce o jato, que fica fixo à esquerda,
  diante da Terra; **M** (ou fogo) dispara um míssil
  ar-ar para a direita. No joystick 1, cima/baixo e fogo
  fazem o mesmo.
- Os discos entram pela direita **mergulhando** — sobem e
  descem no caminho — e avançam para a Terra. Abater um
  disco vale **50 pontos**.
- Disco que **passa** da coluna do jato atinge a Terra e
  custa **uma vida**; **colidir** com um disco também.
  São **3 vidas**; na metade da cota ganha-se uma vida
  extra.
- **Nível:** fácil tem até 2 discos ao mesmo tempo e
  avanço lento; normal, 3; difícil, 4 e avanço rápido.
- **Cota:** 10 discos (padrão) ou 20. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, abatidos/cota e vidas; as
  linhas de informação mostram a onda e os discos vivos
  (`ONDA 1 DISCOS 2`) e quantos faltam (`FALTAM 7`).

## Adaptações declaradas

- Do original vêm a frota de discos descendo sobre a
  Terra, o jato fixo à esquerda subindo e descendo e os
  mísseis ar-ar.
- Acréscimos do padrão da frente para partida solo curta:
  mergulho dos discos, disco que passa ou colide custa
  vida, abate de 50 pontos, cota de 10/20 discos, níveis
  com velocidade e discos simultâneos, vidas, vida extra
  na metade da cota e bônus.
- Controles do MC-1000 (A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/earth-vs-the-flying-saucers.c`) gera
três versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `earth-vs-the-flying-saucers.wav` / `.cas` | `earth-vs-the-flying-saucers-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `earth-vs-the-flying-saucers-mono.wav` / `.cas` | `earth-vs-the-flying-saucers-mono-basic.wav` / `.cas` |
| SG6 em blocos | `earth-vs-the-flying-saucers-sg6.wav` / `.cas` | `earth-vs-the-flying-saucers-sg6-basic.wav` / `.cas` |

Na CG6, céu azul, Terra verde, jato, mísseis, estrelas e
textos amarelos, discos vermelhos de cúpula amarela. Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `earth-vs-the-flying-saucers` | `$32BF` |
| `earth-vs-the-flying-saucers-basic` | `$349D` |
| `earth-vs-the-flying-saucers-mono` | `$325D` |
| `earth-vs-the-flying-saucers-mono-basic` | `$343B` |
| `earth-vs-the-flying-saucers-sg6` | `$3282` |
| `earth-vs-the-flying-saucers-sg6-basic` | `$3460` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  a posição dos discos, alinha o jato à fileira do disco
  mais perto e dispara — fecha a cota de 10 pelo teclado
  (com vida extra na metade), abate pelo joystick 1 e
  perde deixando os discos passarem, além de nível, cota
  20, ajuda, pausa, Q inerte e recomeço:
  - CG6: **78/78**;
  - RG6: **79/79** (checagem extra preto sobre branco);
  - SG6: **78/78**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

# Hexer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 607 da frente ZX 81 - MC 1000, fila A. Duelo de
trocas hexadecimais: iguale a fileira de baixo à meta de
cima antes que a CPU pontue mais que você.

## Origem e troca declarada

O cogitado reservado da sequência era **“Highlandsranchmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um programa ZX81/TS1000 confirmado ainda não
convertido:

- **Hexer**, programa da revista-cassete ***Synchro-Sette***,
  **vol. 3, nº 5, novembro de 1983**, seção **This Month's
  Programs** (p. 3), fita do mês para T/S-1000 e ZX-81;
- o corpo da edição confere a mecânica: o computador
  embaralha os hexadecimais de **0 a F** e mostra a fileira
  de 16 sob as **coordenadas hexadecimais**; jogador e
  computador se **alternam trocando dois números** da
  fileira de baixo para igualar a de cima, com **1 ponto por
  número que passa a conferir** (0, 1 ou 2 por vez); e o
  corpo avisa que deixar o computador começar torna o jogo
  mais difícil. Não é Spectrum nem ZX80.

Anti-duplicado: slug `hexer`, título, variantes com e sem
hífen e fonte revista+edição+seção foram conferidos nos três
catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as sequências 607 e 608
reconferidas antes de finalizar — livres. A pasta reservada
`cogitado-highlandsranchmen-apprentice-rat/` foi renomeada
para `hexer/` logo após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (24 ou 36 pontos de duelo), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Em cima fica a **meta** `0123456789ABCDEF`; embaixo, a
  mesma fileira embaralhada, sem nenhum número no lugar.
  **O/P** move o cursor, **A/Z** salta 8 posições (ou as
  direções do joystick 1) e **M** (ou fogo) **marca** uma
  posição; marcar outra **troca** os dois números. Marcar a
  mesma posição cancela a marca.
- Cada número que passa a conferir com a meta vale **1 ponto
  de duelo** (0, 1 ou 2 por troca, como no original) e **+40**
  no placar; número certo fica verde na CG6. Depois da sua
  troca, a **CPU** troca dois números e também pontua.
- Fechar a fileira vale **+100**; quem tem mais pontos de
  duelo na rodada vence a rodada (**+100**; empate **+50**).
  Perder a rodada custa uma **vida**.
- Nível (A): no **fácil** a CPU troca dois errados ao acaso;
  no **normal**, os dois primeiros errados; no **difícil**,
  faz a melhor troca e **começa** a rodada (no original,
  começar depois do computador é mais difícil).
- **Cota:** 24 pontos de duelo (padrão) ou 36. São 3 vidas;
  na metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pontos de duelo/cota e vidas; as
  linhas de informação mostram rodada e pontos de cada um
  (`R1 VOCE 1 CPU 0`), os certos (`CERTOS 1/16`) e o nível.

## Adaptações declaradas

- Do original vêm a fileira 0–F embaralhada sob as
  coordenadas, as trocas alternadas de dois números e o
  ponto por número que passa a conferir (0, 1 ou 2 por vez),
  além de a CPU começar ser mais difícil. A escolha das
  posições é por cursor e marca (para o joystick 1 também
  jogar), em vez de digitar as posições; a estratégia da CPU
  por nível, os +40 por ponto, fechar/vencer a rodada,
  vidas, cota, pontos e bônus são acréscimos do padrão da
  frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/hexer.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hexer.wav` / `hexer.cas` | `hexer-basic.wav` / `hexer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hexer-mono.wav` / `hexer-mono.cas` | `hexer-mono-basic.wav` / `hexer-mono-basic.cas` |
| SG6 em blocos | `hexer-sg6.wav` / `hexer-sg6.cas` | `hexer-sg6-basic.wav` / `hexer-sg6-basic.cas` |

Na CG6, fundo azul, meta e marca em vermelho, fileira e
textos em amarelo, número certo em verde. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só a célula do cursor, a marca, as
  duas posições trocadas e as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `hexer` | `$3027` |
| `hexer-basic` | `$3205` |
| `hexer-mono` | `$3047` |
| `hexer-mono-basic` | `$3225` |
| `hexer-sg6` | `$3102` |
| `hexer-sg6-basic` | `$32E0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  fileira e faz a troca ótima pelo cursor — fecha a cota de
  24 pontos pelo teclado, uma rodada pelo joystick 1, além
  de marca/cancela, pausa, cota 36 e derrota no difícil
  trocando sem pontuar:
  - CG6: **91/91**;
  - RG6: **92/92** (checagem extra preto sobre branco);
  - SG6: **91/91**.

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

# Pesky Piksy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 390 da frente ZX 81 - MC 1000. Um **piksy**
está escondido numa **grade 7×7** (coordenadas de 1 a 7):
mova o cursor, chute uma casa e use os avisos de
**linha certa** ou **coluna certa** e as **dicas de soma
e diferença** das coordenadas para capturá-lo antes de
acabarem os chutes — cuidado, na dica da diferença ele
**foge para outra casa**.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sawyer and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Pesky Piksy**, programa do livro **Making the Most
  of Your ZX81**, de Tim Hartnell (Reston, **1981**),
  páginas **50–51**, na seção Arrays;
- o corpo da edição confere a mecânica: o piksy fica
  escondido em coordenadas de 1 a 7, o jogador tem 11
  tentativas, o programa avisa quando uma coordenada
  está certa, dá dicas de soma e de diferença das
  coordenadas e, às vezes, o piksy se revela e muda de
  lugar.

Anti-duplicado: slug `pesky-piksy`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`peskypiksy`, `pesky piksy` e `piksy` (sem ocorrência
como jogo convertido) e os vizinhos do mesmo capítulo,
`dim spider`/`dimmer spider` e `aliens and asteroids`,
que são outros programas; as páginas 50–51 desse livro
estavam livres. Também foram descartados candidatos por
colisão: Nicomachus (já convertido), Roadrace (colide
com `road-race`), Moon Lander (colide com `moonlander`),
Rock Scissors Paper (colide com `scissors-paper-rock`) e
Zombie (colide com `zombies`). A pasta reservada
`cogitado-sawyer-rat/` foi renomeada para `pesky-piksy/`
só após confirmar que o destino não existia; as irmãs da
sequência 390 reivindicaram `sine-curves`, `outer-space`
e `space-age-graphics`, sem colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (4 ou 6 capturas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A grade mostra colunas e linhas de **1 a 7**, o cursor
  “+”, as casas já chutadas com “X” e as demais com “.”.
  **O/P/A/Z** (ou o joystick 1) move o cursor; **M** (ou
  fogo) **chuta** na casa do cursor. Chutar de novo numa
  casa marcada não gasta chute.
- Se a linha do chute for a do piksy, aparece **“LINHA
  CERTA!”**; se for a coluna, **“COLUNA CERTA!”**; senão,
  “NADA AQUI!”. A cada **3 chutes errados** vem uma dica:
  primeiro **“DICA SOMA=”** com a soma das coordenadas;
  na dica seguinte, **“DIF=”** com a diferença — e o
  piksy **foge** para outra casa, as marcas apagam e
  você ganha **+3 chutes**. As dicas alternam assim.
- Capturar vale **100 pontos** mais 10 por chute
  restante e 1 por segundo restante, e vem um piksy novo.
  Ficar sem chutes ou sem tempo revela onde ele estava
  (“PIKSY ERA x y”), zera a sequência e custa **uma
  vida**.
- **Nível (A):** 11/9/7 chutes e tempo de 90/60/45
  segundos por piksy (fácil/normal/difícil); a linha de
  informação mostra o número do piksy, o tempo
  (atualizado de 5 em 5 segundos) e os chutes restantes.
- **Cota:** 4 capturas (padrão) ou 6. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, capturas/cota e vidas.

## Adaptações declaradas

- No original, as coordenadas eram digitadas e as dicas
  e a fuga aconteciam ao acaso. A grade 7×7 com cursor e
  marcas, a dica a cada 3 chutes errados alternando soma
  e diferença com fuga e +3 chutes, o tempo por piksy, os
  níveis de chutes, as vidas, a cota de 4/6 capturas, os
  pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm as
  coordenadas de 1 a 7, as 11 tentativas do nível fácil,
  o aviso de coordenada certa, as dicas de soma e
  diferença e a fuga do piksy.
- Na SG6 a tela vai em blocos, com grade, dicas e placar
  também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/pesky-piksy.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `pesky-piksy.wav` / `pesky-piksy.cas` | `pesky-piksy-basic.wav` / `pesky-piksy-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `pesky-piksy-mono.wav` / `pesky-piksy-mono.cas` | `pesky-piksy-mono-basic.wav` / `pesky-piksy-mono-basic.cas` |
| SG6 em blocos | `pesky-piksy-sg6.wav` / `pesky-piksy-sg6.cas` | `pesky-piksy-sg6-basic.wav` / `pesky-piksy-sg6-basic.cas` |

Na CG6, fundo azul com grade e textos amarelos e
destaques em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as fileiras da grade alteradas
  (cursor, chute), a informação e o placar são
  redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `pesky-piksy` | `$2DE9` |
| `pesky-piksy-basic` | `$2FC7` |
| `pesky-piksy-mono` | `$2E0C` |
| `pesky-piksy-mono-basic` | `$2FEA` |
| `pesky-piksy-sg6` | `$2F15` |
| `pesky-piksy-sg6-basic` | `$30F3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a posição do piksy, os chutes restantes, as dicas e
  as marcas da grade da memória e confere que soma e
  diferença batem com as coordenadas — movimentos do
  cursor nas quatro direções, Q inerte no teclado, três
  chutes errados com dica de soma, mais três com dica de
  diferença, fuga apagando as marcas e dando +3 chutes,
  cota de 4 capturas pelo teclado com vida extra na
  metade, pausa, cota 6, captura pelo joystick 1 e
  derrota ficando sem chutes:
  - CG6: **97/97**;
  - RG6: **98/98** (checagem extra preto sobre branco);
  - SG6: **97/97**.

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
- Pasta completa com 40 itens.

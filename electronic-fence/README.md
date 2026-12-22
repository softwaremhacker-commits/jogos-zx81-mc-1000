# Electronic Fence — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 349 da frente ZX 81 - MC 1000. Ande pelo campo
desenhando a cerca elétrica amarela e cerque a rainha dos
insetos: se ela entrar na cerca, leva o choque; se você
pisar num filhote, a picada custa uma vida.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Waggoner and
the Horse”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Electronic Fence**, type-in **ZX81 1K** de
  **Robert Saundby**;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1983**, páginas **26–27**
  (seção *The 1K Corral*);
- o corpo da edição confere a mecânica: mover o sinal `+`
  com as teclas de cursor desenhando uma cerca elétrica em
  volta dos filhotes (aspas invertidas); a rainha vagueia
  ao acaso, põe ovos que viram filhotes e às vezes salta
  para outra parte da tela; encostar num filhote é picada
  mortal e a rainha que entra na cerca é eletrocutada —
  aí você venceu.

Anti-duplicado: slug `electronic-fence`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-waggoner-horse/` foi renomeada para
`electronic-fence/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 rainhas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move para esquerda/direita e **A/Z** para
  cima/baixo (ou direções do joystick 1). Cada casa nova
  pisada vira **cerca** e gasta 1 de **carga**, valendo
  2 pontos; repisar cerca pronta não gasta nada.
- A **rainha** vagueia ao acaso pelo campo 20×10, põe um
  **filhote** a cada tantos passos e às vezes **salta**
  para outro canto. Se ela entrar numa casa de cerca, é
  **eletrocutada**: 150 pontos mais a carga restante e o
  tempo que sobrou. Se você pisar num filhote — ou a
  rainha encostar em você —, perde uma vida.
- A **pilha** azul recarrega a cerca: +20 de carga e
  25 pontos, e outra pilha aparece no campo. Sem carga,
  andar não desenha cerca nova.
- **M** (ou fogo) dá uma **descarga** que limpa os
  filhotes das casas vizinhas, por 5 de carga e 10 pontos
  por filhote.
- **Nível:** no fácil a rainha anda devagar, a carga
  inicial é 60, nasce um filhote a cada 7 passos dela e o
  prazo é de 100 s; no normal, carga 45, filhote a cada 6
  e 85 s; no difícil, rainha rápida, carga 35, filhote a
  cada 5 e 70 s. Tempo esgotado custa uma vida.
- **Cota:** 3 rainhas (padrão) ou 5. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, rainhas/cota e vidas; as linhas
  de informação mostram carga e filhotes (`CARGA 38 BEBE
  0`) e cerca e tempo (`CERCA 17 T 97`).

## Adaptações declaradas

- Cota de 3/5 rainhas, níveis, vidas, pontos, prazo por
  rodada, carga limitada da cerca com pilha de recarga e
  descarga com **M**/fogo — acréscimos do padrão da frente
  para partida solo curta. Do original vêm o cursor `+`
  que desenha a cerca ao andar, a rainha que vagueia, põe
  filhotes e salta, a picada mortal do filhote e a rainha
  eletrocutada ao entrar na cerca.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1) no lugar
  das teclas de cursor do ZX81.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/electronic-fence.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `electronic-fence.wav` / `electronic-fence.cas` | `electronic-fence-basic.wav` / `electronic-fence-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `electronic-fence-mono.wav` / `electronic-fence-mono.cas` | `electronic-fence-mono-basic.wav` / `electronic-fence-mono-basic.cas` |
| SG6 em blocos | `electronic-fence-sg6.wav` / `electronic-fence-sg6.cas` | `electronic-fence-sg6-basic.wav` / `electronic-fence-sg6-basic.cas` |

Na CG6, campo verde, cerca, flores e textos amarelos,
rainha e filhotes vermelhos, cursor e pilha azuis. Na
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
| `electronic-fence` | `$362D` |
| `electronic-fence-basic` | `$380B` |
| `electronic-fence-mono` | `$35E9` |
| `electronic-fence-mono-basic` | `$37C7` |
| `electronic-fence-sg6` | `$352E` |
| `electronic-fence-sg6-basic` | `$370C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor, rainha, carga e a grade da cerca, pinta cerca
  perto da rainha desviando dos filhotes e buscando a
  pilha quando a carga baixa — eletrocuta a cota de 3
  rainhas pelo teclado e uma pelo joystick 1, além de
  descarga, metade com vida extra, pausa, cota 5 e derrota
  pisando nos filhotes:
  - CG6: **88/88**;
  - RG6: **89/89** (checagem extra preto sobre branco);
  - SG6: **88/88**.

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

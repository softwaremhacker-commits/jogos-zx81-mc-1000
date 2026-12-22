# Bank Vault — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 601 da frente ZX 81 - MC 1000, fila A. Atravesse
o labirinto até o cofre central e salve o dinheiro antes
que ele queime até zero.

## Origem e troca declarada

O cogitado reservado da sequência era **“Denvermen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas — é nome gerado, sem jogo
localizado. Pela regra de troca da frente, ele foi
substituído por um type-in ZX81 confirmado ainda não
convertido:

- **Bank Vault**, type-in **ZX81 16K** de **A. Manser**, de
  St Albans;
- revista ***Sinclair User***, **nº 23, fevereiro de 1984**,
  página **77**;
- o corpo da edição confere a mecânica: guiar-se pelo
  **labirinto** usando as teclas de cursor para salvar o
  **dinheiro em chamas no cofre central**; o dinheiro começa
  em 1500 e cai de 10 em 10, com aviso de pressa quando
  está acabando e fim por demora. Não é Spectrum nem ZX80.

Anti-duplicado: slug `bank-vault`, título, variantes com e
sem hífen e fonte revista+edição+página foram conferidos nos
três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as sequências 601 e 602
reconferidas antes de finalizar — livres. Bank Robber é
outro jogo, já convertido. A pasta reservada
`cogitado-denvermen-apprentice-rat/` foi renomeada para
`bank-vault/` logo após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 cofres), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** move o homem pelo labirinto 20×10 (ou as
  direções do joystick 1), da entrada no canto inferior até
  o **cofre** amarelo no centro. As barras do labirinto têm
  vãos que mudam a cada cofre. O **dinheiro** queima de 10
  em 10; aos 300 vem o aviso “CORRA! QUEIMANDO” e, se
  zerar, custa uma vida. **M** (ou fogo) usa o **extintor**
  nas chamas vizinhas (+30 cada).
- **Chamas** no caminho custam uma vida ao pisar nelas;
  **sacos** valem +50 pontos e +100 de dinheiro. Chegar ao
  cofre fecha a rodada: +100 mais um décimo do dinheiro
  salvo.
- Nível (A): dinheiro 1800/1500/1200, queima de 10 a cada
  7/6/5 quadros, chamas 3/5/7 e sacos 6/7/8 conforme
  fácil/normal/difícil. O normal mantém os 1500 do original.
- **Cota:** 6 cofres (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cofres/cota e vidas; as linhas de
  informação mostram cofre e sacos restantes
  (`COFRE 1 SACOS 6`) e dinheiro/chamas (`RS1790 CHAMAS 3`).

## Adaptações declaradas

- Do original vêm o labirinto, o cofre central com o
  dinheiro em chamas caindo de 10 em 10 a partir de 1500, o
  aviso de pressa e o fim por demora. Labirinto 20×10 de
  barras com vãos móveis, sacos, chamas no caminho,
  extintor, níveis, vidas, cota, pontos e bônus são
  acréscimos do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1), no lugar
  das teclas de cursor do original.
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/bank-vault.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `bank-vault.wav` / `bank-vault.cas` | `bank-vault-basic.wav` / `bank-vault-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `bank-vault-mono.wav` / `bank-vault-mono.cas` | `bank-vault-mono-basic.wav` / `bank-vault-mono-basic.cas` |
| SG6 em blocos | `bank-vault-sg6.wav` / `bank-vault-sg6.cas` | `bank-vault-sg6-basic.wav` / `bank-vault-sg6-basic.cas` |

Na CG6, labirinto azul com paredes e bordas verdes, cofre,
homem e textos amarelos, chamas e textos de informação
vermelhos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas do labirinto
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `bank-vault` | `$3721` |
| `bank-vault-basic` | `$38FF` |
| `bank-vault-mono` | `$36D2` |
| `bank-vault-mono-basic` | `$38B0` |
| `bank-vault-sg6` | `$36E0` |
| `bank-vault-sg6-basic` | `$38BE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  grade do labirinto e navega por busca em largura desviando
  das paredes e das chamas (extintor quando não há caminho
  limpo) — fecha a cota de 6 cofres pelo teclado e um cofre
  pelo joystick 1, além de pausa, cota 10 e derrota pisando
  nas chamas:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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

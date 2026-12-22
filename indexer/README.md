# Indexer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 351 da frente ZX 81 - MC 1000. Uma ficha com nome
chega ao arquivo: arquive-a na gaveta da letra inicial
(A-F, G-L, M-R ou S-Z) antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Ant and the
Dove”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Indexer**, utilitário **ZX81 sem expansão** de
  **M A Wood**, de Garston, Liverpool;
- revista ***Sinclair Programs***, edição de
  **janeiro/fevereiro de 1983**, página **40**;
- o corpo da edição confere a mecânica: rotina para
  acrescentar a um programa com lista de nomes em ordem
  alfabética (a lista pode começar na linha 500 com os
  nomes iniciados por A, depois linha 850 para B, somando
  350 para cada letra); informada a letra do índice, o
  programa imprime os nomes ou endereços começados por
  aquela letra.

Anti-duplicado: slug `indexer`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (`subject-index`
é outro programa). Candidatos descartados na varredura:
Climber, Link 4, Golf e Bowling (já convertidos), Ol'
Faithful e Stopwatch (ZX80 no corpo da edição), Paintpad,
Clearance, Generate, Pie Chart e Streamers (Spectrum no
corpo), Cover the Box (mesmo jogo de Shut the Box, já
convertido) e Mini Bank Raid (sintaxe ZX80 na listagem).
A pasta reservada `cogitado-ant-dove/` foi renomeada para
`indexer/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 fichas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada ficha traz um nome (um por letra, de ANA a ZELIA).
  **O/P** (ou A/Z, ou direções do joystick 1) escolhe a
  gaveta — **A-F**, **G-L**, **M-R**, **S-Z** — e **M**
  (ou fogo) arquiva. As linhas de informação mostram a
  ficha, a gaveta escolhida e o tempo restante.
- Arquivar na gaveta certa vale **50 pontos mais 5 por
  segundo restante**. Gaveta errada ou tempo esgotado
  custa uma vida e chega ficha nova.
- O tempo por ficha é de **20/15/10 segundos** conforme o
  nível.
- **Cota:** 12 fichas (padrão) ou 20. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fichas arquivadas/cota e vidas.

## Adaptações declaradas

- O utilitário de índice alfabético virou jogo de arquivo:
  do original vêm a lista de nomes em ordem alfabética e
  a consulta pela letra inicial; gavetas por faixa de
  letras, nomes sorteados (um por letra), tempo por ficha,
  níveis, cota, vidas, pontos e bônus são acréscimos do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/indexer.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `indexer.wav` / `indexer.cas` | `indexer-basic.wav` / `indexer-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `indexer-mono.wav` / `indexer-mono.cas` | `indexer-mono-basic.wav` / `indexer-mono-basic.cas` |
| SG6 em blocos | `indexer-sg6.wav` / `indexer-sg6.cas` | `indexer-sg6-basic.wav` / `indexer-sg6-basic.cas` |

Na CG6, arquivo azul, topo e ficha vermelhos, gavetas
verdes com a escolhida amarela e textos amarelos/vermelhos.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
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
| `indexer` | `$2ECC` |
| `indexer-basic` | `$30AA` |
| `indexer-mono` | `$2E75` |
| `indexer-mono-basic` | `$3053` |
| `indexer-sg6` | `$2EC4` |
| `indexer-sg6-basic` | `$30A2` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  arquivista que lê o nome da ficha, escolhe a gaveta da
  letra inicial e arquiva até fechar a cota de 12 pelo
  teclado, além de Q inerte, metade da cota com vida
  extra, pausa, cota 20, arquivamento pelo joystick 1 e
  derrota por gaveta errada:
  - CG6: **79/79**;
  - RG6: **80/80** (checagem extra preto sobre branco);
  - SG6: **79/79**.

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

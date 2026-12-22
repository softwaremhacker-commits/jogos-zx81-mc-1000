# Hoppy — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 333 da frente ZX 81 - MC 1000. Hoppy, o sapo, não
anda: pula. Segure a direção para carregar o hopômetro, solte
para pular e junte as dez chaves junto ao lago antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Raven and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Hoppy**, type-in **ZX81 16K**, de **Peter Sansom**
  (Huntingdon, Cambridgeshire);
- revista ***Sinclair Programs***, edição de **agosto de
  1985**, página não localizada no texto digitalizado da
  edição (archive.org, `sinclair-programs-34`);
- o corpo da edição confere a mecânica: Hoppy, o sapo, deve
  coletar as **dez chaves** junto ao lago antes que o tempo
  acabe, com relógio no rodapé; o sapo não anda, **pula**, e
  o tamanho do pulo é estimado pelo **“hopometer”** no
  rodapé, segurando a tecla para carregar a força; a área de
  jogo se estende por **quatro telas** — pular para fora do
  topo ou do lado leva a outra seção. Nas instruções do
  original, pula-se para a esquerda/direita e para cima, e a
  tecla de emergência joga o sapo para uma posição sorteada,
  gastando muito tempo.

Anti-duplicado: slug `hoppy`, título e fonte revista+edição
foram conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes de grafia com e sem
hífen — livres. Candidatos descartados por já convertidos ou
por serem Spectrum no corpo das edições conferidas
(*Sinclair Programs* de abril, maio, junho e outubro de
1984, agosto de 1983 e agosto de 1985 — nesta última, o
Lingo, ZX81 16K logo antes do Hoppy, já foi convertido na
sequência 218). A pasta reservada `cogitado-raven-fox/` foi
renomeada para `hoppy/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 lagoas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P/A/Z** (ou direções do joystick 1) escolhem o sentido
  do pulo: **segure** a direção para carregar o hopômetro
  (a mensagem mostra `PULO 1`, `PULO 2`, `PULO 3`) e **solte**
  para pular de 1 a 3 casas naquele sentido.
- Cada lagoa tem **10 chaves** espalhadas pelas **4 telas**
  ligadas (3, 3, 2 e 2 por tela): sair por uma borda entra
  na tela vizinha, com volta nas bordas. Chave vale 50
  pontos; fechar a lagoa vale 500 mais 10 por segundo
  restante.
- O **tempo** corre no relógio da linha de informação
  (`LAGOA 1 T169`, `CHAVES 1/10 T4`): 180/150/120 segundos
  conforme o nível. Tempo esgotado custa uma vida e recomeça
  a lagoa.
- **Junco** barra a casa de pouso; **água** sem
  vitória-régia atrasa 5 segundos e devolve o sapo à casa de
  onde pulou; pousar na **vitória-régia** é seguro. A
  **cobra** patrulha cada tela e tira uma vida se pegar o
  sapo (o sapo volta ao início, mantendo as chaves).
- **M** (ou fogo) é o teleporte de emergência do original:
  joga o sapo para uma casa sorteada de qualquer tela,
  custando **10 segundos**.
- **Cota:** 2 lagoas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.

## Adaptações declaradas

- Grade 20×10 por tela, 4 telas em 2×2 com volta nas bordas,
  pulo de 1 a 3 casas com hopômetro na linha de mensagem,
  junco que barra, água que atrasa e devolve, cobra
  patrulhando, teleporte no fogo custando 10 segundos, cota
  de 2/3 lagoas, tempo por nível, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo curta. Do
  original vêm o sapo que só pula segurando a tecla para
  medir a força, as dez chaves junto ao lago, o relógio, a
  área de quatro telas e a emergência para posição sorteada
  gastando tempo.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/hoppy.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `hoppy.wav` / `hoppy.cas` | `hoppy-basic.wav` / `hoppy-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `hoppy-mono.wav` / `hoppy-mono.cas` | `hoppy-mono-basic.wav` / `hoppy-mono-basic.cas` |
| SG6 em blocos | `hoppy-sg6.wav` / `hoppy-sg6.cas` | `hoppy-sg6-basic.wav` / `hoppy-sg6-basic.cas` |

Na CG6, grama verde, lago azul com vitórias-régias verdes e
flores vermelhas, juncos e sapo amarelos, chaves e cobra
vermelhas. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `hoppy` | `$382B` |
| `hoppy-basic` | `$3A09` |
| `hoppy-mono` | `$38C5` |
| `hoppy-mono-basic` | `$3AA3` |
| `hoppy-sg6` | `$3776` |
| `hoppy-sg6-basic` | `$3954` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  posição do sapo, chaves e cobra, planeja o caminho por
  busca em largura entre as 4 telas (evitando junco, água e
  cobra) e pula casa a casa segurando e soltando a direção —
  fecha a cota de 2 lagoas pelo teclado e uma lagoa pelo
  joystick 1, além de pulo de força 3, teleporte de
  emergência, pausa, cota 3 e derrota por tempo esgotado:
  - CG6: **83/83**;
  - RG6: **84/84** (checagem extra preto sobre branco);
  - SG6: **83/83**.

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

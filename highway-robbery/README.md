# Highway Robbery — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 335 da frente ZX 81 - MC 1000. Vista de cima de
uma rodovia de 8 faixas: dirija o carro “>”, apanhe os
dólares rolando pela pista e desvie do tráfego até cumprir
a cota da fuga.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crow and the
Eagle”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Highway Robbery**, de **Sheldon Maloff**, type-in
  **ZX81/TS1000 1K** em código de máquina;
- revista ***SYNC***, volume 4, número 1, edição de
  **janeiro/fevereiro de 1984**, página **71**;
- o corpo da edição confere a mecânica: jogo de direção
  rápido feito para caber num ZX81 básico de 1K (roda também
  em 2K ou mais, sem modificação), vista de cima de uma
  rodovia de **8 faixas**, o **Greater-Than-Mobile** (“>”)
  deslizando para apanhar **dólares** da pista, com rolagem
  para a esquerda e placar na tela; a entrada era por
  carregador hexadecimal, com conferência de soma.

Anti-duplicado: slug `highway-robbery`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (3D Highway
Race, já convertido, é outro jogo). Candidatos descartados
na mesma edição da SYNC: Tax Shelter Time Bomb (utilitário
financeiro, p. 29) e Brick Busters (correção de listagem
anterior). A pasta reservada `cogitado-crow-eagle/` foi
renomeada para `highway-robbery/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (20 ou 30 dólares), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** anda para trás/frente na pista, **A/Z** troca de
  faixa (são **8 faixas**, entre os acostamentos com árvores)
  e **M** (ou fogo, no joystick 1) é o **turbo**: a pista
  rola o dobro de rápido e cada dólar vale o dobro.
- **Dólar** vale 10 pontos (20 no turbo) e conta 1 para a
  cota; **saco de dólares** vale 50 pontos e conta 3.
  Passar raspando num carro do tráfego, na faixa vizinha,
  vale 5 pontos de quase-batida. A distância também soma.
- **Carros do tráfego e cones** tiram uma vida na batida.
  São 3 vidas; na metade da cota ganha-se uma vida extra.
- A **gasolina** cai a cada rolagem da pista e sobe ao pegar
  dólares e sacos; ficar sem gasolina custa uma vida. O
  nível muda a velocidade da rolagem, a densidade do tráfego
  e o tanque inicial (420/360/300).
- **Cota:** 20 dólares (padrão) ou 30. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, dólares/cota e vidas; as linhas de
  informação mostram dólares e gasolina.

## Adaptações declaradas

- Do original vêm a rodovia de 8 faixas vista de cima, o
  carro “>”, os dólares apanhados na pista, a rolagem para a
  esquerda e o placar. Cota de 20/30 dólares, níveis, vidas,
  carros e cones como perigo, saco que vale 3, turbo que
  dobra pontos, gasolina, quase-batida e bônus são acréscimos
  do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/highway-robbery.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `highway-robbery.wav` / `highway-robbery.cas` | `highway-robbery-basic.wav` / `highway-robbery-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `highway-robbery-mono.wav` / `highway-robbery-mono.cas` | `highway-robbery-mono-basic.wav` / `highway-robbery-mono-basic.cas` |
| SG6 em blocos | `highway-robbery-sg6.wav` / `highway-robbery-sg6.cas` | `highway-robbery-sg6-basic.wav` / `highway-robbery-sg6-basic.cas` |

Na CG6, asfalto azul, acostamentos e árvores verdes,
tracejados e dólares amarelos, carro do jogador, tráfego e
cones vermelhos. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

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
| `highway-robbery` | `$35CF` |
| `highway-robbery-basic` | `$37AD` |
| `highway-robbery-mono` | `$3561` |
| `highway-robbery-mono-basic` | `$373F` |
| `highway-robbery-sg6` | `$35A0` |
| `highway-robbery-sg6-basic` | `$377E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  objetos da pista, apanha dólares desviando de carros e
  cones até fechar a cota pelo teclado e apanhar dólares pelo
  joystick 1, além de direção manual, Q inerte, pausa, cota
  30 e derrota por batidas repetidas:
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

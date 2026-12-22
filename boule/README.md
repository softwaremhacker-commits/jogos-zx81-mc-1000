# Boule — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 336 da frente ZX 81 - MC 1000. A roleta de 9
números do cassino europeu: aposte nos pares, ímpares,
manque, passe, pretos ou brancos — ou num número único que
paga 7x1 — e torça para a bola não cair no 5, o número da
banca.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Frog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in
confirmado ainda não convertido:

- **Programming Boule**, de **George T. Milonas**, type-in
  **TS1000/ZX81**;
- revista ***SYNC***, volume 4, número 2, edição de
  **março/abril de 1984**, página **82**;
- o corpo da edição confere a mecânica: roda fixa como a da
  roleta, bola girando pela pista até cair numa de **18
  casas** com os números **1 a 9** repetidos em lados
  opostos; o **5 é o número da banca** e quem apostou perde
  quando ele sai; são seis combinações de aposta (**A**
  Pairs, **B** Impairs, **C** Manque, **D** Passe, **E**
  Black, **F** White) mais o número único, tudo pagando
  **1x1**, exceto o número único, que paga **7x1**; saldo
  inicial de **100**, mesa e opções sempre na tela e um
  pisca-pisca no lugar da bola para dar suspense.

Anti-duplicado: slug `boule`, título, variante
`programming-boule` e fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. Candidatos descartados: os ZX81 de
Sinclair Programs de abril de 1984 (Aztec Tomb, Piranha,
Feed the Fish, Reckless Russian Roulette e demais) já
convertidos; Addresser, Revolving Tetrahedron,
Multi-Coloured Pyramid e Fool Your Teacher, da seção de
iniciantes da mesma edição, são de Spectrum no corpo da
revista; Knight's Tour e Meteors, da mesma SYNC, já
convertidos. A pasta reservada `cogitado-fox-frog/` foi
renomeada para `boule/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 bancas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe a aposta (**A** pares 2468, **B** ímpares
  1379, **C** manque 1234, **D** passe 6789, **E** pretos
  1368, **F** brancos 2479, **G** número único) e **A/Z**
  muda o valor da aposta (5/10/15/25, com teto da mesa por
  nível) ou o número, na aposta G. **M** (ou fogo) gira a
  bola. No joystick 1, as direções e o fogo fazem o mesmo.
  A linha de informação mostra saldo e aposta
  (`SALDO 160 AP 25`) e a aposta escolhida com seus números.
- A bola percorre as **18 casas** da roda (números 1 a 9 nos
  dois lados) desacelerando até cair numa delas. Apostas
  **A–F pagam 1x1**; o **número único paga 7x1**, inclusive
  apostando no próprio 5.
- **Saiu o 5, a banca leva:** toda aposta A–F perde quando
  cai o número da banca, mesmo ímpares e manque/passe.
- **Banca:** saldo inicial **100**. A meta e o limite de
  giros vêm do nível: fácil meta **175** em **30** giros
  (aposta até 25), normal **200** em **25** (até 15),
  difícil **250** em **20** (até 10). Atingir a meta fecha
  a banca (+500 mais 5 por giro restante); saldo abaixo de
  5 ou giros esgotados custam uma vida.
- **Cota:** 2 bancas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, bancas/cota e vidas; as fichas
  sob a roda acompanham o saldo.

## Adaptações declaradas

- Meta da banca, limite de giros, teto de aposta por nível,
  cota de 2/3 bancas, vidas, pontos e bônus são acréscimos
  do padrão da frente para partida solo curta; do original
  vêm a roda de 18 casas com 1 a 9 repetidos, o 5 da banca,
  as seis combinações A–F pagando 1x1, o número único
  pagando 7x1, o saldo 100 e a mesa sempre na tela.
- No original o valor da aposta era digitado; aqui **A/Z**
  alterna 5/10/15/25 com teto da mesa por nível, e a bola
  animada desacelerando substitui o pisca-pisca do type-in.
- Cores das casas adaptadas às paletas CG6/SG6 (pretos em
  verde escuro, brancos em amarelo, casa 5 em vermelho); na
  RG6, pretos sólidos, brancos vazados e o 5 com miolo
  branco, tudo preto sobre branco.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/boule.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `boule.wav` / `boule.cas` | `boule-basic.wav` / `boule-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `boule-mono.wav` / `boule-mono.cas` | `boule-mono-basic.wav` / `boule-mono-basic.cas` |
| SG6 em blocos | `boule-sg6.wav` / `boule-sg6.cas` | `boule-sg6-basic.wav` / `boule-sg6-basic.cas` |

Na CG6, mesa azul, casas pretas verdes, brancas amarelas,
casa 5 vermelha, bola vermelha e textos amarelos e
vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na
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
| `boule` | `$37F2` |
| `boule-basic` | `$39D0` |
| `boule-mono` | `$37C9` |
| `boule-mono-basic` | `$39A7` |
| `boule-sg6` | `$3883` |
| `boule-sg6-basic` | `$3A61` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê o
  número sorteado, acerta o número único pagando 7x, fecha a
  cota de 2 bancas pelo teclado e uma banca pelo joystick 1,
  além de giro perdido com débito, pausa, cota 3 e derrota
  por falência:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **101/101**.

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

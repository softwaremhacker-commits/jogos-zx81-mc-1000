# Probe — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 346 da frente ZX 81 - MC 1000. Sete chaves, sete
fechaduras embaralhadas sob um escudo: descubra, pelo encaixe
dos pinos, qual chave pertence a cada fechadura, no menor
número de tentativas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Cock and the
Fox”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Probe**, type-in **ZX81 16K** (autor não localizado no
  corpo da edição);
- revista ***Your Computer***, edição de **dezembro de
  1982**, páginas **52–53**;
- o corpo da edição confere a mecânica: sete chaves
  diferentes, com até três pinos e sete combinações, devem
  ser encaixadas nas fechaduras corretas no menor número de
  tentativas; as chaves ficam em sequência na parte de baixo
  da tela, as fechaduras são embaralhadas pelo computador no
  centro e cobertas por uma grade/escudo para o jogador não
  ver a sequência (o jogo de iniciante deixa o escudo de
  fora); uma chave pode encaixar em mais de uma fechadura,
  mas só o conjunto todo alojado garante a certa em cada uma;
  fechadura ocupada não recebe outra, a chave mantém o número
  dela e precisa sempre ter um lar — para sair de uma
  fechadura, tem de encaixar em outra antes.

Anti-duplicado: slug `probe`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (Alphaprobe, já
convertido, é outro jogo). A pasta reservada
`cogitado-cock-fox/` foi renomeada para `probe/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 cofres), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** escolhe a fechadura (1 a 7, cursor de cima),
  **A/Z** escolhe a chave (1 a 7, cursor de baixo) e **M**
  (ou fogo) tenta o encaixe. No joystick 1, as direções e o
  fogo fazem o mesmo. A linha de mensagem mostra a escolha
  (ex.: `CHAVE 3 FECH 5`).
- Cada chave tem um padrão de **pinos** (combinações de até
  três) e cada fechadura um padrão de **furos**, embaralhado
  a cada cofre. A chave **encaixa** se todos os pinos dela
  cabem nos furos da fechadura — por isso uma chave pode
  encaixar em mais de uma, e só alojar as sete garante que
  cada uma está na sua. Encaixe vale **50 pontos**, ou **100**
  se for a fechadura exata da chave.
- Fechadura **ocupada** não recebe outra chave (não gasta
  tentativa). Chave já alojada pode **mudar** de fechadura:
  se encaixar na nova, a antiga fica livre; se não encaixar,
  ela fica onde estava. Tentativa que falha deixa um
  **marcador** da chave tentada sob a fechadura.
- **Nível:** fácil é o jogo de iniciante do original, **sem
  escudo** (furos visíveis) e orçamento de **40 tentativas**;
  normal e difícil têm **escudo** sobre as fechaduras, com
  **30** e **22** tentativas. Estourar o orçamento custa uma
  vida.
- **Cota:** 2 cofres abertos (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante. Abrir um cofre
  vale 500 mais 10 por tentativa restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cofres/cota e vidas; as linhas de
  informação mostram cofre e movimentos (`COFRE 1 MOV 5`) e
  chaves alojadas e tentativas restantes (`CHAVES 3/7 R35`).

## Adaptações declaradas

- Os padrões de pinos/furos são as sete combinações de três
  posições, numeradas de 1 a 7 para chaves e fechaduras; o
  encaixe é o subconjunto dos pinos nos furos.
- Orçamento de tentativas por nível, pontos por encaixe,
  cota de 2/3 cofres, vidas, vida extra na metade e bônus —
  acréscimos do padrão da frente para partida solo curta. Do
  original vêm as sete chaves e fechaduras, o embaralhamento,
  o escudo (e o iniciante sem escudo), o encaixe em mais de
  uma fechadura, a fechadura ocupada que não recebe outra e
  a chave que precisa sempre ter um lar.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/probe.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `probe.wav` / `probe.cas` | `probe-basic.wav` / `probe-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `probe-mono.wav` / `probe-mono.cas` | `probe-mono-basic.wav` / `probe-mono-basic.cas` |
| SG6 em blocos | `probe-sg6.wav` / `probe-sg6.cas` | `probe-sg6-basic.wav` / `probe-sg6-basic.cas` |

Na CG6, fundo azul, fechaduras vermelhas com os furos
vazados, chaves amarelas, chaves alojadas e cofres verdes.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `probe` | `$3483` |
| `probe-basic` | `$3661` |
| `probe-mono` | `$33C4` |
| `probe-mono-basic` | `$35A2` |
| `probe-sg6` | `$3473` |
| `probe-sg6-basic` | `$3651` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê os
  padrões das fechaduras, testa falha da chave 7, encaixe em
  fechadura não exata, fechadura ocupada, mudança de
  fechadura, escudo no normal e ausência dele no fácil, e
  aloja as sete chaves na fechadura exata de cada uma —
  fecha a cota de 2 cofres pelo teclado e um cofre pelo
  joystick 1, além de pausa, cota 3 e derrota por orçamento
  no difícil:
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

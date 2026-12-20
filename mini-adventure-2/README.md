# Mini Adventure II — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 286 da frente ZX 81 - MC 1000. À deriva no espaço,
você investiga uma estação aparentemente deserta e precisa
achar a nave no hangar para escapar — decidindo, sala a
sala, entre duas opções.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox as King”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca
da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Mini Adventure II**, de **Russell Wooberry**, type-in
  para o **ZX81 1K** em ***Sinclair Programs***, **junho de
  1984**, **p. 51** (sumário na seção ZX-81; o corpo da
  edição confere “written for the 1K ZX-81”);
- a descrição pública da edição confere a mecânica: à
  deriva no espaço, investigar uma estação aparentemente
  deserta; a única saída é achar a nave no hangar
  (“shuttle bay”); o programa tem lutas, saltos de vãos e
  coleta de dinheiro, com decisões apertando **1** para a
  primeira opção/sim e **2** para a segunda/não; os
  inimigos são robô, alien e sentinela, e há porta, vão,
  campo de força e o hangar com custo.

Anti-duplicado: slug `mini-adventure-2`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes de grafia com e
sem hífen — livres. Candidatos descartados na conferência:
Climber (já convertido, de outra fonte), Kami, Phase, Tree
Eaters e Car Park (o corpo das edições prova que são de
Spectrum, não ZX81). A pasta reservada `the-fox-as-king/`
foi renomeada para `mini-adventure-2/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 fugas), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1 também
  é possível — quem começa escolhe o controle, sem misturar.
- Cada estação é uma sequência de salas até o hangar. Cada
  sala mostra o evento no centro, entre a comporta e o
  hangar, com o astronauta andando no topo, e **duas opções**
  embaixo, como o 1/2 do original: **O/P** e **A/Z** movem o
  cursor e **M** confirma; no teclado, as teclas **1** e
  **2** decidem direto. No joystick 1, as direções e o fogo
  fazem o mesmo.
- **Porta:** luz verde, abrir vale +30; luz vermelha,
  abrir é armadilha (força −5); contornar custa força −1.
- **Inimigo** (robô, alien ou sentinela, com o poder à
  vista): lutar custa metade do poder em força e rende
  créditos e pontos; fugir volta uma sala, descansa
  (força +3) e gasta 3 s.
- **Vão:** pular só funciona se a largura couber no
  impulso do nível (8/7/6); cair custa força −6 e tenta de
  novo; contornar custa força −2.
- **Dinheiro:** pegar rende 10–30 créditos, mas com alarme
  o guarda cobra força −4; deixar é seguro.
- **Campo de força:** desligar gasta a bateria (que
  recarrega 1 por sala); atravessar cobra a intensidade
  em força.
- **Hangar:** ao fim das salas, embarcar custa **20
  créditos** — sem eles, a estação segue rendendo salas
  até juntar o bastante; ficar coleta mais um pouco.
- **Força 20** por estação e relógio por estação: sem
  força ou sem tempo custa uma vida. O **drone** cruza o
  topo de tempos em tempos (aviso “DRONE VEM!”); se chegar
  ao hangar, rouba **5 s** do relógio.
- **Nível fácil:** 6 salas, 60 s. **Normal:** 8 salas,
  50 s. **Difícil:** 10 salas, 40 s e inimigos mais fortes.
- **Cota:** 3 fugas (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas; a linha do
  evento mostra sala e, embaixo, força, créditos e tempo
  (`F20 CR0 T59`).

## Adaptações declaradas

- Salas em sequência com estatísticas à vista (luz da
  porta, poder do inimigo, largura do vão × impulso, valor
  e alarme do dinheiro, intensidade do campo × bateria)
  são a forma jogável das decisões 1/2 do original; do
  original vêm a estação deserta, a nave no hangar como
  única saída, lutar, pular vãos, coletar dinheiro, os
  inimigos robô/alien/sentinela, porta, campo de força e
  o custo do hangar.
- O drone que rouba tempo, o relógio por estação, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou 1/2, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/mini-adventure-2.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `mini-adventure-2.wav` / `mini-adventure-2.cas` | `mini-adventure-2-basic.wav` / `mini-adventure-2-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `mini-adventure-2-mono.wav` / `mini-adventure-2-mono.cas` | `mini-adventure-2-mono-basic.wav` / `mini-adventure-2-mono-basic.cas` |
| SG6 em blocos | `mini-adventure-2-sg6.wav` / `mini-adventure-2-sg6.cas` | `mini-adventure-2-sg6-basic.wav` / `mini-adventure-2-sg6-basic.cas` |

Na CG6, espaço azul, evento e astronauta amarelos, parede
e piso verdes, perigo e cursor vermelhos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos e
as opções em fonte de blocos 3×5.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `mini-adventure-2` | `$3DA9` |
| `mini-adventure-2-basic` | `$3F87` |
| `mini-adventure-2-mono` | `$3D38` |
| `mini-adventure-2-mono-basic` | `$3F16` |
| `mini-adventure-2-sg6` | `$3D3E` |
| `mini-adventure-2-sg6-basic` | `$3F1C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  cursor/opção recomendada, espera o drone cruzar e roubar
  tempo, decide errado de propósito, fecha a cota de 3
  fugas pelo teclado (incluindo a tecla 1 direta), deixa o
  tempo esgotar, além de pausa, cota 5, nível difícil, fuga
  e derrota por tempo esgotado pelo joystick 1:
  - CG6: **96/96**;
  - RG6: **97/97** (checagem extra preto sobre branco);
  - SG6: **96/96**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

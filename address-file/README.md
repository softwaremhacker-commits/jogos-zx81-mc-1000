# Address File — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 369 da frente ZX 81 - MC 1000. No arquivo de
endereços, cada pedido é um modo do programa original —
buscar por nome, buscar por cidade, alterar o telefone
ou incluir uma ficha — e a ficha certa tem de ser
escolhida entre quatro listadas, contra o tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Snake and
the Rat”** (fábula). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81/TS1000 confirmado ainda não convertido:

- **Address File** (ADDFILE), de **George W. Miller**,
  type-in **ZX81/TS1000** em BASIC;
- revista ***Compute!***, edição de **março de 1983**
  (página não localizada nas descrições públicas
  consultadas; o cabeçalho do programa cita a revista e
  o mês/ano);
- o programa guarda até 100 fichas com nome, endereço,
  cidade, CEP e telefone, com modos de incluir, alterar,
  listar e buscar por nome ou por cidade.

Anti-duplicado: slug `address-file`, título e variantes
`addressfile`, `address book` e `addfile` foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/` — livres. A pasta reservada
`cogitado-snake-rat/` foi renomeada para `address-file/`
só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
programa, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 atendimentos), **H** abre
  a ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada traz um **pedido**, em ciclo pelos modos
  do original: **busca nome** (nome e código da cidade),
  **busca cidade** (só uma ficha é da cidade pedida),
  **altera fone** (nome e telefone novo) e **inclui
  ficha** (nome e código da cidade da ficha nova). As
  quatro fichas listadas fazem o papel do modo listar.
- **O/P** e **A/Z** movem o cursor entre as quatro
  fichas (a gaveta escolhida fica em destaque no
  armário); **M** ou fogo confirma.
- **Ficha certa:** 100 pontos mais 2 por segundo
  restante; sequência de 3 acertos sem erro dá bônus de
  50. **Ficha errada** ou **tempo esgotado** custa uma
  vida. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **Nível:** fácil — 25 segundos e fichas erradas bem
  diferentes; normal — 18 segundos e fichas erradas
  partilhando nome ou dado; difícil — 12 segundos e
  fichas erradas com nome ou código de cidade parecido.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, atendimentos/cota e vidas; as
  linhas de informação mostram o modo do pedido, os
  dados pedidos e o tempo restante.

## Adaptações declaradas

- Do original vêm o título, o autor, a fonte, os campos
  da ficha e os quatro modos de operação. O utilitário
  de arquivo virou jogo de atendimento rápido: escolher
  a ficha certa entre quatro, com tempo por pedido,
  cota de 6/10 atendimentos, níveis, vidas, pontos e
  bônus — acréscimos do padrão da frente para partida
  solo curta.
- Nomes reduzidos a 3 letras, cidades por código de 3
  letras e telefone de 4 dígitos, para a ficha caber na
  tela; clientes e cidades são fictícios, de cidades do
  Espírito Santo.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/address-file.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `address-file.wav` / `address-file.cas` | `address-file-basic.wav` / `address-file-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `address-file-mono.wav` / `address-file-mono.cas` | `address-file-mono-basic.wav` / `address-file-mono-basic.cas` |
| SG6 em blocos | `address-file-sg6.wav` / `address-file-sg6.cas` | `address-file-sg6-basic.wav` / `address-file-sg6-basic.cas` |

Na CG6, armário azul com gavetas verdes, fichas e textos
amarelos e gaveta escolhida vermelha. Na RG6, gavetas
pretas sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas, e as fichas só são reescritas
  quando o cursor ou o pedido muda.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `address-file` | `$38D4` |
| `address-file-basic` | `$3AB2` |
| `address-file-mono` | `$3876` |
| `address-file-mono-basic` | `$3A54` |
| `address-file-sg6` | `$3836` |
| `address-file-sg6-basic` | `$3A14` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  move o cursor até a ficha certa e confirma — fecha a
  cota de 6 pelo teclado passando pelos quatro modos e
  um atendimento pelo joystick 1, além de ficha errada,
  pausa, cota 10 e derrota por tempo esgotado:
  - CG6: **92/92**;
  - RG6: **93/93** (checagem extra preto sobre branco);
  - SG6: **92/92**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

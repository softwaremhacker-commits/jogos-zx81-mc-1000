# Missile! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Parrot and
the Cat"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Missile!**, type-in ZX81 em *Computer Battlegames*
  (Usborne, 1982), de Daniel Isaaman e Jenny Tyler;
  instruções nas pp. 28–29 e versão ZX81 na p. 35 (índice e
  descrição conferidos: três bases de mísseis, cada uma capaz
  de lançar um míssil; um avião inimigo se aproxima e o
  jogador julga a altura e a velocidade dele e dispara os
  mísseis um a um — primeiro o da esquerda, depois o do meio,
  depois o da direita — apertando uma tecla, para ver quantos
  aviões inimigos consegue derrubar).

O slug `missile` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte livro + ano + página; `missile-command`
e `robot-missile` são outros jogos). A pasta reservada
`the-parrot-and-the-cat/` foi renomeada para `missile/` só
depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Um **avião inimigo** atravessa o céu da esquerda para a
direita, em uma de **6 fileiras** de altura, passando sobre
as suas **três bases** (colunas 2, 7 e 12), cada uma com um
míssil. Julgue a altura e a velocidade e **lance na hora
certa**: o míssil sobe reto da base e a explosão alcança a
casa vizinha. Derrubar vale pontos; deixar o avião escapar
pela direita custa uma das **3 vidas**. As bases são
recarregadas a cada avião.

- Abater um avião vale **+100 pontos** mais 2 por unidade de
  ritmo da travessia (quanto mais rápida, mais vale).
- **Cota: 8 ou 12 aviões** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** o avião acelera e **muda de fileira**
  no meio da travessia ("MUDOU ALTURA!").
- Ritmo da travessia: 16/12/8 quadros por passo conforme o
  nível (fácil / normal / difícil), apertando aos poucos
  conforme os abates passam. **A** no título muda o nível;
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o avião em 16 colunas e 6 fileiras, as
bases nas colunas 2, 7 e 12 recarregadas a cada avião, a
escolha da base com O/P ou A/Z (sem escolher, vale a ordem
esquerda–meio–direita do original), a explosão alcançando a
casa vizinha, os pontos por abate, as 3 vidas, a aceleração e
a mudança de fileira na metade da cota e a cota são acréscimos
do molde sobre a descrição pública (três bases, julgar altura
e velocidade e lançar os mísseis um a um apertando uma tecla).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ou **A/Z** escolhe a base e **M** lança
  o míssil dela. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** (e cima/baixo, que
  também deslocam) escolhe a base e o botão de fogo lança.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/missile.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `missile.wav` / `missile.cas` | `missile-basic.wav` / `missile-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `missile-mono.wav` / `missile-mono.cas` | `missile-mono-basic.wav` / `missile-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `missile-sg6.wav` / `missile-sg6.cas` | `missile-sg6-basic.wav` / `missile-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `missile` (CG6 gaming) | `$2C33` |
| `missile-basic` (CG6 BASIC) | `$2E11` |
| `missile-mono` (RG6 gaming) | `$2C53` |
| `missile-mono-basic` (RG6 BASIC) | `$2E31` |
| `missile-sg6` (SG6 gaming) | `$2C77` |
| `missile-sg6-basic` (SG6 BASIC) | `$2E55` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito a cada varredura e
desenho incremental (sem redesenhar a tela inteira a cada
quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **91/91**
- RG6: **92/92** (checagem extra de preto sobre branco)
- SG6: **91/91**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, escolher a base com O/P e A/Z, lançamento
com M e ordem esquerda–meio–direita, bases e mísseis marcados
na grade, ritmo por nível, piloto automático calculando a hora
do lançamento até cumprir a cota, metade da cota, cena do avião
surgindo, bônus, deixar escapar de propósito até perder as
vidas no difícil, pausa com ESPAÇO/ENTER/R/T e partida completa
pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/missile.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

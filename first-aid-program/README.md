# First Aid Program — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 578 da frente ZX 81 - MC 1000. Plantão na
clínica: cada paciente chega com um dos seis temas de
primeiros socorros e você precisa acertar o sinal, a
ação imediata e o cuidado — errar repete a etapa, como
no curso original.

## Origem e troca declarada

O cogitado reservado da sequência era **“Alohaman
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **The First Aid Program**, da **Network Computer
  Systems Ltd**, programa **ZX81 16K** em BASIC;
- resenhado por **Nick Pearce** na revista
  ***ZX Computing***, edição de **junho/julho de 1983**,
  página **34**, na seção “A stitch in time?”;
- o corpo da edição confere a mecânica: curso curto de
  instrução para reconhecer sinais de perigo e as ações
  imediatas em **sufocação, sangramento, envenenamento,
  queimaduras e escaldos, fraturas e choque**; menu
  para estudar, revisar ou testar-se em cada um dos
  assuntos, e **resposta errada repete a seção** do
  tema. Na mesma página, *Wordfit* já foi convertido
  antes; este é o outro programa da resenha.

Anti-duplicado: slug `first-aid-program`, título e
variantes com e sem hífen (`firstaid`, `first-aid`) e
fonte+edição+página foram conferidos nos 3 catálogos
(principal, faixa B e faixa C), em `repo/` e em todas as
pastas `sequencia-*/` das três faixas, incluindo as
paralelas das sequências 577 e 578 — livres. Candidatos
descartados no caminho: *Ol' Faithful* (o corpo da
Sinclair Programs de jul/ago 1982 prova que é programa
**ZX80**, de somas para crianças), *Leprechaun's Gold*
e *Transylvanian Tower* (Spectrum no corpo da edição) e
os type-ins já convertidos das edições conferidas. A
pasta reservada `cogitado-alohamen-apprentice-rat/` foi
renomeada para `first-aid-program/` logo ao decidir o
substituto, como reserva imediata, e as pastas paralelas
foram reconferidas antes de finalizar.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública do
corpo da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 pacientes), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada paciente sorteia um dos **6 temas** (sufocação,
  sangramento, envenenamento, queimadura, fratura,
  choque) e pede **3 etapas**: reconhecer o **sinal**,
  escolher a **ação** imediata e o **cuidado** seguinte.
  Em cada etapa há **4 cartões**; **O/P** (ou **A/Z**, ou
  as direções do joystick 1) escolhe o cartão e **M**
  (ou fogo) confirma. A linha de mensagem mostra o texto
  do cartão escolhido.
- Acerto vale **50 pontos** e avança a etapa; salvar o
  paciente vale mais **150 + o tempo restante**. **Erro
  repete a etapa**, como no original; **3 erros** no
  mesmo paciente, ou o **tempo esgotado** (90/60/40
  conforme o nível), custam uma vida.
- **Cota:** 6 pacientes (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pacientes/cota e vidas; as
  linhas de informação mostram o tema e a etapa com
  tempo e erros (ex.: `SANGRAMENTO`, `CUIDADO T89 E1`).

## Adaptações declaradas

- O curso com menu estudar/revisar/testar virou plantão
  com pacientes sorteados: as três etapas sinal/ação/
  cuidado e os 4 cartões por etapa são o formato de jogo
  da frente; os 6 temas e a regra “errou, repete a
  seção” vêm do original.
- Tempo por paciente conforme o nível, limite de 3
  erros, cota de 6/10 pacientes, níveis, vidas, pontos e
  bônus são acréscimos do padrão da frente para partida
  solo curta.
- Os textos dos cartões são redação própria em
  português, sem acentos, como no padrão da frente; não
  substituem um curso de primeiros socorros.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/first-aid-program.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `first-aid-program.wav` / `first-aid-program.cas` | `first-aid-program-basic.wav` / `first-aid-program-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `first-aid-program-mono.wav` / `first-aid-program-mono.cas` | `first-aid-program-mono-basic.wav` / `first-aid-program-mono-basic.cas` |
| SG6 em blocos | `first-aid-program-sg6.wav` / `first-aid-program-sg6.cas` | `first-aid-program-sg6-basic.wav` / `first-aid-program-sg6-basic.cas` |

Na CG6, clínica azul, janelas e cama vermelhas, cruz,
paciente e cartões amarelos, chão verde. Na RG6,
desenhos pretos sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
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
| `first-aid-program` | `$3490` |
| `first-aid-program-basic` | `$366E` |
| `first-aid-program-mono` | `$3430` |
| `first-aid-program-mono-basic` | `$360E` |
| `first-aid-program-sg6` | `$3422` |
| `first-aid-program-sg6-basic` | `$3600` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê tema e cartões da memória, erra de propósito (a
  etapa repete), acerta sinal/ação/cuidado e salva os
  6 pacientes da cota pelo teclado e um pelo joystick 1,
  além de metade com vida extra, pausa, cota 10 e
  derrota por 3 erros repetidos:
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

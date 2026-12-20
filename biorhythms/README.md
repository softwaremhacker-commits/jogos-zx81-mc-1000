# Biorhythms — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 285 da frente ZX 81 - MC 1000. O gráfico mostra
18 dias das três curvas do biorritmo — físico, emocional e
intelectual — e o jogo pede o dia do pico, do vale ou o dia
crítico do ciclo indicado, antes que o relógio acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Snake”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Biorhythms**, de **A West**, type-in **ZX81 16K** em
  **Sinclair Programs**, **abril de 1985**, seção
  **Beginners** (página não localizada no texto
  digitalizado da edição);
- o corpo da edição confere a mecânica: o utilitário traça
  os ciclos **físico, emocional e intelectual** a partir da
  data de nascimento informada, para o mês e ano pedidos,
  para o leitor conferir se a teoria do biorritmo se sustenta.

Anti-duplicado: slug `biorhythms`, título e fonte
revista+edição foram conferidos no catálogo, em `repo/` e em
todas as pastas `sequencia-*/`, incluindo variantes de grafia
com e sem hífen — livres. Descartados no caminho, por já
convertidos ou não serem ZX81 no corpo da edição: Clown (de
David Read, Sinclair Programs, junho de 1984, p. 5), Letter
Krazy e Lingo já convertidos; Sun King, Colours, Geography
Test e Manor Grounds são da coluna Spectrum da mesma edição
de junho de 1984. A pasta reservada `the-fox-and-the-snake/`
foi renomeada para `biorhythms/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 dias), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O gráfico tem **18 dias** e as três curvas senoidais dos
  ciclos clássicos: **físico de 23 dias**, **emocional de
  28** e **intelectual de 33**. A linha de informação pede o
  ciclo e o alvo, por exemplo `FISICO CRITICO`: o **pico** é
  o ponto mais alto da curva, o **vale** o mais baixo e o
  **dia crítico** o cruzamento com a linha do zero.
- **O/P** move o cursor de dia em dia, **A/Z** salta uma
  semana para trás ou para a frente e **M** (ou fogo) marca
  o dia. No joystick 1, as direções e o fogo fazem o mesmo.
- Acerto vale 50 + 25 por nível + segundos restantes, menos
  10 por dia de distância do dia exato. Dia errado custa
  **5 segundos** e dá a dica `MAIS CEDO` ou `MAIS TARDE`.
- **Níveis:** fácil, relógio de **60 s** e folga de **2
  dias** para cada lado do dia certo; normal, **45 s** e
  folga de **1 dia**; difícil, **30 s** e só o **dia exato**.
  Tempo esgotado custa uma vida. Como dois cruzamentos
  críticos cabem na janela de 18 dias, vale o cruzamento
  plantado longe das bordas do gráfico.
- **Cota:** 6 dias (padrão) ou 10. São 3 vidas; na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, dias/cota e vidas; as linhas de
  informação mostram o pedido (`INTELECTUAL PICO`) e dia e
  tempo (`DIA 11 TEMPO 53`). Um sol passeia pelo topo do
  gráfico.

## Adaptações declaradas

- O original é um utilitário de traçado de curvas, sem jogo:
  o jogo de achar pico, vale e dia crítico, a janela de 18
  dias, as fases sorteadas de cada ciclo, níveis, tolerância,
  relógio, dia errado custando tempo com dica, cota, vidas,
  pontos e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm os três ciclos e o
  gráfico do mês.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/biorhythms.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `biorhythms.wav` / `biorhythms.cas` | `biorhythms-basic.wav` / `biorhythms-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `biorhythms-mono.wav` / `biorhythms-mono.cas` | `biorhythms-mono-basic.wav` / `biorhythms-mono-basic.cas` |
| SG6 em blocos | `biorhythms-sg6.wav` / `biorhythms-sg6.cas` | `biorhythms-sg6-basic.wav` / `biorhythms-sg6-basic.cas` |

Na CG6, fundo azul, físico amarelo em blocos, emocional
vermelho em barras horizontais, intelectual verde em barras
verticais, cursor vermelho e legenda nas cores das curvas.
Na RG6, os mesmos desenhos pretos sobre fundo branco, com as
curvas distinguidas pela forma. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em blocos.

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
| `biorhythms` | `$36FE` |
| `biorhythms-basic` | `$38DC` |
| `biorhythms-mono` | `$3650` |
| `biorhythms-mono-basic` | `$382E` |
| `biorhythms-sg6` | `$3605` |
| `biorhythms-sg6-basic` | `$37E3` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  curva pedida na grade, acha o pico/vale/dia crítico e marca
  o dia — fecha a cota de 6 dias pelo teclado e um dia pelo
  joystick 1, além de dia errado custando 5 s, tempo
  esgotado, pausa, cota 10, níveis e derrota por vidas:
  - CG6: **102/102**;
  - RG6: **103/103** (checagem extra preto sobre branco);
  - SG6: **102/102**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.

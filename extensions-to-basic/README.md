# Extensions to Basic — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 434 da frente ZX 81 - MC 1000.
As rotinas USR que estendem o BASIC do ZX81:
inverter a tela, mostrar a memória livre,
listagem inversa e READ/DATA/RESTORE
simulados. O jogador escolhe a resposta certa
entre quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Geishas Apprentice and the Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da frente,
ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Extensions to Basic**, de **Coffey**, type-in
  **ZX81/TS1000** na revista ***SYNC***, volume 3,
  número 5, **setembro/outubro de 1983**, página
  **86**;
- a descrição pública confere as rotinas: USR
  para inverter todos os caracteres da tela,
  mostrar os bytes de memória livre, criar uma
  listagem inversa do programa e simular READ,
  DATA e RESTORE — os temas das perguntas.

Anti-duplicado: slug `extensions-to-basic`,
título e fonte revista+ano+página foram
conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes com e
sem hífen, com espaço e tudo junto — livres.
Candidatos livres descartados: Tree Snake,
Carpark, Jogger, Pseudo Logo e Chip Raid, que o
corpo da edição de maio de 1984 da Sinclair
Programs prova serem de Spectrum, apesar do
sumário; Tioga Toads, da SYNC v2 n1, é de ZX80
4K. A pasta reservada
`cogitado-geishas-apprentice-rat/` foi renomeada
para `extensions-to-basic/` só após confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda e **ENTER** começa
  no teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 perguntas**,
  em ciclo, com valores sorteados e o enunciado
  no quadro (linhas 10–40): os caracteres
  invertidos ao inverter as linhas dadas, a 32
  por linha; os bytes livres dos blocos dados, a
  64 por bloco; os caracteres da listagem
  inversa, a 10 por linha; os dados lidos pelos
  READ dados, a 3 por READ; os dados totais das
  linhas DATA, a 8 por linha; os RESTORE das
  voltas dadas, a 2 por volta; e o custo das
  chamadas USR, a 6 por chamada.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com as respostas embaralhadas e
  distratores vizinhos (mais/menos 1, 2, 10 ou
  256); **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida e mostra a resposta
  certa.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas do DATA e do USR.
  **Cota:** 6 acertos (padrão) ou 10. São 3
  vidas; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um conjunto de rotinas USR de
  extensão do BASIC; virou partida solo curta:
  quiz de 4 cartões sobre inverter a tela,
  memória livre, listagem inversa e
  READ/DATA/RESTORE, 7 perguntas girando com
  valores sorteados, distratores, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm o tema e as
  quatro rotinas.
- As regras de cada conta (32 caracteres por
  linha invertida, 64 bytes por bloco livre, 10
  por linha de listagem, 3 dados por READ, 8 por
  linha DATA, 2 RESTORE por volta, custo 6 por
  chamada USR) são valores redondos de exercício,
  declarados no enunciado de cada pergunta e na
  ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/extensions-to-basic.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `extensions-to-basic.wav` / `.cas` | `extensions-to-basic-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `extensions-to-basic-mono.wav` / `.cas` | `extensions-to-basic-mono-basic.wav` / `.cas` |
| SG6 em blocos | `extensions-to-basic-sg6.wav` / `.cas` | `extensions-to-basic-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (quadro, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `extensions-to-basic` | `$336C` |
| `extensions-to-basic-basic` | `$354A` |
| `extensions-to-basic-mono` | `$338F` |
| `extensions-to-basic-mono-basic` | `$356D` |
| `extensions-to-basic-sg6` | `$3510` |
| `extensions-to-basic-sg6-basic` | `$36EE` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a pergunta e os cartões, recalcula
  a resposta certa da forma e do valor
  perguntado, confere distratores distintos e
  na faixa, move o cursor 2×2 nos quatro
  sentidos, confirma o certo até fechar a cota
  de 6 pelo teclado e um acerto pelo joystick 1,
  além de Q inerte, pausa, cota 10 e derrota
  por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

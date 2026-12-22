# Great System Crashes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 456 da frente ZX 81 - MC 1000.
As grandes travadas do sistema: diante de um
programinha perigoso, o jogador prevê o
desfecho — reinicia, bagunça a tela, o código
fica guardado, some — e escolhe o cartão
certo entre quatro, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Harvesters Apprentice and the Rat"** (grafia
sem apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas, nem com a grafia "Harvester's". Pela
regra de troca da frente, ele foi substituído
por um título ZX81 confirmado ainda não
convertido:

- **Great System Crashes**, seção da página
  **138** do capítulo 15 de **Mastering Your
  Timex Sinclair 1000 Personal Computer**, de
  **Tim Hartnell** e **Dilwyn Jones** (Bantam
  Books, **1983**);
- é a seção do livro do TS1000 (o ZX81
  americano) sobre as grandes travadas do
  sistema e como evitá-las — não type-in só
  de Spectrum nem de ZX80.

Anti-duplicado: slug `great-system-crashes`,
título e fonte livro+ano+página foram
conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes
com e sem hífen — livres (`crash` e `crasher`
são outros títulos e outras fontes).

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
- Cada rodada gira por uma das **7 situações**,
  em ciclo, com o programinha no quadro (linhas
  10–40, ou pergunta direta): `RAND USR 0`
  reinicia a máquina (**BOOT**); `POKE` no
  arquivo de tela sem o 118 bagunça a
  **TELA**; baixar o `RAMTOP` e dar `NEW`
  deixa o código de máquina acima guardado
  (**FICA**); `NEW` faz a variável **SOME**r;
  a tecla que para o loop é o **SPC** (SPACE);
  `PRINT AT` fora da tela de 1K dá **ERR5**;
  e antes do crash, na fita, é **SAVE**.
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões** A–D
  em 2×2, com os desfechos embaralhados e
  distratores vizinhos; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma
  vida, e a mensagem mostra o desfecho certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas situações do loop e da fita.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de consulta sobre
  travadas; virou partida solo curta: quiz de
  4 cartões sobre sete situações clássicas de
  crash e de prevenção, com distratores,
  níveis, tempo, vidas, cota, pontos e bônus
  do padrão da frente. Da seção vêm o tema e
  as situações.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/great-system-crashes.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `great-system-crashes.wav` / `.cas` | `great-system-crashes-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `great-system-crashes-mono.wav` / `.cas` | `great-system-crashes-mono-basic.wav` / `.cas` |
| SG6 em blocos | `great-system-crashes-sg6.wav` / `.cas` | `great-system-crashes-sg6-basic.wav` / `.cas` |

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
| `great-system-crashes` | `$344A` |
| `great-system-crashes-basic` | `$3628` |
| `great-system-crashes-mono` | `$346D` |
| `great-system-crashes-mono-basic` | `$364B` |
| `great-system-crashes-sg6` | `$35EE` |
| `great-system-crashes-sg6-basic` | `$37CC` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a situação, recalcula o
  desfecho certo, confere distratores distintos
  e na faixa, move o cursor 2×2 nos quatro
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
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

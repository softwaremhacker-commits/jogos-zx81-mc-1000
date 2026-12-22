# What Do Computers Do? — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 403 da frente ZX 81 - MC 1000. O que
fazem os computadores: o jogador lê a listagem
curta e escolhe a resposta certa — ferramentas,
controle de máquinas, cálculo puro, máquina
dedicada ou de mente aberta, BASIC, hardware e
software — entre quatro cartões, antes que o
tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Electricians Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra
de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **What Do Computers Do?**, capítulo 1 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **1–3**;
- o corpo da edição confere a mecânica: há dois
  tipos de ferramenta (de trabalho mecânico, para
  os músculos, e de calcular/lembrar, para o
  cérebro); máquinas controlando máquinas (calibre
  de flechas, torno capstan, robôs que montam
  carrocerias); máquinas de cálculo puro, para
  contar dinheiro e bens, avançar o conhecimento e
  divertir; a máquina dedicada, com instruções para
  um só serviço, contra a de mente aberta, como o
  ZX81, que aceita instruções próprias — mas já
  entende uma linguagem, o BASIC; hardware é a
  parte física (ZX81, TV e gravador) e software
  são programas e manuais (manual, este livro,
  programas permanentes e os do próprio leitor).

Anti-duplicado: slug `what-do-computers-do`, título
e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes sem hífen, com
espaço e tudo junto — livres. As irmãs da 403
(cogitados Mechanics, Gardeners e Fishermans
Apprentice and the Rat) reivindicam em paralelo,
sem colisão com este substituto. A pasta reservada
`cogitado-electricians-apprentice-rat/` foi
renomeada para `what-do-computers-do/` só após
confirmar que o destino estava livre.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 respostas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do
  capítulo, em ciclo, com a pergunta no topo e a
  listagem de 4 linhas (10–40): **ferramentas**
  (músculo e cérebro), **controle** (calibre, torno
  e robôs), **cálculo puro** (dinheiro, saber e
  diversão), **dedicada?** (um uso ou mente
  aberta), **mente aberta** (letras do BASIC),
  **hardware** (ZX81, TV e gravador) e **software**
  (manuais, livro, programas permanentes e os
  seus).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida
  e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas dedicada e hardware. **Cota:** 6
  respostas
  (padrão) ou 10. São 3 vidas; na metade da cota
  ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, respostas/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro é introdutório e filosófico;
  virou partida solo curta: escolher a resposta
  entre 4 cartões, 7 temas girando, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vêm os dois tipos
  de ferramenta, os três exemplos de controle, os
  três usos do cálculo puro, dedicada contra mente
  aberta, o BASIC do ZX81 e as definições de
  hardware e software. As linhas de exemplo são
  novas e curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/what-do-computers-do.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `what-do-computers-do.wav` / `what-do-computers-do.cas` | `what-do-computers-do-basic.wav` / `what-do-computers-do-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `what-do-computers-do-mono.wav` / `what-do-computers-do-mono.cas` | `what-do-computers-do-mono-basic.wav` / `what-do-computers-do-mono-basic.cas` |
| SG6 em blocos | `what-do-computers-do-sg6.wav` / `what-do-computers-do-sg6.cas` | `what-do-computers-do-sg6-basic.wav` / `what-do-computers-do-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, listagem, cartões, placar) são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `what-do-computers-do` | `$323C` |
| `what-do-computers-do-basic` | `$341A` |
| `what-do-computers-do-mono` | `$325F` |
| `what-do-computers-do-mono-basic` | `$343D` |
| `what-do-computers-do-sg6` | `$33E0` |
| `what-do-computers-do-sg6-basic` | `$35BE` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e parâmetros, confere que o cartão
  certo é a resposta do tema, move o cursor 2×2 nos
  quatro sentidos, confirma a resposta certa até
  fechar a cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

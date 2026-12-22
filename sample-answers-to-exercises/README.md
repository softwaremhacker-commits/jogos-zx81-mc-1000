# Sample Answers to Exercises — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 404 da frente ZX 81 - MC 1000. Confira o
gabarito: o jogador lê o exercício curto e escolhe a
resposta certa — soma, produto, quadrado, dobro, LEN
do texto, metade e próximo da sequência — entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Drivers
Apprentice and the Rat”** (conto/fábula clássica).
Não foi localizada edição ZX81/TS1000 confirmada
desse título — só o conto. Pela regra de troca da
frente, ele foi substituído por um programa ZX81
confirmado ainda não convertido:

- **Sample Answers to Exercises**, Appendix 4 de
  **Robin Norman**, no livro **ZX81 BASIC Book**
  (Newnes, **1982**), páginas **148–159**;
- o corpo da edição confere: o sumário do livro
  lista o Appendix 4 nessa faixa, após os programas
  do Appendix 3 (pp. 121–147) e antes do Appendix 5,
  The 16K RAM Pack (p. 160) — é o gabarito com as
  respostas dos exercícios dos capítulos.

Anti-duplicado: slug `sample-answers-to-exercises`,
título e fonte livro+páginas foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes sem hífen, com
espaço e tudo junto — livres. Uma irmã da 404
reivindicou em paralelo `zx81-basic-in-8k-rom`, sem
colisão com este. A pasta reservada
`cogitado-drivers-apprentice-rat/` foi renomeada
para `sample-answers-to-exercises/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada:
a mecânica foi recriada a partir do título e da
descrição pública do apêndice, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 respostas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do
  gabarito, em ciclo, com a pergunta no topo e a
  listagem de 4 linhas (10–40): **soma**, **produto**,
  **quadrado** (A×A), **dobro**, **LEN texto**
  (letras de GABARITO), **metade** exata e
  **sequência** (próximo termo do passo).
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com
  as respostas embaralhadas; **M** (ou fogo)
  confirma. Erro ou tempo esgotado custa uma vida
  e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s
  e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50 extras
  nos temas dobro e metade. **Cota:** 6 respostas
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

- O apêndice do livro é um gabarito de consulta;
  virou partida solo curta: conferir a resposta
  entre 4 cartões, 7 temas girando, níveis, tempo,
  vidas, cota, pontos e bônus são acréscimos do
  padrão da frente. Do original vem a ideia de
  conferir as respostas dos exercícios; os valores
  são gerados na hora (soma, produto, quadrado,
  dobro, metade e sequência com passo), sem copiar
  exercício nem resposta do livro. As linhas de
  pista são novas e curtas para caber na tela.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão
  da frente.

## Versões e fitas

O mesmo fonte C (`src/sample-answers-to-exercises.c`) gera
três versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sample-answers-to-exercises.wav` / `sample-answers-to-exercises.cas` | `sample-answers-to-exercises-basic.wav` / `sample-answers-to-exercises-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sample-answers-to-exercises-mono.wav` / `sample-answers-to-exercises-mono.cas` | `sample-answers-to-exercises-mono-basic.wav` / `sample-answers-to-exercises-mono-basic.cas` |
| SG6 em blocos | `sample-answers-to-exercises-sg6.wav` / `sample-answers-to-exercises-sg6.cas` | `sample-answers-to-exercises-sg6-basic.wav` / `sample-answers-to-exercises-sg6-basic.cas` |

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
| `sample-answers-to-exercises` | `$339E` |
| `sample-answers-to-exercises-basic` | `$357C` |
| `sample-answers-to-exercises-mono` | `$33C1` |
| `sample-answers-to-exercises-mono-basic` | `$359F` |
| `sample-answers-to-exercises-sg6` | `$3542` |
| `sample-answers-to-exercises-sg6-basic` | `$3720` |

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

# Utilities — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 440 da frente ZX 81 - MC 1000.
Utilitários da oficina: gráfico, etiqueta,
anúncio, talão, calendário e avisos.
O jogador escolhe
a resposta certa entre quatro cartões,
antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Actors Apprentice and the Rat”** (grafia sem
apóstrofo). Não foi localizada edição
ZX81/TS1000 confirmada desse título nas
buscas — é conto/fábula clássica. Pela regra
de troca da frente, ele foi substituído por
um título ZX81 confirmado ainda não
convertido:

- **Utilities**, seção de **70 Games for the
  Timex/Sinclair 1000 and 1500**, de **Tim
  Hartnell** (Addison-Wesley, **1983**),
  página **193**;
- é a seção de utilitários do livro (Graphics
  Toolkit, p. 195, Label Printer, p. 201,
  Advertising Display, p. 203, Calendar,
  p. 205, e Checkbook Balance, p. 208),
  programas escritos
  para o ZX81/TS1000 — não type-in só de
  Spectrum nem de ZX80. Os jogos individuais
  da seção já foram convertidos; esta conversão
  é da seção, como quiz dela.

Anti-duplicado: slug `utilities`, título e
fonte livro+ano+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen, com espaço e tudo junto — livres
(utility/programas individuais da seção
são outros títulos).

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
  no quadro (linhas 10–40): os símbolos que
  restam de A com B usados (A−B); o total de A
  etiquetas em B fileiras (A×B); as letras que
  restam de A com B apagadas (A−B); os cheques
  de um total A com B para cada um (A/B exato);
  os dias de A meses com B dias mais 10 de
  feriado (A×B+10); as linhas que sobram de A
  gastando B páginas de 4 (A−4B); e os avisos
  de A cópias com B por aviso mais 5 de bônus
  (A×B+5).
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
  extras nas perguntas do calendário e dos
  avisos.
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

- A seção original reúne utilitários (kit de
  gráficos, etiquetas, anúncio, calendário e
  talão); virou partida solo curta: quiz de
  4 cartões sobre símbolos, etiquetas, letras,
  talão, calendário, páginas e avisos, 7
  perguntas girando com valores sorteados,
  distratores, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da
  frente. Da seção vêm o tema e os tipos de
  utilitário.
- As regras de cada conta (10 de feriado no
  calendário, páginas de 4 linhas, bônus de 5
  nos avisos) são valores redondos de exercício,
  declarados no enunciado de cada pergunta e
  na ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/utilities.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `utilities.wav` / `.cas` | `utilities-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `utilities-mono.wav` / `.cas` | `utilities-mono-basic.wav` / `.cas` |
| SG6 em blocos | `utilities-sg6.wav` / `.cas` | `utilities-sg6-basic.wav` / `.cas` |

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
| `utilities` | `$34B8` |
| `utilities-basic` | `$3696` |
| `utilities-mono` | `$34DB` |
| `utilities-mono-basic` | $36B9 |
| `utilities-sg6` | `$365C` |
| `utilities-sg6-basic` | `$383A` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a forma e os valores A e B,
  recalcula a resposta certa, confere distratores
  distintos e na faixa, move o cursor 2×2 nos
  quatro sentidos, confirma o certo até fechar a
  cota de 6 pelo teclado e um acerto pelo
  joystick 1, além de Q inerte, pausa, cota 10 e
  derrota por erros:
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

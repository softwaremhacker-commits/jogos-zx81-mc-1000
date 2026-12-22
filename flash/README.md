# Flash — TS1000 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 556 da frente ZX 81 - MC 1000. Os dígitos de
1 a 9 piscam em sequência embaralhada: um deles pisca
uma vez mais que todos os outros. Conte os flash e
aponte qual foi.

## Origem e troca declarada

O cogitado reservado da sequência era **“Lebanonmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in TS1000 confirmado ainda não convertido:

- **Flash**, Programa 1 do livro *Munchers: The
  Ultimate Timex/Sinclair Games Book*, de **Yin Chiu e
  Henry Mullish**, McGraw-Hill, 1984, Parte I (jogos
  para o Timex/Sinclair 1000), capítulo 1, pp. 11–19;
- o corpo do livro foi conferido: uma fila de dígitos
  1 a 9 em vídeo inverso fica na tela e o computador
  pisca dígitos ao acaso sob os correspondentes; só um
  deles pisca uma vez mais que os outros, e a linha de
  repetições diz exatamente quantas vezes ele piscou;
  o número de flash aumenta conforme o jogo avança,
  quatro acertos seguidos sobem o nível de dificuldade
  e um erro encerra a partida — não é Spectrum nem
  ZX80. Candidatos descartados no corpo da edição:
  Stopwatch e Ol' Faithful, da *Sinclair Programs* de
  1982, são programas de ZX80.

Anti-duplicado: slug `flash`, título, variantes com e
sem hífen e fonte+edição+página foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo as paralelas da sequência
556 (Albanymen, Sweethomemen e Brownsvillemen
Apprentice Rat) — livres. *Number Flash* e *Screen
Flash Program*, já convertidos, são outros programas.
A pasta reservada `cogitado-lebanonmen-apprentice-rat/`
foi renomeada para `flash/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do type-in, com as adaptações declaradas
abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda a velocidade dos flash e o tempo
  para responder: 20, 15 ou 10 segundos), **B** alterna
  a cota (6 ou 10 acertos), **H** abre a ajuda com um
  exemplo, e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A linha **“REPETE N VEZES”** diz quantas vezes o
  dígito certo vai piscar. Cada um dos outros oito
  dígitos pisca exatamente uma vez menos, tudo
  embaralhado; a barra de bloquinhos mostra o avanço
  da sequência. Quando os flash terminam, mova o
  cursor com **O/P** (ou esquerda/direita do joystick
  1) e confirme com **M** (ou fogo) — no teclado,
  também dá para apertar direto o dígito de 1 a 9.
  Acerto vale 100 vezes o número de repetições, mais
  bônus pelo tempo que sobrou.
- A cada **4 acertos** o nível sobe e as repetições
  aumentam (de 2 até 6), com sequências cada vez mais
  longas. Errar o dígito ou deixar o tempo acabar
  custa uma vida e mostra qual era o dígito certo.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra nível, rodada e tempo de
  resposta.

## Adaptações declaradas

- No original, a resposta é digitada e um erro encerra
  a partida na hora. Aqui responde-se com cursor e
  confirmação (ou dígito direto), e o erro custa 1 das
  3 vidas, no padrão da frente para partida solo curta.
- Cada outro dígito pisca exatamente uma vez menos que
  o alvo, em sequência embaralhada, para a contagem
  ser sempre decidível; o nível sobe a cada 4 acertos
  (não necessariamente seguidos), com repetições de 2
  a 6. Níveis de velocidade, cota 6/10, vidas, tempo de
  resposta e bônus são acréscimos do padrão da frente.
  Do original vêm a fila de dígitos 1 a 9, os flash sob
  os correspondentes, o dígito que repete uma vez mais,
  a linha de repetições e a subida de nível a cada 4
  acertos.
- Textos novos, em português e sem acentos, como no
  padrão da frente.
- Controles do MC-1000 (O/P e M, dígito direto ou
  joystick 1).

## Versões e fitas

O mesmo fonte C (`src/flash.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `flash.wav` / `flash.cas` | `flash-basic.wav` / `flash-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `flash-mono.wav` / `flash-mono.cas` | `flash-mono-basic.wav` / `flash-mono-basic.cas` |
| SG6 em blocos | `flash-sg6.wav` / `flash-sg6.cas` | `flash-sg6-basic.wav` / `flash-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho (o dígito que pisca acende em vermelho). Na
RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só o dígito que pisca, o cursor,
  a barra de avanço e as linhas alteradas são
  redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `flash` | `$2F18` |
| `flash-basic` | `$30F6` |
| `flash-mono` | `$2F3B` |
| `flash-mono-basic` | `$3119` |
| `flash-sg6` | `$30B0` |
| `flash-sg6-basic` | `$328E` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere as
  repetições, o dígito alvo, o total de flash e os
  pontos de cada rodada, joga pelo teclado movendo o
  cursor até o dígito certo até cumprir a cota de 6
  acertos (com vida extra na metade e subida de nível),
  testa pausa/R/T, cota 10 e Q inerte, e pelo joystick
  1 acerta um dígito e depois erra de propósito até
  perder as vidas:
  - CG6: **80/80**;
  - RG6: **81/81** (checagem extra preto sobre branco);
  - SG6: **80/80**.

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

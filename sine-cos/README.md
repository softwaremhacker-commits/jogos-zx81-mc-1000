# Sine/Cos — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 389 da frente ZX 81 - MC 1000. As **duas
curvas plotadas** do programa original viram partida: o
gráfico das alturas de **seno e cosseno** aparece com um
**ângulo marcado** (de 30 em 30 graus) e o jogador
escolhe, entre **quatro cartões**, o **par exato
(sen, cos)** daquele ângulo antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Slater and
the Rat”** (conto/fábula clássica). Não foi localizada
edição ZX81/TS1000 confirmada desse título — só o conto.
Pela regra de troca da frente, ele foi substituído por um
programa ZX81/TS1000 confirmado ainda não convertido:

- **Sine/Cos**, programa do livro **Getting Acquainted
  With Your ZX81**, de Tim Hartnell (Creative Computing
  Press, **1982**), páginas **7–8**, na seção “Serious
  Applications” (no sumário, entre Double Sine Wave e
  Cascading Sine Curves);
- o corpo da edição confere a mecânica: o programa plota
  no mesmo gráfico, ponto a ponto, a curva do seno e a
  curva do cosseno.

Anti-duplicado: slug `sine-cos`, título e fonte
livro+páginas foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo as variantes
`sinecos`, `sine-and-cos` e `sine-cosine` (sem ocorrência
como jogo convertido) e os vizinhos `double-sine-wave` e
`cascading-sine-curves` — são outros programas do mesmo
livro; as páginas 7–8 desse livro estavam livres para
este título. A pasta reservada `cogitado-slater-rat/` foi
renomeada para `sine-cos/` só após confirmar que o destino
não existia; as irmãs da sequência 389 reivindicam em
paralelo (uma já reivindicou `spiral-plot-unplot`), sem
colisão com este título.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública do livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- A tela mostra **“ANGULO”** em graus, as fileiras
  **“S”** e **“C”** com as alturas das duas curvas em
  dígitos de 0 a 6 ao longo da volta (0 = −1, 3 = 0,
  6 = +1), o marcador **“!”** sob o ângulo da vez e
  **quatro cartões** em grade 2×2, cada um com o par
  “S…”/“C…” e o cursor “>” no cartão escolhido. Os
  valores exatos usam **V = raiz** (por exemplo, sen 30 =
  +1/2 e cos 30 = +V3/2). Os distratores são a troca
  sen/cos, os sinais virados e rotações do par — sempre
  os quatro distintos, para haver uma só resposta certa.
- **O/P/A/Z** (ou o joystick 1) move o cursor entre os
  cartões; **M** (ou fogo) **marca** o cartão. Acerto
  vale **100 pontos** mais 5 por segundo restante e 10
  por acerto da sequência atual, e vem um ângulo novo.
  Erro ou tempo esgotado mostra “ERA OUTRO PAR!”, zera a
  sequência e custa **uma vida**.
- **Nível (A):** faixa de ângulos 0–90 / 0–180 / volta
  toda e tempo de 20/15/10 segundos (fácil/normal/difícil).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra o número da pergunta, o tempo e a
  sequência de acertos.

## Adaptações declaradas

- O original era um desenho sem jogador: ele só plotava
  as curvas do seno e do cosseno no mesmo gráfico. O
  gráfico em alturas digitais, o ângulo marcado, escolher
  o par exato entre quatro cartões, os distratores de
  troca/sinais/rotação, as faixas de ângulos por nível, o
  tempo por pergunta, as vidas, a cota de 6/10 acertos,
  os pontos e os bônus são acréscimos do padrão da frente
  para partida solo curta. Do original vêm as duas curvas
  sen/cos plotadas juntas.
- Na SG6 a tela vai em blocos, com curvas, cartões e
  placar também em blocos.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/sine-cos.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sine-cos.wav` / `sine-cos.cas` | `sine-cos-basic.wav` / `sine-cos-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sine-cos-mono.wav` / `sine-cos-mono.cas` | `sine-cos-mono-basic.wav` / `sine-cos-mono-basic.cas` |
| SG6 em blocos | `sine-cos-sg6.wav` / `sine-cos-sg6.cas` | `sine-cos-sg6-basic.wav` / `sine-cos-sg6-basic.cas` |

Na CG6, fundo azul com curvas e cartões amarelos e os
destaques em vermelho. Na RG6, tudo preto sobre fundo
branco. Na SG6, a tela em blocos sobre fundo preto, com
o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (curvas,
  cartões, informação, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sine-cos` | `$2F3A` |
| `sine-cos-basic` | `$3118` |
| `sine-cos-mono` | `$2F5D` |
| `sine-cos-mono-basic` | `$313B` |
| `sine-cos-sg6` | `$3066` |
| `sine-cos-sg6-basic` | `$3244` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê ângulo, faixa, par certo, par trocado, cartões e
  cursor da memória e confere que o par certo confere com
  as tabelas de sen/cos do ângulo, que os quatro cartões
  são distintos e que a faixa do nível bate — movimentos
  do cursor nas quatro direções, Q inerte no teclado,
  cota de 6 acertos pelo teclado com vida extra na
  metade, pausa, cota 10, acerto pelo joystick 1 e
  derrota por erros:
  - CG6: **89/89**;
  - RG6: **90/90** (checagem extra preto sobre branco);
  - SG6: **89/89**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

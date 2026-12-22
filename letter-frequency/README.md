# Letter Frequency — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 353 da frente ZX 81 - MC 1000. A frase aparece no
topo e você monta o gráfico de barras da frequência das
letras dela, com a escala automática do original — enquanto
o borrão de tinta cruza a tela para roubar seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Eagle and the
Snake”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Letter Frequency**, de **Andy Munro**, type-in para
  **ZX81 16K**;
- publicado na revista ***Sinclair Programs***, edição de
  **julho de 1983**, **página 21** (o sumário lista o programa
  na seção ZX-81 e o corpo da edição foi conferido);
- o corpo da edição confere a mecânica: achar a frequência
  das letras de uma língua serve da quebra de códigos ao
  estudo de linguística; o programa desenha um **gráfico de
  barras** da frequência das letras de qualquer palavra ou
  frase digitada, e a **escala do gráfico muda sozinha**
  (1:1, 1:2, 1:5 ou 1:10) para a letra mais frequente não
  sair da tela.

Anti-duplicado: slug `letter-frequency`, título e fonte
(revista + edição + página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. A pasta
reservada `cogitado-eagle-snake/` foi renomeada para
`letter-frequency/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 gráficos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A **frase** vem pronta em duas linhas no topo. Embaixo, o
  gráfico tem **10 barras**, uma para cada letra mostrada nos
  rótulos sob a cena (as letras mais frequentes da frase,
  completadas com letras-isca de conta zero, em ordem
  alfabética).
- **O/P** escolhe a barra (a escolhida fica vermelha e o
  rótulo ganha “>”), **A/Z** sobe e desce a altura dela
  (0 a 7) e **M** confirma o gráfico inteiro. No joystick 1,
  as direções e o fogo fazem o mesmo.
- A altura certa de cada barra é o **teto de conta ÷ escala**:
  a escala é automática como no original — **1:1** se a maior
  conta é até 7, **1:2** até 14, **1:5** até 35 e **1:10**
  acima disso — e aparece no rodapé (`ESC1:2`) e na mensagem
  de abertura da rodada.
- No **fácil** e no **normal**, barra **verde** é barra com a
  altura certa; no **difícil** não há esse retorno. Frases:
  fácil curtas com 60 s, normal com 45 s, difícil de letras
  repetidas (a escala sobe) com 30 s.
- Confirmar com alguma barra errada custa uma vida, diz
  quantas estão erradas (“10 ERRADAS!”) e a frase fica para
  corrigir. Deixar o tempo acabar também custa uma vida e
  troca a frase.
- O **borrão de tinta** cruza o topo de tempos em tempos
  (aviso “BORRAO VEM!”); se atravessar antes da confirmação,
  rouba **5 s** do relógio. A **lupa** passeia sobre as
  barras.
- Gráfico certo vale **50 + 20 por nível + segundos
  restantes**. **Cota:** 6 gráficos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma vida extra.
  Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, gráficos/cota, vidas e tempo.

## Adaptações declaradas

- Do original vêm a contagem da frequência das letras de uma
  frase, o gráfico de barras e a escala automática
  1:1/1:2/1:5/1:10 conforme a letra mais frequente.
- São acréscimos do padrão da frente: a frase vem pronta (em
  português, sem acentos) em vez de digitada, o jogador monta
  as alturas das 10 barras em vez de só ver o gráfico, a
  altura certa é o teto de conta/escala no gráfico de
  7 fileiras, o retorno verde no fácil/normal, letras-isca,
  lupa, borrão que rouba tempo, relógio por frase, pontos,
  vidas, cota e bônus.
- Controles do MC-1000 (O/P/A/Z + M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/letter-frequency.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `letter-frequency.wav` / `letter-frequency.cas` | `letter-frequency-basic.wav` / `letter-frequency-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `letter-frequency-mono.wav` / `letter-frequency-mono.cas` | `letter-frequency-mono-basic.wav` / `letter-frequency-mono-basic.cas` |
| SG6 em blocos | `letter-frequency-sg6.wav` / `letter-frequency-sg6.cas` | `letter-frequency-sg6-basic.wav` / `letter-frequency-sg6-basic.cas` |

Na CG6, fundo azul, barras amarelas, barra escolhida vermelha
e barras certas verdes. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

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
| `letter-frequency` | `$37FE` |
| `letter-frequency-basic` | `$39DC` |
| `letter-frequency-mono` | `$378D` |
| `letter-frequency-mono-basic` | `$396B` |
| `letter-frequency-sg6` | `$3791` |
| `letter-frequency-sg6-basic` | `$396F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  barra, alturas e alvos, espera o borrão cruzar e roubar
  tempo, confirma errado de propósito (a frase fica para
  corrigir), monta os 6 gráficos da cota pelo teclado, deixa
  o tempo esgotar no difícil, além de pausa, cota 10 e
  derrota pelo joystick 1:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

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
- Pasta completa com 40 itens.

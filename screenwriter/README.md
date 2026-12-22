# Screenwriter — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 319 da frente ZX 81 - MC 1000. A palavra-alvo
aparece no alto e as letras estão embaralhadas numa bandeja
de 9 cartões: pegue as letras na ordem certa e cada acerto
grava a letra gigante no cartaz, como o texto ampliado do
original. Feche a cota de cartazes antes de perder as vidas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sick Stag”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula. Pela regra de troca da
frente, ele foi substituído por um type-in ZX81 confirmado
ainda não convertido:

- **Screenwriter**, type-in para **ZX81**;
- publicado na ***Sinclair Programs***, edição de
  **novembro/dezembro de 1982**, **página 13** (o sumário
  lista Spirograph e Screenwriter na p. 13);
- o corpo da edição foi conferido: é uma rotina para produzir
  letras em escala grande, com no máximo quatro linhas de
  oito caracteres na tela; digita-se um texto de até sete
  caracteres e ele aparece ampliado, rolando para abrir
  espaço para o próximo, com uso junto à impressora do ZX-81
  pelo comando COPY. O autor não consta no texto da edição.

Anti-duplicado: slug `screenwriter`, título e fonte (revista
+ edição + página) foram conferidos no catálogo, em `repo/` e
em todas as pastas `sequencia-*/`, incluindo variantes de
grafia e slug com e sem hífen — livres. Armadilhas conferidas
na mesma edição: **Spirograph**, da mesma página, é programa
de **Spectrum**; **Prime Numbers** do sumário é no corpo
**Prime Factors**, para **ZX80** sem expansão; **Doodle** não
se confirmou no corpo da revista; **Music Machine** (p. 32)
foi evitado por lembrar o **Music** já convertido. A pasta
reservada `cogitado-sick-stag/` foi renomeada para
`screenwriter/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 cartazes), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- A palavra-alvo (até 7 letras, como o texto do original)
  aparece no alto. A bandeja tem 9 cartões: as letras da
  palavra mais distratores de fora dela, tudo embaralhado.
  **O/P** e **A/Z** movem o cursor (cartão vermelho; no
  joystick 1, as direções fazem o mesmo). **M** (ou fogo)
  pega a letra do cursor.
- Letra certa na ordem: o cartão fica verde com barrinha e a
  letra aparece gigante no cartaz abaixo da bandeja, valendo
  **10 pontos**. Completar a palavra fecha o cartaz e vale
  **100 pontos + 2 por segundo restante + 10 por erro
  poupado**. Pegar distrator, ou letra certa fora da ordem,
  conta erro; pegar cartão já usado não conta nada.
- **Nível fácil:** 60 s, palavras de 4–5 letras, até 3 erros
  tolerados e um ponto vermelho de dica sob a próxima letra.
  **Normal:** 45 s, palavras de 5–6 letras e 2 erros, sem
  dica. **Difícil:** 30 s, palavras de 6–7 letras e 1 erro,
  sem dica.
- Tempo esgotado ou erros esgotados custam uma vida e começa
  outro cartaz, mantendo os já prontos para a cota.
- **Cota:** 3 cartazes (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus de
  300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, cartazes/cota e vidas, a
  palavra-alvo e tempo, erros e letras pegas
  (`T57 ER1/3 L1/5`).

## Adaptações declaradas

- Do original vêm as letras em escala grande e o texto de até
  sete caracteres ampliado na tela. Aqui isso vira jogo: a
  palavra-alvo é sorteada de listas em português, as letras
  são pegas numa bandeja de cartões com cursor e M/fogo, em
  vez de digitadas, e o cartaz cresce letra a letra embaixo
  da bandeja, sem rolagem nem impressora.
- A dica do fácil, o relógio, o limite de erros, pontos,
  vidas, cota e bônus são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/screenwriter.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `screenwriter.wav` / `screenwriter.cas` | `screenwriter-basic.wav` / `screenwriter-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `screenwriter-mono.wav` / `screenwriter-mono.cas` | `screenwriter-mono-basic.wav` / `screenwriter-mono-basic.cas` |
| SG6 em blocos | `screenwriter-sg6.wav` / `screenwriter-sg6.cas` | `screenwriter-sg6-basic.wav` / `screenwriter-sg6-basic.cas` |

Na CG6, céu azul, cartões amarelos com letras azuis, cursor
vermelho, cartão usado verde com barrinha e letras gigantes
vermelhas no cartaz. Na RG6, cartões pretos com letras
brancas sobre fundo branco; o cursor inverte para branco com
moldura preta e o usado ganha barrinha branca. Na SG6,
letras coloridas em blocos sobre fundo preto, com moldura
pela cor do estado e o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas, e o cartaz só quando uma letra é pega.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `screenwriter` | `$3655` |
| `screenwriter-basic` | `$3833` |
| `screenwriter-mono` | `$374E` |
| `screenwriter-mono-basic` | `$392C` |
| `screenwriter-sg6` | `$3747` |
| `screenwriter-sg6-basic` | `$3925` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  palavra-alvo e a bandeja, erra num distrator, pega a
  primeira letra pela dica e completa três cartazes até
  fechar a cota pelo teclado, deixa o tempo esgotar, além de
  pausa, cota 5, nível difícil e derrota pelo joystick 1:
  - CG6: **111/111**;
  - RG6: **112/112** (checagem extra preto sobre branco);
  - SG6: **111/111**.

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

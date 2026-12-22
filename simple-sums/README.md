# Simple Sums — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 331 da frente ZX 81 - MC 1000. O quadro da sala
mostra a conta e dois ábacos com os operandos: escolha, entre
os 4 cartões, o cartão com a resposta certa antes que o tempo
acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Crab and the
Seagull”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ainda
não convertido:

- **Simple Sums**, de **R. G. Searle**, type-in da revista
  ***Sinclair Programs***, edição de **julho/agosto de 1982**,
  página **14** (no sumário, “SUMS”);
- o corpo da edição confere a mecânica: programa simples para
  crianças menores de oito anos fascinadas pelo ZX-81 — a
  criança escolhe o tipo de conta (somar, tirar, vezes ou
  dividir), entra os dois números e o computador mostra o
  resultado, levando-a pelos passos da aritmética simples de
  modo amigável.

Anti-duplicado: slug `simple-sums`, título, variante `sums` e
a fonte revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes com e sem hífen — livres (Sums and Fun for Infants,
da ZX Computing de 1983, é outro jogo). Candidatos descartados
da mesma edição: Ol'Faithful é programa ZX80 no corpo da
edição, Cover the Box é o Shut the Box já convertido e o Fire
Brigade do sumário é o Fire Escape no corpo, também já
convertido. A pasta reservada `cogitado-crab-seagull/` foi
renomeada para `simple-sums/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do corpo da edição, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- O quadro mostra a conta (exemplo da ajuda: 12 + 7 = ?, a
  resposta é 19), a operação, o tempo restante e os erros
  (E0/3 a E2/3). Embaixo, dois ábacos de três hastes
  (centenas, dezenas e unidades) mostram os dois operandos
  conta a conta, e os 4 cartões de resposta ficam em grade
  2x2, com moldura vermelha no cartão escolhido. **O/P**
  muda a coluna, **A/Z** muda a fileira e **M** (ou fogo)
  confirma o cartão. No joystick 1, as direções e o fogo
  fazem o mesmo.
- As operações giram a cada conta: soma, menos, vezes e — no
  difícil — divisão exata.
- **Níveis:** fácil, soma e menos com operandos até 20 e 45
  segundos por conta; normal, soma e menos até 80 e tabuada
  até 12x12, com 40 segundos; difícil, soma e menos até 99,
  vezes até 15x15 e divisão exata, com 30 segundos.
- Cartão errado é marcado com **X** e gasta uma tentativa,
  com nova chance na mesma conta. Na **terceira errada**, ou
  quando o **tempo esgota**, a resposta certa é mostrada no
  quadro e custa uma vida.
- **Pontos:** acerto vale 80 mais o tempo restante em
  segundos, menos 20 por tentativa errada (mínimo 40).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do original vêm as contas simples das quatro operações
  para crianças, apresentadas de modo amigável. A forma de
  jogo — o computador propõe a conta em vez de a criança
  entrar os números, resposta escolhida entre 4 cartões,
  ábacos dos operandos, cartão errado marcado, tempo por
  conta, níveis, vidas, pontos e bônus — é acréscimo do
  padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/simple-sums.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `simple-sums.wav` / `simple-sums.cas` | `simple-sums-basic.wav` / `simple-sums-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `simple-sums-mono.wav` / `simple-sums-mono.cas` | `simple-sums-mono-basic.wav` / `simple-sums-mono-basic.cas` |
| SG6 em blocos | `simple-sums-sg6.wav` / `simple-sums-sg6.cas` | `simple-sums-sg6-basic.wav` / `simple-sums-sg6-basic.cas` |

Na CG6, céu azul, quadro verde com ábacos amarelos de contas
vermelhas e azuis, cartões amarelos de moldura verde (vermelha
no escolhido) e textos vermelhos e amarelos. Na RG6, desenhos
pretos sobre fundo branco. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só os cartões do cursor, a barra do
  tempo e as linhas de informação são redesenhados.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `simple-sums` | `$33D3` |
| `simple-sums-basic` | `$35B1` |
| `simple-sums-mono` | `$33F0` |
| `simple-sums-mono-basic` | `$35CE` |
| `simple-sums-sg6` | `$34B1` |
| `simple-sums-sg6-basic` | `$368F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere a conta, erra dois cartões de propósito, acerta na
  terceira, fecha a cota de 6 pelo teclado, joga uma rodada
  pelo joystick 1, chega à divisão exata no difícil e perde
  as vidas errando cartões, além de cartão marcado, pausa,
  cota 10 e níveis:
  - CG6: **122/122**;
  - RG6: **123/123** (checagem extra preto sobre branco);
  - SG6: **122/122**.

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

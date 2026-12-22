# Ohm's Law — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 325 da frente ZX 81 - MC 1000. O circuito mostra
dois dos três valores — volts, amps e ohms — e pede o que
falta: ajuste o palpite pela lei de Ohm (V = I × R) e
confirme antes que o cofre feche.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Astronomer”**
(fábula de Esopo). Não foi localizada edição ZX81/TS1000
confirmada desse título — só a fábula, e um *Astronomer* de
Spectrum (1983/1984), que não é do ZX81. Pela regra de troca
da frente, ele foi substituído por um type-in ainda não
convertido:

- **Ohm's Law**, de Ken North, type-in da revista
  ***Sinclair Programs***, edição de **maio/junho de 1982**,
  página **29**;
- o corpo da edição confere a mecânica: listagem em BASIC
  com `PRINT AT` (ZX81) que pede volts, amps e ohms, com 0
  para a incógnita, e calcula a que falta — V = I × R,
  R = V / I ou I = V / R; a tela de exemplo da revista mostra
  240 volts, 34 ohms e a corrente calculada.

Anti-duplicado: slug `ohms-law`, título, variantes
`ohm`/`ohms`/`ohmslaw` e a fonte revista+edição+página foram
conferidos no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen — livres.
*Physics* e *Ammeter & Voltmeter Conversion* são outros
programas. Candidatos descartados: Compound Interest
(Sinclair Programs, julho/agosto de 1982, p. 40), reivindicado
por outro conversor da mesma sequência — a pasta reservada
`cogitado-astronomer/` tinha sido renomeada para ele e foi
abandonada na colisão, sem tocar no trabalho do outro
conversor; Cover the Box (julho/agosto de 1982, p. 42), que é
o Shut the Box já convertido; Fire Brigade (p. 28 da mesma
edição), que no corpo é Fire Escape, já convertido; e
Paintpad, Clearance e Generate (setembro/outubro de 1982),
que o corpo da edição prova serem de Spectrum. Esta pasta
nasceu com o slug `ohms-law/` só após confirmar que o destino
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
- A linha de informação mostra os dois valores dados e o
  pedido (**V=?**, **R=?** ou **I=?**); a outra mostra o
  **palpite** e a tentativa (T1/3 a T3/3). Quando o pedido é a
  corrente, o palpite vai em **décimos de ampere** (sufixo
  **D**: 70D = 7,0 A). **O/P** muda o palpite de 10 em 10,
  **A/Z** de 100 em 100 (a bandeira anda pelo gráfico das
  três barras V, I e R) e **M** (ou fogo) confirma: a moeda
  corre até o palpite. No joystick 1, as direções e o fogo
  fazem o mesmo.
- O valor certo sai da lei de Ohm: **V = I × R**,
  **R = V / I**, **I = V / R** (exemplo da ajuda: I5 e R60
  dão V300). O palpite começa na metade do valor certo.
- **Níveis:** fácil, corrente de 2 a 6 A e resistência de 20
  a 80 ohms; normal, 3 a 12 A e 30 a 150 ohms; difícil, 5 a
  20 A e 40 a 120 ohms. A tolerância do palpite de volts é
  50/30/10 por nível; a de ohms e de décimos de ampere é
  20/10/5.
- Errar devolve **BAIXO DEMAIS!** ou **ALTO DEMAIS!** e uma
  nova chance no mesmo circuito. Na **terceira errada**, o
  cofre fecha, a resposta é mostrada e custa uma vida.
- **Pontos:** acerto vale 120 menos o erro, menos 25 por
  tentativa extra (mínimo 40).
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas.

## Adaptações declaradas

- Do original vêm os três valores (volts, amps e ohms), a
  incógnita indicada e o cálculo pela lei de Ohm nas três
  formas. A forma de jogo — palpite ajustável de 10 a 3000 em
  vez de valores digitados, corrente pedida em décimos de
  ampere, três chances com dica baixo/alto, tolerância por
  nível e por grandeza, gráfico de barras V/I/R, fonte,
  moeda, bandeira, níveis, vidas, pontos e bônus — é
  acréscimo do padrão da frente para partida solo curta.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/ohms-law.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `ohms-law.wav` / `ohms-law.cas` | `ohms-law-basic.wav` / `ohms-law-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `ohms-law-mono.wav` / `ohms-law-mono.cas` | `ohms-law-mono-basic.wav` / `ohms-law-mono-basic.cas` |
| SG6 em blocos | `ohms-law-sg6.wav` / `ohms-law-sg6.cas` | `ohms-law-sg6-basic.wav` / `ohms-law-sg6-basic.cas` |

Na CG6, céu azul, fonte amarela de telhado vermelho, barras
verdes e vermelha com topo amarelo, bandeira e textos
vermelhos e amarelos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só bandeira, moeda e barras alteradas
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `ohms-law` | `$3351` |
| `ohms-law-basic` | `$352F` |
| `ohms-law-mono` | `$3375` |
| `ohms-law-mono-basic` | `$3553` |
| `ohms-law-sg6` | `$342D` |
| `ohms-law-sg6-basic` | `$360B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  V/I/R e o tipo pedido, confere V = I × R e a fórmula da
  resposta, erra baixo e alto de propósito, acerta na
  terceira, fecha a cota de 6 pelo teclado e uma rodada pelo
  joystick 1, além de limite do palpite, pausa, cota 10,
  níveis e derrota pelo cofre:
  - CG6: **110/110**;
  - RG6: **111/111** (checagem extra preto sobre branco);
  - SG6: **110/110**.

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

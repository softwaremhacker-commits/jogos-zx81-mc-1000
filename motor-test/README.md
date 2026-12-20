# Motor Test — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 282 da frente ZX 81 - MC 1000. Bancada de testes
elétricos: cada motor tem uma faixa alvo de rotação, e você
regula tensão e campo para manter o RPM na faixa sem
queimar o motor com corrente alta demais.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Farmer and the
Sea”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Motor Test**, de **Thomas Ballantyne**;
- type-in **ZX81** de educação (8K) na revista
  ***ZX Computing***, edição de **fevereiro/março de 1983**,
  páginas **74–77**;
- a descrição da edição diz que o programa, escrito para
  ensinar princípios básicos de eletricidade, é um programa
  educativo de 8K para o ZX81.

Anti-duplicado: slug `motor-test`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Candidato
descartado: Knight Flight, da mesma revista (abril/maio de
1983, pp. 13–16), porque o corpo da edição prova que foi
escrito para o ZX Spectrum 16K — só o vizinho Alien
Descender é ZX81, e esse já foi convertido. A pasta
reservada `the-farmer-and-the-sea/` foi renomeada para
`motor-test/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 motores), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada motor pede um **RPM alvo** (36 a 84, na escala da
  tela), com uma **faixa verde** em volta dele: largura
  18/14/10 conforme o nível. A barra amarela é o RPM atual.
- **O/P** ajusta a **tensão** de 0 a 12 V, de 0,5 em 0,5 V:
  mais tensão, mais rotação — e mais corrente.
- **A/Z** ajusta o **campo** de 0 a 4: mais campo segura a
  rotação, mas derruba a corrente; é o ajuste fino para
  motor forte sem esquentar.
- **M** (ou fogo) liga/desliga a **chave**: desligado, o
  motor gira livre até parar, a corrente zera e ele esfria —
  mas o progresso não anda.
- Os **pesos da carga** no eixo mudam sozinhos de tempos em
  tempos (“CARGA MUDOU!”): carga maior derruba o RPM e sobe
  a corrente, pedindo mais tensão ou menos campo.
- Manter o RPM **dentro da faixa** enche a barra de
  progresso no chão (60/80/100 conforme o nível) e vale
  1 ponto por quadro; fora da faixa, o progresso vaza.
  Encher aprova o motor (+100 pontos).
- **Corrente acima do limite** (6,0/5,2/4,5 A conforme o
  nível) enche a barra de calor; calor cheio **queima o
  motor** e custa uma vida. O relógio do teste
  (60/50/40 s) também custa vida se estourar.
- **Cota:** 6 motores (padrão) ou 10. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, motores/cota e vidas; as linhas de
  informação mostram motor e alvo (`MOTOR 1 ALVO 56`) e
  tensão, corrente e RPM (`V8.0 A3.6 RPM54`).

## Adaptações declaradas

- O programa educativo original virou **jogo de bancada**:
  faixa alvo de RPM, tensão/campo reguláveis, carga que
  muda sozinha, corrente com limite e calor, chave
  liga/desliga, progresso, relógio, níveis, vidas, pontos,
  cota e bônus são acréscimos do padrão da frente para
  partida solo curta. Do original vêm o tema — testar motor
  e princípios básicos de eletricidade (tensão, corrente,
  rotação e carga se influenciando).
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/motor-test.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `motor-test.wav` / `motor-test.cas` | `motor-test-basic.wav` / `motor-test-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `motor-test-mono.wav` / `motor-test-mono.cas` | `motor-test-mono-basic.wav` / `motor-test-mono-basic.cas` |
| SG6 em blocos | `motor-test-sg6.wav` / `motor-test-sg6.cas` | `motor-test-sg6-basic.wav` / `motor-test-sg6-basic.cas` |

Na CG6, bancada azul, motor e pesos vermelhos, ventilador,
barras e textos amarelos, faixa alvo, calor e progresso
verdes. Na RG6, desenhos pretos sobre fundo branco. Na SG6,
os mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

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
| `motor-test` | `$35AF` |
| `motor-test-basic` | `$378D` |
| `motor-test-mono` | `$3543` |
| `motor-test-mono-basic` | `$3721` |
| `motor-test-sg6` | `$3556` |
| `motor-test-sg6-basic` | `$3734` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  alvo, carga, campo, tensão, RPM e calor, regula tensão e
  campo para segurar o RPM na faixa, desliga para esfriar
  quando esquenta e fecha a cota de 6 motores pelo teclado
  e um motor pelo joystick 1, além de chave liga/desliga,
  campo sobe/desce, queima por corrente alta, pausa, cota
  10 e derrota por queimas:
  - CG6: **86/86**;
  - RG6: **87/87** (checagem extra preto sobre branco);
  - SG6: **86/86**.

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
- Nada foi publicado no GitHub e nada foi tocado em catálogo,
  `repo/` ou anexos — só esta pasta, completa com 40 itens.

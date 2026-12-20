# Space Pirate Attack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 284 da frente ZX 81 - MC 1000. Voltando da
mineração no cinturão de asteroides, sua nave é atacada por
uma frota de piratas espaciais: eles vêm um de cada vez, o
radar mostra o número da fileira de cada um e o canhão só
acerta se a tecla do número sair a tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Boar”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um type-in ZX81
confirmado ainda não convertido:

- **Space Pirate Attack**, de **Sheldon Maloff**, type-in
  **ZX81** na seção **Just for Fun**;
- revista ***SYNC***, volume 3, número 1, edição de
  **janeiro/fevereiro de 1983**, páginas **16–19**;
- o corpo da edição confere a mecânica: são 20 piratas, um
  de cada vez, numa grade de dois-pontos; o radar mostra um
  número de 0 a 9 no campo e o jogador atira apertando a
  tecla do mesmo número, num tempo curto e sorteado; tecla
  errada ou demora deixa o pirata escapar; no fim, ponto
  final marca onde cada pirata caiu, sinal de mais marca o
  que escapou e o número fica onde não houve tiro.

Anti-duplicado: slug `space-pirate-attack`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. O título
parecido já convertido é Pirate Dogfight, outro jogo (Usborne).
A pasta reservada `the-fox-and-the-boar/` foi renomeada para
`space-pirate-attack/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública do corpo da
edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 frotas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- Cada **frota** tem **20 piratas**, um de cada vez, na grade
  10×10 de dois-pontos. O número desenhado no pirata é a
  **fileira** dele, de 0 a 9.
- No **teclado**, aperte a **tecla do número** do pirata para
  atirar na fileira dele, como no original. No **joystick 1**,
  cima/baixo move a mira de fileira à esquerda do campo e o
  **fogo** atira.
- A janela de tiro é curta e sorteada a cada pirata, menor
  no nível difícil e apertando um pouco conforme a frota
  avança. **Acerto** vira ponto final no campo e vale 50
  pontos mais o tempo que restava da janela. **Tecla errada**
  vira sinal de mais: o pirata escapou. **Sem tiro** até a
  janela fechar, o número fica no campo.
- **Meta da frota:** abater pelo menos **10** (fácil), **12**
  (normal) ou **14** (difícil) dos 20 piratas. Vencer a frota
  vale 300 pontos mais 50 por acerto acima da meta; perder a
  frota custa uma vida.
- **Cota:** 2 frotas vencidas (padrão) ou 3. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, frotas/cota e vidas; as linhas de
  informação mostram frota e pirata atual (`FROTA1 PIR 4`) e
  acertos/meta e escapados (`ACERT 5/12 ESC1`), e a mensagem
  anuncia cada desfecho (`ABATEU! +110`, `ESCAPOU! ERA 7`,
  `SEM TIRO! ERA 3`).

## Adaptações declaradas

- A partida única de 20 piratas do original virou **frotas de
  20** com meta de acertos por nível, cota de 2/3 frotas,
  níveis, vidas, pontos por rapidez e bônus — acréscimos do
  padrão da frente para partida solo curta. Do original vêm
  os 20 piratas um de cada vez, o número de 0 a 9 como
  fileira, a tecla do número para atirar, o tempo curto e
  sorteado e as marcas finais de ponto, sinal de mais e
  número.
- No joystick 1, sem teclas de número, a mira de fileira com
  cima/baixo e fogo substitui a tecla do número.
- Na SG6, o dígito do pirata é desenhado em blocos 4×3
  próprio, pois o dígito mini 3×3 do conjunto vira bloco
  cheio em 2/5/6/8/9; a linha de acertos/meta só aparece nas
  versões CG6/RG6.
- Controles do MC-1000 (teclas 0–9, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/space-pirate-attack.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de
cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-pirate-attack.wav` / `space-pirate-attack.cas` | `space-pirate-attack-basic.wav` / `space-pirate-attack-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `space-pirate-attack-mono.wav` / `space-pirate-attack-mono.cas` | `space-pirate-attack-mono-basic.wav` / `space-pirate-attack-mono-basic.cas` |
| SG6 em blocos | `space-pirate-attack-sg6.wav` / `space-pirate-attack-sg6.cas` | `space-pirate-attack-sg6-basic.wav` / `space-pirate-attack-sg6-basic.cas` |

Na CG6, espaço azul, grade e textos amarelos, pirata vermelho
com o dígito amarelo, escapado em sinal de mais vermelho e
abatido em ponto verde. Na RG6, desenhos pretos sobre fundo
branco, com o dígito do pirata em branco sobre a célula
preta. Na SG6, os mesmos elementos em blocos sobre fundo
preto, pirata amarelo com dígito preto e o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas do campo
  10×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `space-pirate-attack` | `$2F22` |
| `space-pirate-attack-basic` | `$3100` |
| `space-pirate-attack-mono` | `$2F45` |
| `space-pirate-attack-mono-basic` | `$3123` |
| `space-pirate-attack-sg6` | `$2F55` |
| `space-pirate-attack-sg6-basic` | `$3133` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a
  fileira do pirata e atira no dígito certo — fecha a cota de
  2 frotas pelo teclado (com um tiro errado e um sem tiro na
  primeira frota) e uma frota pelo joystick 1 mirando a
  fileira, além de pausa, cota 3 e derrota por três frotas
  perdidas:
  - CG6: **95/95**;
  - RG6: **96/96** (checagem extra preto sobre branco);
  - SG6: **95/95**.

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

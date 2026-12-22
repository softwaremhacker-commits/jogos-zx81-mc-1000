# Dot-Dash-Dot — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 338 da frente ZX 81 - MC 1000. Estação de
radioamador em código Morse: receba o símbolo e diga a
letra, depois transmita o código da letra pedida, até
fechar a mensagem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Goat and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Dot-Dash-Dot**, type-in **ZX81 16K** de **John
  Knight**, de Cheshire;
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1982**, página **38**;
- o sumário anuncia “Dot-Dash-Dot — Morse code made
  easy with the help of your 16K ZX81”; o corpo da
  edição, sob o título “Dot-dot-dot, dash-dash-dash”,
  confirma o programa de 16K ZX81 para a proficiência
  em Morse exigida na licença de radioamador classe A
  britânica, com menu: **1 — inglês para Morse** (a
  mensagem digitada é reimpressa em Morse) e **2 —
  Morse para inglês** (o programa gera um símbolo ao
  acaso e dá **três palpites** por letra, em séries de
  10 letras, com placar).

Anti-duplicado: slug `dot-dash-dot`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. O
**Morse Trainer** já convertido é outro programa
(listagem do livro de Tim Hartnell, 1983) e o **Morse
Code** é outro type-in (Sinclair Programs, 1982);
esta fonte é distinta das duas. Candidatos descartados:
Stopwatch e Tourist Trap são ZX80 no corpo das
edições, e Currency Converter e Magical Mischief foram
reivindicados por outros conversores da mesma
sequência 338. A pasta reservada `cogitado-goat-dog/`
foi renomeada para `dot-dash-dot/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (2 ou 3 mensagens),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada **mensagem tem 4 letras**, alternando os dois
  modos do original: **RECEBE, TRANSMITE, RECEBE,
  TRANSMITE**.
- **RECEBE** (Morse → inglês): o símbolo aparece na
  tela e na linha de informação (ex.: `.-.. LETRA? A
  X2`). No teclado, **digite a letra**; no joystick 1,
  **cima/baixo** gira a letra candidata e o **fogo**
  confirma.
- **TRANSMITE** (inglês → Morse): a letra pedida
  aparece (ex.: `LETRA E . X3`). **O** tecla ponto,
  **P** tecla traço, **A** apaga o último símbolo e
  **M** confirma. No joystick 1: esquerda ponto,
  direita traço, cima apaga, fogo confirma. Confirmar
  código vazio não custa tentativa.
- **3 tentativas por letra**, como no original. Errar
  as três, ou deixar o tempo da letra acabar, custa
  uma das 3 vidas e a mensagem recomeça.
- **Nível (A):** fácil sorteia só letras comuns
  (E T A O I N S H R D L U) com **35 s** por letra;
  normal usa o alfabeto sem Q com **28 s**; difícil
  usa o alfabeto sem Q com **20 s** e **estática**
  apagando o código por 1 s a cada 7 s.
- A letra **Q nunca é alvo** e é inerte no teclado,
  pois é o “baixo” do joystick 1.
- Letra certa vale 40 mais 10 por tentativa restante
  mais o tempo restante; mensagem completa vale 200.
  **Cota:** 2 mensagens (padrão) ou 3. Na metade da
  cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título.
- O placar mostra pontos, mensagens/cota e vidas; as
  linhas de informação mostram modo, letra e tempo
  (`RECEBE 1/4 T34`) e o código com as tentativas.

## Adaptações declaradas

- Os dois modos do menu original viraram fases
  alternadas de uma mensagem de 4 letras, em vez de
  séries separadas de 10 letras e da mensagem livre
  digitada; a cota de 2/3 mensagens, os níveis, o
  tempo por letra, a estática do difícil, as vidas,
  os pontos e o bônus são acréscimos do padrão da
  frente para partida solo curta. Do original vêm os
  dois sentidos de tradução, o símbolo sorteado, as
  3 tentativas por letra e o placar.
- A letra Q fica fora do sorteio por ser o “baixo” do
  joystick 1 e inerte no teclado.
- Controles do MC-1000 (letra digitada, O/P/A/M ou
  joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/dot-dash-dot.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `dot-dash-dot.wav` / `dot-dash-dot.cas` | `dot-dash-dot-basic.wav` / `dot-dash-dot-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `dot-dash-dot-mono.wav` / `dot-dash-dot-mono.cas` | `dot-dash-dot-mono-basic.wav` / `dot-dash-dot-mono-basic.cas` |
| SG6 em blocos | `dot-dash-dot-sg6.wav` / `dot-dash-dot-sg6.cas` | `dot-dash-dot-sg6-basic.wav` / `dot-dash-dot-sg6-basic.cas` |

Na CG6, céu azul, torre e casa da estação vermelhas,
lâmpada de sinal, código, ondas e textos amarelos,
chão verde. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `dot-dash-dot` | `$3476` |
| `dot-dash-dot-basic` | `$3654` |
| `dot-dash-dot-mono` | `$3413` |
| `dot-dash-dot-mono-basic` | `$35F1` |
| `dot-dash-dot-sg6` | `$3425` |
| `dot-dash-dot-sg6-basic` | `$3603` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê modo e letra-alvo, digita a letra no RECEBE e
  tecla ponto/traço no TRANSMITE — fecha a cota de 2
  mensagens pelo teclado e uma mensagem pelo joystick
  1, além de palpite errado, Q inerte, apagar símbolo,
  confirmar vazio, pausa, cota 3, estática do difícil
  e derrota por tentativas esgotadas:
  - CG6: **90/90**;
  - RG6: **91/91** (checagem extra preto sobre branco);
  - SG6: **90/90**.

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

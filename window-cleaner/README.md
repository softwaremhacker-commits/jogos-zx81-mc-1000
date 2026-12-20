# Window Cleaner — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Sick Kite"**
(fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula —, por isso
ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Window Cleaner**, de **Niel Fleming Smith**;
- type-in para **ZX81** em *Sinclair User*, **setembro de
  1982**, **p. 28** (índice de type-ins The Type Fantastic
  conferido: seção ZX80/81, computador 81, gênero jogo,
  BASIC; na mesma edição, Helicopter Landing consta como
  ZX80 e não foi usado).

O slug `window-cleaner` estava livre no catálogo, no `repo/`
e em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen e a fonte revista + edição +
página). A pasta reservada `the-sick-kite/` foi renomeada
para `window-cleaner/` só depois de confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título, com as adaptações
declaradas abaixo.

## Como jogar

Você é o **limpador** no andaime diante da **fachada** de um
prédio com **16×8 janelas**. Ande pela fachada até a janela
**suja** (vidro vermelho) e esfregue para limpá-la.

- Janela limpa vale **+50 pontos**; de vez em quando surge
  uma janela **dourada**, que vale **+150**.
- Começa com **8 janelas sujas**; cada limpeza e o tempo
  trazem **sujeira nova**. Com **22 janelas sujas** a
  fachada vence e você perde uma das **3 vidas**.
- O **pombo** cruza a fachada sujando vidros pelo caminho:
  se ele alcança o limpador, o **susto** custa uma vida.
- **Cota: 12 ou 24 janelas** (tecla **B** no título).
  Cumprir a cota dá bônus de 300 pontos, 100 por vida
  restante e 2 por segundo restante.
- Relógio por rodada conforme o nível: **90/60/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Tempo
  esgotado custa uma vida e as janelas já limpas ficam. Na
  **metade da cota** o relógio drena o dobro e o pombo e a
  sujeira aceleram ("METADE TEMPO X2"). **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a fachada de 16×8 janelas, o
limpador que anda nas quatro direções e esfrega a janela
sob ele, as 8 sujas iniciais com sujeira nova a cada
limpeza e com o tempo, o limite de 22 sujas, o pombo que
suja e assusta, os pontos, o relógio com 3 vidas, a
aceleração na metade da cota e a cota são acréscimos do
molde sobre o título do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** move na horizontal, **A/Z** sobe e
  desce na fachada e **M** limpa a janela. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** as **quatro direções** movem na fachada e
  o botão de fogo limpa a janela.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/window-cleaner.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `window-cleaner.wav` / `window-cleaner.cas` | `window-cleaner-basic.wav` / `window-cleaner-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `window-cleaner-mono.wav` / `window-cleaner-mono.cas` | `window-cleaner-mono-basic.wav` / `window-cleaner-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `window-cleaner-sg6.wav` / `window-cleaner-sg6.cas` | `window-cleaner-sg6-basic.wav` / `window-cleaner-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `window-cleaner` (CG6 gaming) | `$30CF` |
| `window-cleaner-basic` (CG6 BASIC) | `$32AD` |
| `window-cleaner-mono` (RG6 gaming) | `$30ED` |
| `window-cleaner-mono-basic` (RG6 BASIC) | `$32CB` |
| `window-cleaner-sg6` (SG6 gaming) | `$3179` |
| `window-cleaner-sg6-basic` (SG6 BASIC) | `$3357` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro). Na SG6, como cada bloco 2×3 tem uma
cor só, a janela limpa é a moldura verde vazada, a suja é
o bloco vermelho e a dourada é amarela.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **89/89**
- RG6: **90/90** (checagem extra de preto sobre branco)
- SG6: **89/89**

O smoke cobre título, A nível, B cota (12 e 24), H ajuda, Q
inerte no teclado, mover o limpador com O/P/A/Z sem sair da
fachada, esfregar janela já limpa, janelas sujas e pombo na
grade, tempo por nível, piloto automático andando até a
janela suja mais perto e limpando (desviando do pombo) até
cumprir a cota, metade da cota, cena surgindo, bônus,
relógio esgotando até perder as vidas no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q descendo na fachada).

O smoke **não** prova carregamento de fita, cores exatas,
ritmo nem leitura real no MAME4droid ou em hardware.
Ressalvas do modo SG6: no MC-1000 o SG6 é global (tela
inteira em blocos, sem mistura célula a célula de texto e
blocos), sem teste em hardware, e o EMU1000 não renderiza
SG6. As fitas usam `-Cz--fast` (carregamento rápido em
emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/window-cleaner.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

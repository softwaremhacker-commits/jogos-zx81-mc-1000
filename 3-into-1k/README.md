# 3 into 1K — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The
Widow and the Sheep"** (fábula de Esopo). Nas buscas
não foi confirmada nenhuma edição ZX81/TS1000 desse
título — só a fábula —, por isso ele foi substituído,
conforme a regra da frente, por um type-in ZX81
confirmado ainda não convertido.

- **3 into 1K**, de **M. J. Davies**;
- type-in para **ZX81 1K** em *Sinclair Programs*,
  **outubro de 1984**, seção ZX-81 (conferido no corpo
  da edição: três jogos cabendo em 1K — *Guess the
  Number*, de 1 a 200 com dica de maior/menor;
  *Reaction Tester*, esperando a tela clarear para
  apertar a tecla; e *Mini-Hurkle*, com a direção
  N/S/E/W do hurkle escondido numa grade 5×5).
  Candidatos descartados na conferência: o "Weather
  Forecast" do sumário é o *Weather Predictor* do
  corpo, já convertido; *Duck Pond* e *Duck Shoot*
  já estão convertidos; *Card Gambit* e *Carol*, da
  edição de dezembro de 1983, são de Spectrum no
  corpo. *Banner*, da mesma edição de outubro de
  1984, é outro programa (p. 22), já convertido.

O slug `3-into-1k` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/`
(conferido antes de fixar, com e sem hífen, e a fonte
revista + edição + página). A pasta reservada
`the-widow-and-the-sheep/` foi renomeada para
`3-into-1k/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir da descrição pública da
revista, com as adaptações declaradas abaixo.

## Como jogar

Os três jogos do original viram **rodadas em rodízio**:
Hurkle, Número, Reação, Hurkle, Número, Reação...

- **Mini-Hurkle:** o hurkle está escondido numa
  clareira **16×9**. Ande com **O/P/A/Z** e aperte
  **M** para sondar a casa: errando, a dica diz a
  direção dele (**N/S/E/O**, combinadas) e a casa fica
  marcada com um X. Sondas conforme o nível:
  **12/9/6**.
- **Adivinhe o Número:** ajuste o chute com **O/P**
  (±1) e **A/Z** (±10) e confirme com **M**. A dica é
  **MAIOR** ou **MENOR** e a barra mostra a faixa
  ainda possível. Faixa conforme o nível: **1–50 /
  1–100 / 1–200** (o original vai a 200), chutes
  **10/8/6**.
- **Teste de Reação:** espere a **lâmpada acender** e
  aperte **M** dentro da janela. Apertar **cedo**
  custa vida, como demorar demais. Janela conforme o
  nível, mais curta no difícil.
- Vencer a rodada vale **100 pontos** mais bônus pelas
  tentativas restantes (na reação, pela rapidez).
  Perder a rodada — sem sondas/chutes, cedo/tarde na
  reação ou tempo esgotado — custa uma das **3
  vidas**.
- **Cota: 6 ou 9 vitórias** (tecla **B** no título).
  Cumprir a cota dá bônus de 300 pontos, 100 por vida
  restante e 2 por segundo restante.
- Relógio por rodada conforme o nível: **60/45/30
  segundos** (fácil / normal / difícil, tecla **A** no
  título). Na **metade da cota**
  fica mais duro: menos sondas/chutes e janela de
  reação menor ("METADE MAIS DURO"). **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título.

Adaptações declaradas: o rodízio dos três jogos numa
arena 16×9, sondas e chutes limitados, faixa do
número conforme o nível, ajuste ±1/±10, lâmpada com
janela de reação e erro por apertar cedo, relógio por
rodada com 3 vidas, metade da cota mais duro e a cota
são acréscimos do molde sobre a descrição do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P/A/Z** anda/ajusta e **M** sonda,
  chuta ou aperta na reação. A tecla **Q** é inerte
  no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** as **quatro direções** andam/ajustam
  e o botão de fogo sonda, chuta ou aperta.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/3-into-1k.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de
jogo (TLOAD) e a fita reserva em BASIC (`LOAD` +
`RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `3-into-1k.wav` / `3-into-1k.cas` | `3-into-1k-basic.wav` / `3-into-1k-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `3-into-1k-mono.wav` / `3-into-1k-mono.cas` | `3-into-1k-mono-basic.wav` / `3-into-1k-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `3-into-1k-sg6.wav` / `3-into-1k-sg6.cas` | `3-into-1k-sg6-basic.wav` / `3-into-1k-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o
`.map` na pasta. Compilação com o z88dk `+mc1000`
local do projeto Freeway, `-Cz--audio -Cz--fast`, pelo
`./build.sh`, que confere **BSS_END < $4000** nos seis
builds:

| Build | BSS_END |
| --- | --- |
| `3-into-1k` (CG6 gaming) | `$32F6` |
| `3-into-1k-basic` (CG6 BASIC) | `$34D4` |
| `3-into-1k-mono` (RG6 gaming) | `$331F` |
| `3-into-1k-mono-basic` (RG6 BASIC) | `$34FD` |
| `3-into-1k-sg6` (SG6 gaming) | `$3391` |
| `3-into-1k-sg6-basic` (SG6 BASIC) | `$356F` |

Modo de jogo do MC-1000, IRQ própria, matriz de
teclado direta via AY-3-8910 com o registrador 7
reescrito a cada varredura e desenho incremental (sem
redesenhar a tela inteira a cada quadro). Na CG6 o
fundo é azul, os textos e o caçador amarelos, a grama
e o hurkle verdes, as sondas erradas e a lâmpada
apagada vermelhas e a lâmpada acesa amarela. Na SG6,
como cada bloco 2×3 tem uma cor só, a clareira vira
blocos coloridos e o placar é desenhado em blocos.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas
três versões, tudo verde:

- CG6: **93/93**
- RG6: **94/94** (checagem extra de preto sobre
  branco)
- SG6: **93/93**

O smoke cobre título, A nível, B cota (6 e 9), H
ajuda, Q inerte no teclado, andar com O/P/A/Z, sonda
com M gastando tentativa e marcando a casa, tempo por
nível, piloto automático que vence os três minijogos
do rodízio (anda até o hurkle e sonda, ajusta o chute
até o número e aperta na lâmpada) até cumprir a cota,
metade da cota, cena surgindo, bônus, parado perdendo
as vidas no difícil, pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo"
via Q descendo o caçador).

O smoke **não** prova carregamento de fita, cores
exatas, ritmo nem leitura real no MAME4droid ou em
hardware. Ressalvas do modo SG6: no MC-1000 o SG6 é
global (tela inteira em blocos, sem mistura célula a
célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast`
(carregamento rápido em emulador); para hardware real
pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/3-into-1k.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`,
`.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos — o fechamento é do
coordenador.

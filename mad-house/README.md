# Mad House — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Satyr and
the Traveler"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido.
Também foram descartados candidatos do sumário de *Sinclair
Programs* de dezembro de 1983 cujo corpo da edição provou
ser de Spectrum, não de ZX81 (Card Gambit, p. 72, para o
Spectrum 48K, e Carol, p. 82, para Spectrum 16K/48K).

- **Mad House**;
- type-in para **ZX81** em *Creepy Computer Games*
  (**Usborne, 1983**; página não localizada nas fontes
  consultadas — o livro traz versões para ZX81, BBC Micro,
  Oric, TRS-80, Apple e Dragon 32). A descrição pública diz,
  em substância, que você está preso numa casa estranha onde
  tudo se move, até as paredes, que se as três portas se
  alinharem dá para fugir, que o console comanda a direção
  da porta de cima (teclas X/C) e da de baixo (N/M), que a
  do meio se move sozinha e que os passos fantasma se
  aproximam pelo contador: é fugir antes que cheguem.

O slug `mad-house` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar,
com e sem hífen e a fonte livro + ano; só havia
`mad-martha`, outro jogo). A pasta reservada
`the-satyr-and-the-traveler/` foi renomeada para
`mad-house/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você está preso na **casa maluca**: três **muros** com uma
**porta deslizante** em cada um. Alinhe as **três portas**
na mesma coluna para fugir, antes que os **passos
fantasma** cheguem (o fantasma avança na fileira de baixo
conforme o relógio anda).

- **A/Z** escolhe a porta de cima ou a de baixo (a escolhida
  ganha moldura azul); **O/P** manda a direção dela e **M**
  para a porta escolhida. A porta do **meio anda sozinha**,
  quica nas bordas e pausa de vez em quando.
- A fuga só conta com as três portas alinhadas e **pelo
  menos uma porta parada por você** naquela casa.
- Fuga vale **250 pontos + 2 por segundo** restante.
- **Cota: 4 ou 8 fugas** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por
  segundo restante.
- Relógio dos passos conforme o nível: **90/60/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Passos
  chegando custam uma das **3 vidas** e a casa recomeça. As
  portas ficam **mais rápidas a cada fuga** e, na **metade
  da cota**, os passos drenam o dobro ("METADE" no evento).
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a grade 16×9 com muros nas fileiras
1, 4 e 7, a escolha da porta por A/Z, o freio com M (no
original X/C e N/M só mudam a direção, sem parar a porta),
a exigência de uma porta parada pelo jogador para a fuga
contar, os pontos por fuga, o relógio com 3 vidas, as
portas mais rápidas a cada fuga, a drenagem dobrada na
metade da cota, o fantasma desenhado e a cota são
acréscimos do molde sobre a descrição pública (três portas
que se movem, duas comandadas em direção, a do meio
sozinha, alinhar para fugir antes dos passos).

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **A/Z** escolhe a porta de cima ou de baixo,
  **O/P** manda a direção dela e **M** para a porta
  escolhida. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** escolhe a porta,
  **esquerda/direita** manda a direção e o botão de fogo
  para a porta escolhida.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/mad-house.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `mad-house.wav` / `mad-house.cas` | `mad-house-basic.wav` / `mad-house-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `mad-house-mono.wav` / `mad-house-mono.cas` | `mad-house-mono-basic.wav` / `mad-house-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `mad-house-sg6.wav` / `mad-house-sg6.cas` | `mad-house-sg6-basic.wav` / `mad-house-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `mad-house` (CG6 gaming) | `$2D1D` |
| `mad-house-basic` (CG6 BASIC) | `$2EFB` |
| `mad-house-mono` (RG6 gaming) | `$2D3F` |
| `mad-house-mono-basic` (RG6 BASIC) | `$2F1D` |
| `mad-house-sg6` (SG6 gaming) | `$2D64` |
| `mad-house-sg6-basic` (SG6 BASIC) | `$2F42` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **87/87**
- RG6: **88/88** (checagem extra de preto sobre branco)
- SG6: **87/87**

O smoke cobre título, A nível, B cota (4 e 8), H ajuda, Q
inerte no teclado, escolher a porta com A/Z, mandar a
direção com O/P, parar a porta com M e ela ficar parada,
muros e portas marcados na grade, tempo por nível, piloto
automático parando as portas de cima e de baixo na coluna 7
e esperando a do meio até cumprir a cota, metade da cota,
cena da casa surgindo, bônus, passos chegando até perder
as vidas no difícil (sem parar porta nenhuma não há fuga),
pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q escolhendo a porta
de baixo).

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
`src/mad-house.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

# Starship Takeoff — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Kid and the
Wolf"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Starship Takeoff**, programa de **Richard Nash**;
- type-in para **ZX81/TS1000** em *Computer Spacegames*, de
  Daniel Isaaman e Jenny Tyler (Usborne, **1982**), **p. 4**
  (o livro traz as listagens para o ZX81, com linhas de
  conversão para Spectrum, BBC, VIC-20, TRS-80, PET e Apple;
  o índice confirma título e página e os créditos, o autor
  do programa).

O slug `starship-takeoff` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido antes
de fixar, com e sem hífen, variantes de grafia como
`starship-take-off` e a fonte livro + ano + página;
*Starship Trojan*, já convertido, é outro jogo, de outra
fonte). A pasta reservada `the-kid-and-the-wolf/` foi
renomeada para `starship-takeoff/` só depois de confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

Você caiu num planeta estranho e precisa fugir na nave alien
capturada. O computador mostra a **gravidade** do planeta; o
**peso** da nave é oculto. Acerte a **força exata** de
decolagem em **dez tentativas**: força **fraca** não levanta a
nave, força **forte** aciona a trava de segurança, e quem
continua no planeta quando as tentativas acabam é
**capturado pelos aliens** e perde uma das 3 vidas.

- A força começa em dez vezes a gravidade. Cada erro mostra a
  dica de limite (**FRACO >** ou **FORTE <**) e o alien avança
  um passo em direção à nave.
- Decolagem vale **100 pontos** mais **20 por tentativa que
  sobrar** e repõe **5 de tempo**; a cada três planetas o
  planeta é **dourado** e vale **+50** extras.
- **Cota: 4 ou 6 decolagens** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e
  2 por unidade de tempo restante.
- Na **metade da cota** as tentativas caem de 10 para 8 e o
  alien começa mais perto.
- **A** no título muda o nível (fácil / normal / difícil —
  faixas de gravidade e peso e tempo por vida de 120 / 90 /
  60); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: peso oculto sorteado por nível, força
inicial, ajuste de 10 em 10 e de 1 em 1 ou dígitos digitados,
dicas de limite, alien que avança a cada erro, decolagem
animada, pontos por tentativas restantes, planeta dourado,
tentativas reduzidas na metade da cota, relógio por vida e
cota são acréscimos do molde sobre a descrição pública
(gravidade mostrada, força exata em dez tentativas, fraco não
sobe, forte trava e captura de quem fica).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** ajusta a força de 10 em 10, **A/Z** de
  1 em 1, **dígitos** digitam a força e **M** confirma o
  chute. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **esquerda/direita** ajusta a força de 10
  em 10, **cima/baixo** de 1 em 1 e o botão de fogo confirma
  o chute.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/starship-takeoff.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds
e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `starship-takeoff.wav` / `starship-takeoff.cas` | `starship-takeoff-basic.wav` / `starship-takeoff-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `starship-takeoff-mono.wav` / `starship-takeoff-mono.cas` | `starship-takeoff-mono-basic.wav` / `starship-takeoff-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `starship-takeoff-sg6.wav` / `starship-takeoff-sg6.cas` | `starship-takeoff-sg6-basic.wav` / `starship-takeoff-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `starship-takeoff` (CG6 gaming) | `$32FB` |
| `starship-takeoff-basic` (CG6 BASIC) | `$34D9` |
| `starship-takeoff-mono` (RG6 gaming) | `$331C` |
| `starship-takeoff-mono-basic` (RG6 BASIC) | `$34FA` |
| `starship-takeoff-sg6` (SG6 gaming) | `$33FA` |
| `starship-takeoff-sg6-basic` (SG6 BASIC) | `$35D8` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta
via AY-3-8910 com o registrador 7 reescrito a cada varredura e
desenho incremental (sem redesenhar a tela inteira a cada
quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **93/93**
- RG6: **94/94** (checagem extra de preto sobre branco)
- SG6: **93/93**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, ajuste de força com O/P e A/Z, dígitos
digitados, chutes fraco e forte com o alien avançando, piloto
automático digitando a força exata e decolando até cumprir a
cota, metade da cota, planeta dourado, bônus, captura sem
tentativas e derrota no difícil, pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/starship-takeoff.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

# Wall of Fungus — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Thief and
the Dog"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —,
por isso ele foi substituído, conforme a regra da frente,
por um type-in ZX81 confirmado ainda não convertido.

- **Wall of Fungus**, de **Robert Street**;
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **dezembro de 1984**, seção **Sprogs** (página não
  localizada no exemplar digitalizado; o corpo da edição
  foi conferido: "Written for the 16K ZX-81 by Robert
  Street of Belper, Derbyshire", com a descrição do mini
  avião que sobe e desce destruindo a parede de fungo que
  cresce com o míssil anti-fungo, protegendo o mundo dos
  insetos).

O slug `wall-of-fungus` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido
antes de fixar, com e sem hífen e a fonte revista +
edição). A pasta reservada `the-thief-and-the-dog/` foi
renomeada para `wall-of-fungus/` só depois de confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Você pilota o **mini avião** à esquerda da tela diante da
**parede de fungo** que cresce à direita. Suba e desça
para alinhar com uma fileira e dispare o **míssil
anti-fungo** para destruir a frente da parede naquela
fileira.

- Fungo destruído vale **+25 pontos**; a **frente grossa**
  (fileira com espessura 6 ou mais, em vermelho) vale
  **+75**.
- A parede **cresce sozinha**, fileira a fileira: se ela
  **alcança o avião**, você perde uma das **3 vidas**.
- De vez em quando um **esporo** voa da parede para a
  esquerda: se ele **atinge o avião**, custa uma vida —
  desvie subindo ou descendo.
- **Cota: 20 ou 40 fungos** (tecla **B** no título).
  Cumprir a cota dá bônus de 300 pontos, 100 por vida
  restante e 2 por segundo restante.
- Combustível por rodada conforme o nível: **90/60/30
  segundos** (fácil / normal / difícil, tecla **A** no
  título). Combustível zerado custa uma vida e os fungos
  já destruídos ficam. Na **metade da cota** o combustível
  drena o dobro e o crescimento acelera ("METADE FUNGO
  X2"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o avião fixo na coluna 2 subindo e
descendo, o míssil que voa e destrói a frente da fileira,
as espessuras iniciais da parede, o crescimento fileira a
fileira com limite no avião, o esporo que voa para a
esquerda, os pontos, o combustível com 3 vidas, a
aceleração na metade da cota e a cota são acréscimos do
molde sobre a descrição pública do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **A/Z** sobe e desce o avião e **M** dispara
  o míssil. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** **cima/baixo** movem o avião e o botão de
  fogo dispara o míssil.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/wall-of-fungus.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `wall-of-fungus.wav` / `wall-of-fungus.cas` | `wall-of-fungus-basic.wav` / `wall-of-fungus-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `wall-of-fungus-mono.wav` / `wall-of-fungus-mono.cas` | `wall-of-fungus-mono-basic.wav` / `wall-of-fungus-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `wall-of-fungus-sg6.wav` / `wall-of-fungus-sg6.cas` | `wall-of-fungus-sg6-basic.wav` / `wall-of-fungus-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `wall-of-fungus` (CG6 gaming) | `$2FBC` |
| `wall-of-fungus-basic` (CG6 BASIC) | `$319A` |
| `wall-of-fungus-mono` (RG6 gaming) | `$2FD6` |
| `wall-of-fungus-mono-basic` (RG6 BASIC) | `$31B4` |
| `wall-of-fungus-sg6` (SG6 gaming) | `$2F9B` |
| `wall-of-fungus-sg6-basic` (SG6 BASIC) | `$3179` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro). Na SG6, como cada bloco 2×3 tem uma
cor só, o fungo é o bloco verde com pintas, a frente grossa
e o esporo são vermelhos e o avião é amarelo.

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

O smoke cobre título, A nível, B cota (20 e 40), H ajuda, Q
inerte no teclado, subir e descer o avião com A/Z, atirar o
míssil, parede de fungo na grade, tempo por nível, piloto
automático alinhando na fileira mais grossa e atirando
(desviando do esporo) até cumprir a cota, metade da cota,
cena surgindo, bônus, combustível esgotando até perder as
vidas no difícil, pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q
descendo o avião).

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
`src/wall-of-fungus.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

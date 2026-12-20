# Space Adventure — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Two
Crabs"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —,
por isso ele foi substituído, conforme a regra da frente,
por um type-in ZX81 confirmado ainda não convertido.

- **Space Adventure**, de **David Lambert**;
- type-in para **ZX81 16K** em *ZX Computing*,
  **fevereiro/março de 1983, pp. 16–18** (o corpo da edição
  foi conferido: a descrição diz que é um programa para o
  ZX81 de 16K — não é Spectrum nem ZX80 — e que é preciso
  chegar à Terra antes que os alienígenas peguem você).

O slug `space-adventure` estava livre no catálogo, no
`repo/` e em todas as pastas `sequencia-*/` (conferido
antes de fixar, com e sem hífen e a fonte revista + edição
+ página). A pasta reservada `the-two-crabs/` foi renomeada
para `space-adventure/` só depois de confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

Você pilota a **nave** no espaço e precisa **voltar à
Terra**, na ponta direita, antes que os **alienígenas**
peguem você — como no original.

- Recolha **4 tanques de combustível** para poder pousar
  na Terra; sem os 4, a Terra recusa o pouso ("FALTA
  COMBUSTIVEL"). Tanque vale **+10 pontos**; de vez em
  quando surge um tanque **dourado**, que vale **+50**.
- Pousar vale **+100** e completa a viagem. **Cota: 3 ou
  5 viagens** (tecla **B** no título). Cumprir a cota dá
  bônus de 300 pontos, 100 por vida restante e 2 por
  segundo restante.
- O **tiro de perto** (M/fogo) derruba alienígena vizinho
  (inclusive na diagonal) e vale **+25** por alien.
- Alien que encosta na nave e o **oxigênio** que acaba
  custam uma das **3 vidas**.
- Oxigênio conforme o nível: **75/50/30 segundos** (fácil
  / normal / difícil, tecla **A** no título). Na **metade
  da cota** o oxigênio drena o dobro e os alienígenas
  aceleram ("METADE ALIENS X2"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a grade 16×8 do espaço com a Terra
na ponta direita, os 4 tanques obrigatórios para pousar
(um por vez, o sexto de cada sequência dourado), o tiro de
perto valendo +25, os valores de pontos, o oxigênio por
nível com 3 vidas, a aceleração na metade da cota e a cota
são acréscimos do molde sobre a descrição do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** move para os lados, **A** sobe,
  **Z** desce, **M** atira. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem a nave e o botão de fogo
  atira.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/space-adventure.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `space-adventure.wav` / `space-adventure.cas` | `space-adventure-basic.wav` / `space-adventure-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `space-adventure-mono.wav` / `space-adventure-mono.cas` | `space-adventure-mono-basic.wav` / `space-adventure-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `space-adventure-sg6.wav` / `space-adventure-sg6.cas` | `space-adventure-sg6-basic.wav` / `space-adventure-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `space-adventure` (CG6 gaming) | `$34C6` |
| `space-adventure-basic` (CG6 BASIC) | `$36A4` |
| `space-adventure-mono` (RG6 gaming) | `$34E8` |
| `space-adventure-mono-basic` (RG6 BASIC) | `$36C6` |
| `space-adventure-sg6` (SG6 gaming) | `$346B` |
| `space-adventure-sg6-basic` (SG6 BASIC) | `$3649` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro). Na CG6 o espaço é azul, a nave e o
tanque dourado são amarelos, a Terra e o tanque são verdes
e os alienígenas são vermelhos. Na SG6, como cada bloco 2×3
tem uma cor só, a Terra e o tanque são verdes, o dourado é
amarelo, o alien é vermelho e a nave é amarela com faixa
vermelha.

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

O smoke cobre título, A nível, B cota (3 e 5), H ajuda, Q
inerte no teclado, mover a nave com O/P/A/Z, atirar com M,
tanque e Terra na grade, oxigênio drenando, piloto
automático recolhendo os 4 tanques, pousando e cumprindo a
cota atirando nos alienígenas vizinhos, metade da cota,
cena surgindo, bônus, alien/oxigênio tirando as vidas no
difícil, pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q descendo e o fogo
atirando).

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
`src/space-adventure.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

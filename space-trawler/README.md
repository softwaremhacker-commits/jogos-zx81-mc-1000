# Space Trawler — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Vain
Jackdaw"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —,
por isso ele foi substituído, conforme a regra da frente,
por um type-in ZX81 confirmado ainda não convertido.

- **Space Trawler**, de **D. Pickering**;
- type-in para o **ZX81 sem expansão (1K)** em *Sinclair
  User*, **setembro de 1982**, **p. 33** (corpo da edição
  conferido: a descrição diz que é um dos melhores jogos de
  invasores para o ZX81 sem expansão — não é Spectrum nem
  ZX80).

O slug `space-trawler` estava livre no catálogo, no `repo/`
e em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen e a fonte revista + edição +
página). A pasta reservada `the-vain-jackdaw/` foi
renomeada para `space-trawler/` só depois de confirmar que
o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título e da descrição
pública da revista, com as adaptações declaradas abaixo.

## Como jogar

Você atravessa o **hiperespaço rolado para cima** na sua
nave pescadora: os objetos sobem da base da tela e você
pesca ("trawl") **cometas** e **asteroides**, desviando
dos **espaços pretos inversos**, os **buracos negros** —
como no original.

- **Asteroide +10**, **cometa +25**; a cada 8º objeto bom
  surge um **cometa dourado**, que vale **+50**. Desviar de
  um buraco negro (ele passa pela fileira da nave) vale
  **+5**.
- **M** ou o fogo lança a **rede de pesca**, que alcança
  3 casas abaixo da nave e pesca o que estiver na coluna;
  encostar no objeto com a nave também pesca.
- Buraco negro que alcança a nave, ou o relógio que se
  esgota, custa uma das **3 vidas** e limpa o campo (a
  pesca acumulada fica).
- **Cota: 15 ou 25 pescados** (tecla **B** no título).
  Cumprir a cota dá bônus de 300 pontos, 100 por vida
  restante e 2 por segundo restante.
- Relógio conforme o nível: **105/75/45 segundos** (fácil /
  normal / difícil, tecla **A** no título). Na **metade da
  cota** os objetos sobem mais depressa ("METADE SOBE X2").
  **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a grade 16×9 com a nave na fileira
3 e os objetos subindo da base (a rolagem para cima do
original), a rede de pesca de 3 casas, os valores de
pontos, o cometa dourado, os +5 por desviar do buraco, os
tempos por nível com 3 vidas, a aceleração na metade da
cota e a cota são acréscimos do molde sobre a descrição do
type-in.

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **O/P** move a nave, **M** lança a rede.
  **A/Z** não fazem nada (a fileira da nave é fixa). A
  tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** **esquerda/direita** move a nave, o botão
  de fogo lança a rede; **cima/baixo** não fazem nada.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/space-trawler.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `space-trawler.wav` / `space-trawler.cas` | `space-trawler-basic.wav` / `space-trawler-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `space-trawler-mono.wav` / `space-trawler-mono.cas` | `space-trawler-mono-basic.wav` / `space-trawler-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `space-trawler-sg6.wav` / `space-trawler-sg6.cas` | `space-trawler-sg6-basic.wav` / `space-trawler-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `space-trawler` (CG6 gaming) | `$33BF` |
| `space-trawler-basic` (CG6 BASIC) | `$359D` |
| `space-trawler-mono` (RG6 gaming) | `$33C7` |
| `space-trawler-mono-basic` (RG6 BASIC) | `$35A5` |
| `space-trawler-sg6` (SG6 gaming) | `$3383` |
| `space-trawler-sg6-basic` (SG6 BASIC) | `$3561` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro). Na CG6 o espaço é azul, a nave é
amarela, asteroide e cometa são verdes, o dourado é
amarelo e o buraco negro tem aro vermelho e miolo verde.
Na RG6 o buraco é preto sobre branco, como o espaço
inverso do original. Na SG6, como cada bloco 2×3 tem uma
cor só, o asteroide é o bloco verde, o buraco é vermelho
sobre verde e a nave é amarela com faixa vermelha.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **90/90**
- RG6: **91/91** (checagem extra de preto sobre branco)
- SG6: **90/90**

O smoke cobre título, A nível, B cota (15 e 25), H ajuda, Q
inerte no teclado, mover a nave com O/P, lançar a rede com
M, A/Z inertes na fileira fixa, objetos na grade, relógio
drenando, piloto automático indo à coluna do objeto bom,
lançando a rede e fugindo dos buracos até cumprir a cota,
metade da cota, cena surgindo, bônus, buracos/tempo
tirando as vidas no difícil, pausa com ESPAÇO/ENTER/R/T e
partida completa pelo joystick 1 (inclusive o "baixo" via
Q inerte e o fogo lançando a rede).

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
`src/space-trawler.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

# Catch a Star — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Soldier and
His Horse"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Catch a Star**, de Jan van den Broeck;
- type-in para **ZX81** em *ZX Computing*, **agosto/setembro de
  1983**, **p. 26** (índice de type-ins The Type Fantastic
  conferido: seção ZX80/81, computador 81, gênero jogo,
  BASIC).

O slug `catch-a-star` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página). A pasta
reservada `the-soldier-and-his-horse/` foi renomeada para
`catch-a-star/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

Você move a **cesta** na fileira de baixo de uma grade de
**16×9**, sob um céu de **estrelas cadentes**.

- **4 estrelas** caem derivando de lado. Estrela que pousa na
  cesta vale **+50 pontos**; de vez em quando surge uma
  **estrela dourada**, que vale **+150**. Estrela que pousa
  fora da cesta **se apaga**, e **3 apagadas** custam uma das
  **3 vidas**.
- **M** (ou fogo) lança a **rede** na coluna da cesta e pega a
  estrela mais baixa dela antes do pouso.
- O **cometa** cai em diagonal: se pousa na cesta, custa uma
  vida; a rede lançada na coluna dele o **desvia** e vale
  **+25 pontos**.
- **Cota: 10 ou 20 estrelas** (tecla **B** no título). Cumprir
  a cota dá bônus de 300 pontos, 100 por vida restante e 2
  por segundo restante.
- Relógio por rodada conforme o nível: **90/60/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Tempo
  esgotado custa uma vida e as estrelas já pegas ficam. Na
  **metade da cota** o relógio drena o dobro e as estrelas
  caem mais depressa ("METADE TEMPO X2"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a cesta no chão, as 4 estrelas que
caem derivando e se apagam fora da cesta, a rede na coluna, o
cometa que custa vida ou é desviado, os pontos, o relógio com
3 vidas, a aceleração na metade da cota e a cota são
acréscimos do molde sobre o título do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move a cesta e **M** lança a rede. A
  tecla **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** **esquerda/direita** movem a cesta e o
  botão de fogo lança a rede.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/catch-a-star.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `catch-a-star.wav` / `catch-a-star.cas` | `catch-a-star-basic.wav` / `catch-a-star-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `catch-a-star-mono.wav` / `catch-a-star-mono.cas` | `catch-a-star-mono-basic.wav` / `catch-a-star-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `catch-a-star-sg6.wav` / `catch-a-star-sg6.cas` | `catch-a-star-sg6-basic.wav` / `catch-a-star-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `catch-a-star` (CG6 gaming) | `$30CF` |
| `catch-a-star-basic` (CG6 BASIC) | `$32AD` |
| `catch-a-star-mono` (RG6 gaming) | `$30E9` |
| `catch-a-star-mono-basic` (RG6 BASIC) | `$32C7` |
| `catch-a-star-sg6` (SG6 gaming) | `$3119` |
| `catch-a-star-sg6-basic` (SG6 BASIC) | `$32F7` |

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

- CG6: **88/88**
- RG6: **89/89** (checagem extra de preto sobre branco)
- SG6: **88/88**

O smoke cobre título, A nível, B cota (10 e 20), H ajuda, Q
inerte no teclado, mover a cesta com O/P sem sair do chão,
rede lançada, estrelas e cometa na grade, tempo por nível,
piloto automático alinhando sob a estrela mais baixa e
pegando com a rede até cumprir a cota, metade da cota, cena
surgindo, bônus, vidas se perdendo no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/catch-a-star.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

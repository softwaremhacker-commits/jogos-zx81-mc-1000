# Vortex — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Lion and the
Bulls"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários/educacionais —, por isso ele foi substituído, conforme a
regra da frente, por um type-in ZX81 confirmado ainda não convertido:

- **Vortex**, de **Shaun Beales**, de Wisbech, Cambs;
- type-in para o **ZX81 de 1K** publicado em *Sinclair Programs*,
  **maio de 1984, p. 25**.

Descrição pública da página da revista, em substância: o objetivo é
atrair o alienígena para o vórtice usando a nave de comando; as
teclas de cursor movem a nave pela tela e o alienígena a segue
automaticamente; se ele chegar perto demais, gruda na nave e a Terra
é destruída; para destruir o alienígena, é preciso levá-lo pelo
centro do vórtice.

O slug `vortex` estava livre no catálogo, no `repo/` e em todas as
pastas `sequencia-*/` (conferido antes de fixar, com e sem hífen, e
a fonte revista + edição + página). A Vortex Software citada em
outros títulos já convertidos é uma editora, não este jogo. A pasta
reservada `the-lion-and-the-bulls/` foi renomeada para `vortex/` só
depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

Você comanda a nave (amarela na versão colorida) num espaço em grade
16×8, com a faixa do vórtice no topo da tela e a Terra embaixo. O
alienígena (vermelho) surge do lado oposto e dá um passo em direção
à sua nave a cada intervalo: ele segue você automaticamente, como
no original. O centro do vórtice (anel vermelho) muda de lugar a
cada alienígena. Atraia o alienígena de modo que o caminho dele
passe pelo **centro do vórtice**: ele é destruído e vale **100
pontos**. Se ele alcançar a sua nave e grudar nela, você perde uma
das **3 vidas**.

- **Energia: 100**, cai 1 a cada passo do alienígena e sobe 10 por
  alienígena destruído (até o teto de 100). Ficar sem energia custa
  uma vida.
- **Pulso:** **M** ou o botão de fogo afasta o alienígena próximo
  (até 4 casas) em 2 casas, custando 5 de energia; longe demais, o
  pulso não alcança e não custa nada.
- **Cota: 6 ou 10 alienígenas destruídos** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida restante e 2 por
  ponto de energia restante.
- Na **metade da cota** o alienígena acelera.
- **A** no título muda o nível (fácil / normal / difícil — muda a
  velocidade dos passos do alienígena); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao
  título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** movem a nave para esquerda/direita, **A/Z**
  sobem/descem, **M** solta o pulso. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções movem a nave e o botão de fogo solta o
  pulso.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/vortex.c`) gera três versões de vídeo, cada
uma com a fita principal em modo de jogo (TLOAD) e a fita reserva
em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `vortex.wav` / `vortex.cas` | `vortex-basic.wav` / `vortex-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `vortex-mono.wav` / `vortex-mono.cas` | `vortex-mono-basic.wav` / `vortex-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `vortex-sg6.wav` / `vortex-sg6.cas` | `vortex-sg6-basic.wav` / `vortex-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na pasta.
Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `vortex` (CG6 gaming) | `$2FBA` |
| `vortex-basic` (CG6 BASIC) | `$3198` |
| `vortex-mono` (RG6 gaming) | `$3004` |
| `vortex-mono-basic` (RG6 BASIC) | `$31E2` |
| `vortex-sg6` (SG6 gaming) | `$3066` |
| `vortex-sg6-basic` (SG6 BASIC) | `$3244` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado direta via
AY-3-8910 com o registrador 7 reescrito a cada varredura e desenho
incremental (sem redesenhar a tela inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três versões,
tudo verde:

- CG6: **82/82**
- RG6: **83/83** (checagem extra de preto sobre branco)
- SG6: **82/82**

O smoke cobre título, A nível, B cota (6 e 10), H ajuda, Q inerte
no teclado, movimento da nave nas quatro direções, pulso longe sem
custo, piloto automático escolhendo o ponto de isca cujo caminho do
alienígena passa pelo centro do vórtice e destruindo alienígenas
até cumprir a cota, metade da cota, bônus, derrota por grudadas
sucessivas no difícil, pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo nem
leitura real no MAME4droid ou em hardware. Ressalvas do modo SG6:
no MC-1000 o SG6 é global (tela inteira em blocos, sem mistura
célula a célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast` (carregamento
rápido em emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/vortex.c`, `tests/smoke_z80.py`, os 6 previews e, para cada um
dos 6 builds, executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo, `repo/`
ou anexos — o fechamento é do coordenador.

# City Bomber — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Fir Tree
and the Bramble"** (fábula de Esopo). Nas buscas não foi
confirmada nenhuma edição ZX81/TS1000 desse título — só a
fábula —, por isso ele foi substituído, conforme a regra
da frente, por um type-in ZX81 confirmado ainda não
convertido.

- **City Bomber** (autor não localizado no índice/texto
  conferidos);
- type-in para **ZX81** em *Sinclair Programs*,
  **novembro/dezembro de 1982**, **p. 31** (índice da
  edição conferido; a edição de janeiro/fevereiro de 1983
  traz correção de linha do programa, confirmando a
  listagem).

O slug `city-bomber` estava livre no catálogo, no `repo/`
e em todas as pastas `sequencia-*/` (conferido antes de
fixar, com e sem hífen e a fonte revista + edição +
página; *Bomber* e *Blitz* já convertidos são outros
programas/fontes). A pasta reservada
`the-fir-tree-and-the-bramble/` foi renomeada para
`city-bomber/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a
mecânica foi recriada a partir do título e do gênero
clássico *city bomber*, com as adaptações declaradas
abaixo.

## Como jogar

O avião cruza a cidade da esquerda para a direita e
**desce um andar a cada passagem**. Solte bombas para
**achatar os prédios** (cada acerto baixa um andar) e,
com a pista livre, **pouse** na passagem mais baixa.
Bater num prédio custa uma das 3 vidas.

- Andar derrubado vale **10 pontos**; cidade limpa e
  pouso valem **100 pontos**.
- **Cota: 4 ou 6 cidades** (tecla **B** no título).
  Cumprir a cota dá bônus de 100 pontos por vida
  restante e 10 por cidade da cota.
- Na **metade da cota** os prédios nascem mais altos.
- **A** no título muda o nível (fácil / normal / difícil —
  prédios mais altos e avião mais rápido); **H** mostra a
  ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: grade 16×5 com prédios de 0 a 4
andares, uma bomba por vez, pontos por andar e por
cidade, freio/acelerador, prédios mais altos na metade
da cota, 3 vidas e a cota são acréscimos do molde sobre
o gênero clássico (bombardear a cidade descendo a cada
passagem até poder pousar).

### Controles

Quem começa a partida escolhe o controle; não misture
teclado e joystick durante a partida.

- **Teclado:** **M** solta a bomba e **O/P** freia/acelera
  o avião. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** botão de fogo solta a bomba e
  **esquerda/direita** freia/acelera.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/city-bomber.c`) gera três versões
de vídeo, cada uma com a fita principal em modo de jogo
(TLOAD) e a fita reserva em BASIC (`LOAD` + `RUN`): 6
builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `city-bomber.wav` / `city-bomber.cas` | `city-bomber-basic.wav` / `city-bomber-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `city-bomber-mono.wav` / `city-bomber-mono.cas` | `city-bomber-mono-basic.wav` / `city-bomber-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `city-bomber-sg6.wav` / `city-bomber-sg6.cas` | `city-bomber-sg6-basic.wav` / `city-bomber-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map`
na pasta. Compilação com o z88dk `+mc1000` local do
projeto Freeway, `-Cz--audio -Cz--fast`, pelo
`./build.sh`, que confere **BSS_END < $4000** nos seis
builds:

| Build | BSS_END |
| --- | --- |
| `city-bomber` (CG6 gaming) | `$304B` |
| `city-bomber-basic` (CG6 BASIC) | `$3229` |
| `city-bomber-mono` (RG6 gaming) | `$306D` |
| `city-bomber-mono-basic` (RG6 BASIC) | `$324B` |
| `city-bomber-sg6` (SG6 gaming) | `$314F` |
| `city-bomber-sg6-basic` (SG6 BASIC) | `$332D` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas
três versões, tudo verde:

- CG6: **82/82**
- RG6: **83/83** (checagem extra de preto sobre branco)
- SG6: **82/82**

O smoke cobre título, A nível, B cota (4 e 6), H ajuda, Q
inerte no teclado, freio/acelerador, bombas e acertos
contados, piloto automático priorizando os prédios
perigosos até pousar e cumprir a cota, metade da cota,
bônus, batida sem bombardear no difícil até a derrota,
pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas,
ritmo nem leitura real no MAME4droid ou em hardware.
Ressalvas do modo SG6: no MC-1000 o SG6 é global (tela
inteira em blocos, sem mistura célula a célula de texto
e blocos), sem teste em hardware, e o EMU1000 não
renderiza SG6. As fitas usam `-Cz--fast` (carregamento
rápido em emulador); para hardware real pode ser preciso
recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/city-bomber.c`, `tests/smoke_z80.py`, os 6 previews
e, para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos — o fechamento é do
coordenador.

# Fire — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Fox and the
Monkey"** (fábula de Esopo). Nas buscas não foi confirmada nenhuma
edição ZX81/TS1000 desse título — só a fábula e materiais
literários —, por isso ele foi substituído, conforme a regra da
frente, por um type-in ZX81 confirmado ainda não convertido:

- **Fire**, type-in **ZX81** publicado em *Sinclair Programs*,
  **fevereiro de 1984, p. 41** (no sumário da edição, a seção ZX-81
  lista "41 FIRE"; a listagem em estilo ZX81 — FAST, PRINT AT,
  gráficos inversos — confirma a máquina);
- autor não localizado no texto digitalizado da edição nem em busca
  web específica.

A descrição pública do programa (instruções dentro do próprio
programa, no texto digitalizado) é mover a lona (sheet) com as
teclas de cursor e levar as pessoas em segurança à ambulância.

O slug `fire` estava livre no catálogo, no `repo/` e em todas as
pastas `sequencia-*/` (conferido antes de fixar, com e sem hífen,
variantes de grafia e a fonte revista + edição + página). A pasta
reservada `the-fox-and-the-monkey/` foi renomeada para `fire/` só
depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e dessa descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

O prédio no topo da tela está em chamas e uma pessoa pula da
**janela acesa**, caindo linha a linha; a janela marca a coluna de
quem pula. Você comanda a **lona** dos bombeiros na rua, com a
ambulância desenhada à direita: alinhe a lona sob a pessoa para
pegá-la quando ela chegar à linha da lona, valendo **50 pontos**.
Se ela cair no chão, você perde uma das **3 vidas**.

- **Lona larga:** a tecla **M** (ou o fogo do joystick) abre a lona
  larga, que pega também nas colunas vizinhas até a queda se
  resolver, valendo **30 pontos**. Custa 1 das **20 cargas**;
  abrir com a lona já aberta não gasta carga. Sem cargas, resta
  alinhar a lona.
- **Cota: 8 ou 12 salvamentos** (tecla **B** no título). Cumprir a
  cota dá bônus de 100 pontos por vida restante e 2 por carga
  restante.
- Na **metade da cota** o fogo se espalha: a queda acelera e a
  pessoa passa a desviar de lado ao cair, com o vento (o desvio
  também vale no nível difícil).
- **A** no título muda o nível (fácil / normal / difícil — muda a
  velocidade da queda); **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao
  título.

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** movem a lona para esquerda/direita, **M**
  abre a lona larga. A tecla **Q** é inerte no teclado, porque é o
  "baixo" do joystick 1.
- **Joystick 1:** esquerda/direita movem a lona e o botão de fogo
  abre a lona larga.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/fire.c`) gera três versões de vídeo, cada uma
com a fita principal em modo de jogo (TLOAD) e a fita reserva em
BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `fire.wav` / `fire.cas` | `fire-basic.wav` / `fire-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `fire-mono.wav` / `fire-mono.cas` | `fire-mono-basic.wav` / `fire-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `fire-sg6.wav` / `fire-sg6.cas` | `fire-sg6-basic.wav` / `fire-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na pasta.
Compilação com o z88dk `+mc1000` local do projeto Freeway,
`-Cz--audio -Cz--fast`, pelo `./build.sh`, que confere
**BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `fire` (CG6 gaming) | `$2BED` |
| `fire-basic` (CG6 BASIC) | `$2DCB` |
| `fire-mono` (RG6 gaming) | `$2C2F` |
| `fire-mono-basic` (RG6 BASIC) | `$2E0D` |
| `fire-sg6` (SG6 gaming) | `$2C88` |
| `fire-sg6-basic` (SG6 BASIC) | `$2E66` |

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

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q inerte
no teclado, lona presa à sua linha (A/Z não a tiram dela),
movimento O/P, lona larga com consumo de carga, piloto automático
alinhando a lona na janela acesa e salvando até cumprir a cota,
metade da cota, bônus, derrota por quedas no chão sucessivas no
difícil, pausa com ESPAÇO/ENTER/R/T e partida completa pelo
joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo nem
leitura real no MAME4droid ou em hardware. Ressalvas do modo SG6:
no MC-1000 o SG6 é global (tela inteira em blocos, sem mistura
célula a célula de texto e blocos), sem teste em hardware, e o
EMU1000 não renderiza SG6. As fitas usam `-Cz--fast` (carregamento
rápido em emulador); para hardware real pode ser preciso recompilar
sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`, `src/fire.c`,
`tests/smoke_z80.py`, os 6 previews e, para cada um dos 6 builds,
executável, `.bin`, `.cas`, `.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo, `repo/`
ou anexos — o fechamento é do coordenador.

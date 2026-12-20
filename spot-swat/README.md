# Spot Swat — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Sparrow and
the Hare"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Spot Swat** (grafado **SPOTSWAT** no índice da revista);
- type-in para **ZX81 16K** em *Sinclair Programs*,
  **novembro/dezembro de 1982**, **p. 28**; autor não
  localizado nas buscas (a Sinclair Library cataloga
  *Spot Swat* como ZX81 16K, sem autor registrado).

O slug `spot-swat` (e a variante `spotswat`) estava livre no
catálogo, no `repo/` e em todas as pastas `sequencia-*/`
(conferido antes de fixar, com e sem hífen e a fonte
revista + edição + página). A pasta reservada
`the-sparrow-and-the-hare/` foi renomeada para `spot-swat/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título, com as adaptações declaradas
abaixo.

## Como jogar

As **manchas** passeiam pela parede e você, com o
**mata-moscas**, tem de rebatê-las uma a uma.

- Ande pela parede e rebata com o botão: vale a mancha da
  **mesma casa ou da casa vizinha** (o aviso diz **AO
  ALCANCE!**).
- São **três manchas** por vez; a rebatida renasce em outro
  ponto da parede. Cada **quarta mancha é dourada** e vale
  **+50** extras.
- Rebatida vale **100 pontos** e repõe **2 de tempo**.
- Rebater no vazio deixa **marca** na parede e conta erro:
  **cinco erros** custam uma das 3 vidas. O tempo também
  drena, e esgotar o tempo custa vida.
- **Cota: 8 ou 12 manchas** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  unidade de tempo restante.
- Na **metade da cota** as manchas andam mais depressa.
- **A** no título muda o nível (fácil / normal / difícil —
  manchas mais lentas ou rápidas e tempo menor); **H** mostra
  a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: parede 16x9 com janelas, quadros,
moldura e rodapé, três manchas passeando e renascendo,
mancha dourada a cada quatro, rebatida na mesma casa ou
vizinha com aviso de alcance, marca do erro, cinco erros
perdendo vida, pontos, reposição de tempo, manchas mais
rápidas na metade da cota e cota são acréscimos do molde
sobre o título (rebater as manchas com o mata-moscas).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** anda para esquerda/direita, **A/Z**
  sobe/desce, **M** rebate. A tecla **Q** é inerte no
  teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** direções andam e o botão de fogo rebate.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/spot-swat.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `spot-swat.wav` / `spot-swat.cas` | `spot-swat-basic.wav` / `spot-swat-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `spot-swat-mono.wav` / `spot-swat-mono.cas` | `spot-swat-mono-basic.wav` / `spot-swat-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `spot-swat-sg6.wav` / `spot-swat-sg6.cas` | `spot-swat-sg6-basic.wav` / `spot-swat-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `spot-swat` (CG6 gaming) | `$339E` |
| `spot-swat-basic` (CG6 BASIC) | `$357C` |
| `spot-swat-mono` (RG6 gaming) | `$33C2` |
| `spot-swat-mono-basic` (RG6 BASIC) | `$35A0` |
| `spot-swat-sg6` (SG6 gaming) | `$3445` |
| `spot-swat-sg6-basic` (SG6 BASIC) | `$3623` |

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

- CG6: **89/89**
- RG6: **90/90** (checagem extra de preto sobre branco)
- SG6: **89/89**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, andar nas quatro direções, erro no vazio
contado, piloto automático perseguindo as manchas e
rebatendo até cumprir a cota, metade da cota, mancha dourada,
bônus, cinco erros perdendo vida e derrota no difícil, pausa
com ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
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
`src/spot-swat.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

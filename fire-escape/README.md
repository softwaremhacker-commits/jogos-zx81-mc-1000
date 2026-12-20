# Fire Escape — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Shepherd and
the Sea"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula —, por
isso ele foi substituído, conforme a regra da frente, por um
type-in ZX81 confirmado ainda não convertido.

- **Fire Escape**, de **Roy Hair** (Kilmarnock, Escócia);
- type-in para **ZX81 1K** em *Sinclair Programs*,
  **julho/agosto de 1982**, **p. 28** (índice e corpo da
  edição conferidos: o sumário grafa "Fire Brigade", mas o
  corpo traz "Fire Escape"; a descrição pública diz, em
  substância, que um prédio de apartamentos é simulado no
  lado esquerdo da tela, que uma figura salta dele e deve ser
  aparada na rede movida de lado a lado pelas teclas de
  cursor 5 e 8, que um vento move a figura no ar exigindo
  ajuste constante da rede e que, após 10 saltos, o placar
  mostra quantos foram salvos).

Candidatos descartados na conferência do corpo da edição:
Duck Pond (*Sinclair Programs*, dezembro de 1983, p. 77) já
estava convertido no conjunto e Card Gambit (mesma edição,
p. 72) é para Spectrum 48K, não ZX81.

O slug `fire-escape` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen, a variante "fire brigade" do sumário e a fonte
revista + edição + página). A pasta reservada
`the-shepherd-and-the-sea/` foi renomeada para `fire-escape/`
só depois de confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

O **prédio em chamas** fica à esquerda, numa grade de
**16×9**. A pessoa salta da janela e cai; mova a **rede de
3 casas** para aparar a queda. O **vento** empurra a pessoa
de lado a cada fileira da queda — a direção é anunciada a
cada salto ("VENTO DIR", "VENTO ESQ" ou "SEM VENTO").

- Salvar vale **+150 pontos**; aparar bem no **centro** da
  rede vale **+200**.
- Cair no chão ou zerar o relógio do salto custa uma das
  **3 vidas**.
- **Cota: 8 ou 12 salvos** (tecla **B** no título). Cumprir
  a cota dá bônus de 100 pontos por vida restante e 2 por
  segundo restante do salto.
- Relógio por salto conforme o nível: **15/10/6 segundos**
  (fácil / normal / difícil, tecla **A** no título); o nível
  também muda a velocidade da queda e, no difícil, sempre há
  vento. Na **metade da cota** o relógio drena o dobro, a
  queda acelera e o vento **vira uma vez** no meio da queda
  ("METADE VENTO VIRA"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: a grade 16×9 com o prédio nas colunas
0–2 e janelas em chamas, a rede de 3 casas que também sobe e
desce uma fileira, o salto a partir da coluna 4 com vento
de −1/0/+1 casa por fileira, os pontos por salvamento e por
centro, o relógio por salto com 3 vidas, o pulo da rede de
2 casas, a virada do vento e o relógio dobrado na metade da
cota e a cota são acréscimos do molde sobre a descrição
pública (prédio à esquerda, figura que salta, rede movida de
lado a lado, vento no ar, placar de salvos).

### Controles

Quem começa a partida escolhe o controle; não misture teclado e
joystick durante a partida.

- **Teclado:** **O/P** move a rede de lado, **A/Z** sobe e
  desce a rede e **M** pula 2 casas de lado. A tecla **Q** é
  inerte no teclado, porque é o "baixo" do joystick 1.
- **Joystick 1:** **direções** movem a rede e o botão de fogo
  pula 2 casas de lado.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/fire-escape.c`) gera três versões de vídeo,
cada uma com a fita principal em modo de jogo (TLOAD) e a fita
reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12 fitas
WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `fire-escape.wav` / `fire-escape.cas` | `fire-escape-basic.wav` / `fire-escape-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `fire-escape-mono.wav` / `fire-escape-mono.cas` | `fire-escape-mono-basic.wav` / `fire-escape-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `fire-escape-sg6.wav` / `fire-escape-sg6.cas` | `fire-escape-sg6-basic.wav` / `fire-escape-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `fire-escape` (CG6 gaming) | `$2C7E` |
| `fire-escape-basic` (CG6 BASIC) | `$2E5C` |
| `fire-escape-mono` (RG6 gaming) | `$2C9E` |
| `fire-escape-mono-basic` (RG6 BASIC) | `$2E7C` |
| `fire-escape-sg6` (SG6 gaming) | `$2C72` |
| `fire-escape-sg6-basic` (SG6 BASIC) | `$2E50` |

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

- CG6: **91/91**
- RG6: **92/92** (checagem extra de preto sobre branco)
- SG6: **91/91**

O smoke cobre título, A nível, B cota (8 e 12), H ajuda, Q
inerte no teclado, mover a rede com O/P e A/Z, prédio, chão,
rede e pessoa marcados na grade, vento registrado, tempo por
nível, pulo de 2 casas com M, piloto automático alinhando a
rede sob a pessoa até cumprir a cota, metade da cota, cena do
prédio surgindo, bônus, quedas fugindo com a rede até perder
as vidas no difícil, pausa com ESPAÇO/ENTER/R/T e partida
completa pelo joystick 1 (inclusive o "baixo" via Q).

O smoke **não** prova carregamento de fita, cores exatas, ritmo
nem leitura real no MAME4droid ou em hardware. Ressalvas do
modo SG6: no MC-1000 o SG6 é global (tela inteira em blocos,
sem mistura célula a célula de texto e blocos), sem teste em
hardware, e o EMU1000 não renderiza SG6. As fitas usam
`-Cz--fast` (carregamento rápido em emulador); para hardware
real pode ser preciso recompilar sem essa opção.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/fire-escape.c`, `tests/smoke_z80.py`, os 6 previews e, para
cada um dos 6 builds, executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

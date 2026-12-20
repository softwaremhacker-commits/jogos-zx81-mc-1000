# Animation — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O título cogitado para esta conversão era **"The Snake and the
Crab"** (fábula de Esopo). Nas buscas não foi confirmada
nenhuma edição ZX81/TS1000 desse título — só a fábula e jogos
Snake genéricos —, por isso ele foi substituído, conforme a
regra da frente, por um type-in ZX81 confirmado ainda não
convertido.

- **Animation**, de **Gareth Poxon** (11 anos, de Kirkhouse,
  Cumbria, segundo a própria edição);
- type-in para **ZX81 16K** em *Sinclair Programs*, **agosto
  de 1984**, **p. 63** (corpo da edição conferido no
  archive.org: "Written for the 16K ZX-81 by Gareth Poxon";
  a descrição pública fala de cinco desenhos usados para
  criar a animação, com menu de desenhar/ver/animar/gravar.
  Na mesma edição, Safari é de Spectrum pelo corpo da página
  e não foi usado — o sumário mistura as colunas de Spectrum
  e ZX81, por isso a conferência foi no corpo).

O slug `animation` estava livre no catálogo, no `repo/` e em
todas as pastas `sequencia-*/` (conferido antes de fixar, com
e sem hífen e a fonte revista + edição + página). A pasta
reservada `the-snake-and-the-crab/` foi renomeada para
`animation/` só depois de confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiado: a mecânica
foi recriada a partir do título e da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

Você comanda o **cursor do estúdio** numa grade de **16×9**.
Cada quadro do filme mostra um **modelo fantasma** de **4
células**: mova o cursor e **pinte** as 4 células do modelo
para fechar o quadro. **5 quadros** fecham um **filme**.

- Quadro pronto vale **+100 pontos**; quadro **perfeito**,
  sem nenhum borrão, vale **+150**.
- Pintar **fora do modelo** é **borrão** (vermelho), e **3
  borrões** num filme custam uma das **3 vidas**. Pintar uma
  célula já pintada **apaga** a pintura (inclusive o borrão,
  mas o borrão já contado não é devolvido).
- **Cota: 2 ou 4 filmes** (tecla **B** no título). Cumprir a
  cota dá bônus de 300 pontos, 100 por vida restante e 2 por
  segundo restante.
- Relógio por filme conforme o nível: **90/60/30 segundos**
  (fácil / normal / difícil, tecla **A** no título). Tempo
  esgotado custa uma vida e os filmes já prontos ficam. Na
  **metade da cota** o relógio drena o dobro ("METADE TEMPO
  X2"). **H** mostra a ajuda.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título.

Adaptações declaradas: o original é um utilitário de desenho
e animação com cinco quadros; aqui ele vira jogo de estúdio —
modelo fantasma de 4 células por quadro, cursor que pinta e
apaga, borrões, pontos, relógio com 3 vidas, aceleração na
metade da cota e a cota de filmes são acréscimos do molde
sobre o título e a descrição pública do type-in.

### Controles

Quem começa a partida escolhe o controle; não misture teclado
e joystick durante a partida.

- **Teclado:** **O/P** move o cursor na horizontal, **A/Z**
  na vertical e **M** pinta (ou apaga) a célula. A tecla
  **Q** é inerte no teclado, porque é o "baixo" do
  joystick 1.
- **Joystick 1:** as quatro direções movem o cursor e o
  botão de fogo pinta (ou apaga) a célula.

Textos do jogo em pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C (`src/animation.c`) gera três versões de
vídeo, cada uma com a fita principal em modo de jogo (TLOAD)
e a fita reserva em BASIC (`LOAD` + `RUN`): 6 builds e 12
fitas WAV/CAS.

| Versão | Fita principal (TLOAD/gaming) | Reserva BASIC (LOAD+RUN) |
| --- | --- | --- |
| CG6 colorida | `animation.wav` / `animation.cas` | `animation-basic.wav` / `animation-basic.cas` |
| RG6 monocromática preto sobre branco (`-DMONO`) | `animation-mono.wav` / `animation-mono.cas` | `animation-mono-basic.wav` / `animation-mono-basic.cas` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `animation-sg6.wav` / `animation-sg6.cas` | `animation-sg6-basic.wav` / `animation-sg6-basic.cas` |

Cada build também deixa o executável, o `.bin` e o `.map` na
pasta. Compilação com o z88dk `+mc1000` local do projeto
Freeway, `-Cz--audio -Cz--fast`, pelo `./build.sh`, que
confere **BSS_END < $4000** nos seis builds:

| Build | BSS_END |
| --- | --- |
| `animation` (CG6 gaming) | `$2C9D` |
| `animation-basic` (CG6 BASIC) | `$2E7B` |
| `animation-mono` (RG6 gaming) | `$2CC3` |
| `animation-mono-basic` (RG6 BASIC) | `$2EA1` |
| `animation-sg6` (SG6 gaming) | `$2DA2` |
| `animation-sg6-basic` (SG6 BASIC) | `$2F80` |

Modo de jogo do MC-1000, IRQ própria, matriz de teclado
direta via AY-3-8910 com o registrador 7 reescrito a cada
varredura e desenho incremental (sem redesenhar a tela
inteira a cada quadro).

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke test em `tests/smoke_z80.py`, **sem pokes**, nas três
versões, tudo verde:

- CG6: **89/89**
- RG6: **90/90** (checagem extra de preto sobre branco)
- SG6: **89/89**

O smoke cobre título, A nível, B cota (2 e 4), H ajuda, Q
inerte no teclado, mover o cursor com O/P/A/Z, borrão ao
pintar fora do modelo, modelo fantasma na grade, tempo por
nível, piloto automático pintando as células do modelo
quadro a quadro até cumprir a cota, metade da cota, cena
surgindo, sequência de quadros perfeitos, bônus, relógio
esgotando até perder as vidas no difícil, pausa com
ESPAÇO/ENTER/R/T e partida completa pelo joystick 1
(inclusive o "baixo" via Q).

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
`src/animation.c`, `tests/smoke_z80.py`, os 6 previews e,
para cada um dos 6 builds, executável, `.bin`, `.cas`,
`.map` e `.wav`.

Nada foi publicado no GitHub e nada foi tocado em catálogo,
`repo/` ou anexos — o fechamento é do coordenador.

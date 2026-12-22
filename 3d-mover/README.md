# 3D Mover — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 355 da frente ZX 81 - MC 1000. Um prisma
retangular gira num eixo fixo em seis quadros, como no
type-in original: congele o giro exatamente no quadro
alvo mostrado na miniatura da direita.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Kid and the
Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **3D Mover**, de **D J Munro**, type-in **ZX81 16K**
  (utilitário em BASIC + código de máquina, seção
  “ZX81 UTILITY”);
- revista ***ZX Computing***, edição de
  **agosto/setembro de 1983**, página **110**;
- o corpo da edição confere a mecânica: um objeto sólido
  girando no espaço com efeito tridimensional, um
  retângulo girando num eixo fixo, a partir de **seis
  quadros** (frames) pré-gravados na memória, exibição de
  cerca de **30 segundos** sem tremulação, com a forma
  alterável pelas coordenadas dos cantos de cada quadro.

Anti-duplicado: slug `3d-mover`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (o “3D Mover”
de Spectrum é outro programa). Candidatos conferidos e
descartados por já estarem convertidos: 3D Bowling,
Gobang, All at Sea, Adding Machine, Sheepdog Trial, On
Target, Number Tumbler, Meteors II, Monster Pit, River of
Death, Bank Statement e Weather Report. A pasta reservada
`cogitado-kid-dog/` foi renomeada para `3d-mover/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição do
corpo da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 quadros), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O prisma gira sozinho pelos **seis quadros** (0 a 5) num
  eixo vertical fixo; a **miniatura da direita** e a faixa
  de números embaixo mostram o **quadro alvo** (marcado
  com `!`) e o quadro atual em destaque. A marca vazada na
  face distingue os quadros espelhados.
- **M** (ou fogo) **congela** o giro: quadro igual ao alvo
  vale 50 pontos + 25 por nível + os segundos restantes
  (e +10 por passo de ritmo acima do normal); quadro
  errado custa uma vida. **O/P** inverte o sentido do giro
  e **A/Z** acelera ou freia o ritmo. No joystick 1, as
  direções e o fogo fazem o mesmo.
- Um **pulso** cruza o topo de tempos em tempos e, ao
  chegar ao fim, **inverte o sentido** do giro.
- **Nível:** fácil gira um quadro a cada 36 tempos com
  30 s por rodada; normal, a cada 24 com 25 s; difícil, a
  cada 15 com 20 s. Tempo esgotado custa uma vida.
- **Cota:** 6 quadros (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, quadros/cota e vidas; as linhas
  de informação mostram o quadro alvo e o tempo com o
  sentido do giro (`TEMPO 17 GIRO -`).

## Adaptações declaradas

- O original é um utilitário de exibição (objeto girando
  por cerca de 30 segundos, sem jogador); virar jogo de
  congelar o giro no quadro alvo, com miniatura do alvo,
  faixa de quadros, inversão de sentido, ritmo
  ajustável, pulso que inverte o giro, tempo por rodada,
  pontos, vidas, níveis e cota são acréscimos do padrão
  da frente para partida solo curta. Do original vêm o
  objeto sólido girando num eixo fixo, os seis quadros e
  a exibição de cerca de 30 segundos (tempo da rodada no
  fácil).
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/3d-mover.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada
build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `3d-mover.wav` / `3d-mover.cas` | `3d-mover-basic.wav` / `3d-mover-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `3d-mover-mono.wav` / `3d-mover-mono.cas` | `3d-mover-mono-basic.wav` / `3d-mover-mono-basic.cas` |
| SG6 em blocos | `3d-mover-sg6.wav` / `3d-mover-sg6.cas` | `3d-mover-sg6-basic.wav` / `3d-mover-sg6-basic.cas` |

Na CG6, fundo azul, face frontal amarela com contorno
verde, face lateral e eixo vermelhos, marca vazada azul e
chão verde. Na RG6, desenhos pretos sobre fundo branco,
com a marca vazada branca. Na SG6, os mesmos elementos em
blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `3d-mover` | `$3391` |
| `3d-mover-basic` | `$356F` |
| `3d-mover-mono` | `$3320` |
| `3d-mover-mono-basic` | `$34FE` |
| `3d-mover-sg6` | `$3326` |
| `3d-mover-sg6-basic` | `$3504` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  espera o quadro igual ao alvo para congelar certo (e o
  primeiro quadro errado fresco para congelar errado) —
  fecha a cota de 6 quadros pelo teclado e um quadro pelo
  joystick 1, além de inversão de sentido, ritmo, pulso
  que inverte o giro, erro, tempo esgotado, pausa, cota 10
  e derrota por vidas:
  - CG6: **107/107**;
  - RG6: **108/108** (checagem extra preto sobre branco);
  - SG6: **107/107**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid
  ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

# Space Shootdown — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 284 da frente ZX 81 - MC 1000. Da base no canto
inferior esquerdo, estime o ângulo e a distância até o
invasor no céu e derrube-o em poucos tiros.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Hyena”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
clássico ZX81 confirmado ainda não convertido:

- **Space Shootdown** (no sumário, **Spaceshootdown**),
  type-in ZX81 1K em ***Sinclair Programs***,
  **maio/junho de 1982**, p. **49** (autor não localizado
  com segurança no corpo da edição);
- a descrição pública confere a mecânica: a base fica no
  canto inferior esquerdo da tela, o invasor é a peça
  preta, e o jogador entra primeiro com o ângulo estimado
  do invasor a partir da base e depois com a distância
  estimada (a tela tem 63 unidades de largura), para
  derrubá-lo no menor número de tiros possível, com um
  “BOOM” satisfatório no acerto; roda num ZX81 de 1K.

Anti-duplicado: slug `space-shootdown`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes de grafia com
e sem hífen — livres. Candidatos descartados da mesma
edição: Climber já foi convertido (`climber-zx81`), Sink
the Bismarck já foi convertido e Wizard Wiz é programa
ZX80 no corpo da edição. A pasta reservada
`the-fox-and-the-hyena/` foi renomeada para
`space-shootdown/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 abates), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- O **invasor** surge no céu, à direita. A linha de info
  mostra `ANG` e `DIST` atuais e os `TIROS` restantes.
  **O/P** diminui/aumenta a **distância** estimada
  (4–22) e **A/Z** sobe/desce o **ângulo** estimado
  (10°–80°, de 5 em 5; no joystick 1, as direções fazem
  o mesmo, e distância e ângulo podem mudar juntos).
- **M** atira (fogo no joystick): o projétil voa até o
  ponto estimado. Acertar o invasor ou a casa vizinha é
  **BOOM** e vale **50 + 20 por tiro poupado + 2 por
  unidade de distância**. Errar deixa um **X** vermelho
  no ponto do tiro, para corrigir a estimativa.
- A **munição** por invasor é de 6 tiros no fácil, 5 no
  normal e 4 no difícil. Ficar sem tiros custa uma vida.
  O invasor também **avança** uma casa para a base a
  cada 15 s (fácil), 11 s (normal) ou 8 s (difícil); se
  chegar à base, custa uma vida.
- **Cota:** 6 abates (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, abates/cota e vidas, e a linha
  de info mostra ângulo, distância, tiros e abates
  (`ANG 45 DIST 12`, `TIROS 6 AB 0`).

## Adaptações declaradas

- Do original vêm a base no canto inferior esquerdo, o
  invasor no céu, estimar ângulo e distância para
  derrubá-lo em poucos tiros e o BOOM no acerto.
- Ângulo/distância ajustados nas direções em vez de
  digitados, marcador X do erro, munição por invasor,
  invasor avançando para a base, pontos por abate e
  munição poupada, níveis, vidas, cota e bônus são
  acréscimos do padrão da frente.
- Controles do MC-1000 (O/P, A/Z, M ou joystick 1), no
  lugar da entrada numérica do ZX81.
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/space-shootdown.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `space-shootdown.wav` / `space-shootdown.cas` | `space-shootdown-basic.wav` / `space-shootdown-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `space-shootdown-mono.wav` / `space-shootdown-mono.cas` | `space-shootdown-mono-basic.wav` / `space-shootdown-mono-basic.cas` |
| SG6 em blocos | `space-shootdown-sg6.wav` / `space-shootdown-sg6.cas` | `space-shootdown-sg6-basic.wav` / `space-shootdown-sg6-basic.cas` |

Na CG6, céu azul, invasor amarelo, base e marcador X
vermelhos, solo verde e estrelas vermelhas. Na RG6,
desenho preto sobre fundo branco. Na SG6, os mesmos
elementos em blocos sobre fundo preto, com o placar
também em blocos.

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
| `space-shootdown` | `$3128` |
| `space-shootdown-basic` | `$3306` |
| `space-shootdown-mono` | `$30B4` |
| `space-shootdown-mono-basic` | `$3292` |
| `space-shootdown-sg6` | `$2F1B` |
| `space-shootdown-sg6-basic` | `$30F9` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  erra de propósito e confere o marcador X, estima
  ângulo/distância e abate, fica sem tiros, fecha a cota
  de 6 abates pelo teclado, além de pausa, cota 10,
  nível difícil e derrota pelo joystick 1:
  - CG6: **106/106**;
  - RG6: **107/107** (checagem extra preto sobre branco);
  - SG6: **106/106**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80;
  não prova carga de fita, som, teclado/joystick físicos
  nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000
  não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

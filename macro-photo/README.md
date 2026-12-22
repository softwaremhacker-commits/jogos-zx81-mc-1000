# Macro Photo — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 555 da frente ZX 81 - MC 1000. Um cenário
de fotografia macro aparece com 4 cartões: calcule
a escala, o fole, a distância ou a exposição certa
antes de o tempo acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Jeffersonmen
Apprentice Rat”**. Não foi localizada edição
ZX81/TS1000 confirmada desse título nas buscas. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81/TS1000 confirmado ainda não convertido:

- **Macro Photo** (no sumário, “MacroPhoto”), de
  **Samuel Giannavola**, type-in na revista *SYNC*
  vol. 3 n. 2, março/abril de 1983, p. 34;
- o corpo da edição foi conferido: é ZX81/TS1000
  (fotografia macro em câmera não automática:
  F é a distância focal, O a do objeto à lente,
  I a da imagem, R = I/O a escala de reprodução,
  fole I = F×R+F, distância do objeto O = F/R+F e
  exposição ajustada AE = ME×(I/F)², com correção
  de reciprocidade — filme EPR/cor entre 1 e 100 s
  multiplica por 1,5 e pede filtro CC 10B; filme
  P/B multiplica por 2 entre 1 e 10 s, por 4 entre
  10 e 100 s e por 8 acima disso; se O ≥ 8F, o AE
  fica igual ao ME), não Spectrum nem ZX80.

Anti-duplicado: slug `macro-photo`, título, variantes
com e sem hífen (`macrophoto`) e fonte+edição+página
foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo as paralelas da
sequência 555 (Aumsvillemen, Turnermen e Marionmen
Apprentice Rat) — livres. Candidatos descartados por
já convertidos: The 'Plot & Unplot' Command Routines
e as rotinas de teclado da desmontagem da ROM
(Keyboard Decode/Scanning, com o sufixo Routine).
A pasta reservada `cogitado-jeffersonmen-apprentice-rat/`
foi renomeada para `macro-photo/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da
descrição pública do artigo, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil, que muda o tempo por rodada), **B**
  alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda com as fórmulas, e **ENTER** começa no
  teclado. Começar pelo joystick 1 também é
  possível — quem começa escolhe o controle, sem
  misturar.
- Cada rodada mostra um cenário e **4 cartões**;
  um só é o cálculo certo. São 7 cenários do
  artigo: escala R de objeto 20 mm e imagem 10 mm
  (0.5X), fole com F = 50 mm e R = 0,5 (75MM),
  distância do objeto nas mesmas condições
  (150MM), AE com R = 1 e ME = 0,25 s (1S),
  reciprocidade EPR de AE = 10 s (15S, com CC 10B)
  e P/B de AE = 5 s (10S) e de AE = 20 s (80S).
  Mova o cursor com **O/P/A/Z** (ou as direções do
  joystick 1) e confirme com **M** (ou fogo).
  Acerto vale 100 pontos mais bônus de tempo e de
  sequência; erro ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais
  100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a
  linha de informação mostra rodada, tempo e
  sequência.

## Adaptações declaradas

- O utilitário virou cálculo em 4 cartões sobre
  7 cenários macro, com níveis, cota 6/10, vidas,
  pontos e bônus — acréscimos do padrão da frente
  para partida solo curta. Do original vêm as
  fórmulas (R, fole, distância, AE) e as faixas de
  reciprocidade EPR/P/B, incluindo a regra
  O ≥ 8F mostrada na ajuda.
- Cenários e cartões são novos, em português e sem
  acentos, como no padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).

## Versões e fitas

O mesmo fonte C (`src/macro-photo.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `macro-photo.wav` / `macro-photo.cas` | `macro-photo-basic.wav` / `macro-photo-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `macro-photo-mono.wav` / `macro-photo-mono.cas` | `macro-photo-mono-basic.wav` / `macro-photo-mono-basic.cas` |
| SG6 em blocos | `macro-photo-sg6.wav` / `macro-photo-sg6.cas` | `macro-photo-sg6-basic.wav` / `macro-photo-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `macro-photo` | `$30D4` |
| `macro-photo-basic` | `$32B2` |
| `macro-photo-mono` | `$30F7` |
| `macro-photo-mono-basic` | `$32D5` |
| `macro-photo-sg6` | `$3278` |
| `macro-photo-sg6-basic` | `$3456` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que confere
  os 7 cenários, os 4 cartões e a resposta certa
  de cada um, joga pelo teclado até cumprir a cota
  de 6 (com vida extra na metade), testa pausa/R/T,
  cota 10, Q inerte, e pelo joystick 1 acerta e
  depois erra até perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos.
  O EMU1000 não renderiza SG6; para essa versão,
  use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

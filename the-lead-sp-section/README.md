# The 'Lead-Sp' Section — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 558 da frente ZX 81 - MC 1000. Quiz sobre a
seção LEAD-SP da ROM do ZX81/TS1000: leia a pergunta e
acerte o cartão com a resposta certa antes de o tempo
acabar.

## Origem e troca declarada

O cogitado reservado da sequência era **“Bendmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por uma seção ZX81
confirmada ainda não convertida:

- **The 'Lead-Sp' Section**, em *The Complete Timex
  TS1000/Sinclair ZX81 ROM Disassembly* (Ian Logan e
  Frank O'Hara, Melbourne House, 1982), Parte A,
  subrotina PRINTING, item i) Printing digits, rótulo
  **LEAD-SP (07DC)**;
- o corpo da edição confere a mecânica: LEAD-SP faz
  `LD A,E`, `AND A`, `RET M` se E é negativo e
  `JR PRINT-CH` (07F1) se não é — ou seja, suprime o
  espaço inicial quando o dígito zero vem de DIGIT-INC
  (`JR Z,LEAD-SP`). É material ZX81/TS1000, não
  Spectrum nem ZX80, e é distinto de Out-Digit,
  Digit-Inc, Out-Ch e Print-Ch, já convertidos.

Anti-duplicado: slug `the-lead-sp-section`, título,
variantes com e sem hífen (`lead-sp`, `lead sp`,
`leadsp`) e fonte+edição+seção foram conferidos no
catálogo, em `repo/` e em todas as pastas
`sequencia-*/` (incluindo as paralelas da 558) —
livres. A pasta reservada
`cogitado-bendmen-apprentice-rat/` foi renomeada
para `the-lead-sp-section/` só após confirmar que o
destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública da seção, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil,
  que muda o tempo por pergunta), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda com as 7
  perguntas e respostas, e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada traz uma das **7 perguntas** da seção
  (início 07DC; primeiro `LD A,E`; depois `AND A`;
  se E é negativo faz `RET M`; se não, salta para
  07F1/PRINT-CH; vem do zero do dígito; evita o
  espaço inicial)
  e **4 cartões**; mova o cursor com **O/P/A/Z** (ou as
  direções do joystick 1) e confirme com **M** (ou
  fogo). Acerto vale 100 pontos mais bônus de tempo e
  de sequência; erro ou tempo esgotado custa uma vida.
- São **3 vidas**; na metade da cota ganha-se uma vida
  extra. Cumprir a cota dá bônus de 300 mais 100 por
  vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado, pois
  é o “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha
  de informação mostra rodada, tempo e sequência.

## Adaptações declaradas

- A seção virou quiz de 4 cartões sobre 7 perguntas,
  com níveis, cota 6/10, vidas, pontos e bônus —
  acréscimos do padrão da frente para partida solo
  curta. Da seção vêm o endereço 07DC, o `LD A,E`, o
  `AND A`, o `RET M`, o salto para PRINT-CH (07F1), a
  vinda do dígito zero e a supressão do espaço inicial.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/the-lead-sp-section.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-lead-sp-section.wav` / `the-lead-sp-section.cas` | `the-lead-sp-section-basic.wav` / `the-lead-sp-section-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-lead-sp-section-mono.wav` / `the-lead-sp-section-mono.cas` | `the-lead-sp-section-mono-basic.wav` / `the-lead-sp-section-mono-basic.cas` |
| SG6 em blocos | `the-lead-sp-section-sg6.wav` / `the-lead-sp-section-sg6.cas` | `the-lead-sp-section-sg6-basic.wav` / `the-lead-sp-section-sg6-basic.cas` |

Na CG6, fundo verde, textos amarelos e destaque
vermelho. Na RG6, desenhos pretos sobre fundo branco.
Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas são
  redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-lead-sp-section` | `$34A3` |
| `the-lead-sp-section-basic` | `$3681` |
| `the-lead-sp-section-mono` | `$34C6` |
| `the-lead-sp-section-mono-basic` | `$36A4` |
| `the-lead-sp-section-sg6` | `$3647` |
| `the-lead-sp-section-sg6-basic` | `$3825` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, que joga pelo
  teclado até cumprir a cota de 6 (com vida extra na
  metade), testa pausa/R/T, cota 10, Q inerte, e pelo
  joystick 1 acerta e depois erra até perder as vidas:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

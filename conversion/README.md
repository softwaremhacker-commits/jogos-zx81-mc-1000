# Conversion — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 463 da frente ZX 81 - MC 1000.
O utilitário de conversão vira quiz:
diante de uma conversão de unidades com
valor sorteado, o jogador escolhe, entre
quatro cartões, o resultado certo, antes
que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The
Ferrymen Apprentice and the Rat"**. Não foi
localizada edição ZX81/TS1000 confirmada
desse título nas buscas — só resultados sem
relação com o ZX81. Pela regra de troca da
frente, ele foi substituído por um título
ZX81 confirmado ainda não convertido:

- **Conversion**, de **Jonathan Court**,
  type-in em **ZX Computing**,
  **agosto/setembro de 1984**, **p. 52**;
- o índice de type-ins da revista o registra
  como programa doméstico para ZX81/Spectrum
  em BASIC — é material do ZX81, não só de
  Spectrum.

Anti-duplicado: slug `conversion`, título e
fonte revista+edição+página foram conferidos
no catálogo, em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem
hífen — livres. Distinto de Numeric
Conversion, Metric Conversions, Conversion
Chart e demais conversões já convertidas, de
outras fontes e páginas. Candidatos cogitados
antes e abandonados por colisão:
3-Dimensional Cubes (já convertido como
Three-Dimensional Cubes, mesma fonte e
página) e Calculating VAT (VAT já convertido
de outra fonte). A pasta reservada
`cogitado-ferrymen-apprentice-rat/` foi
renomeada para `conversion/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10
  acertos), **H** abre a ajuda com as
  7 fórmulas e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível
  — quem começa escolhe o controle, sem
  misturar.
- Cada rodada gira por uma das **7 conversões**,
  em ciclo, com valor sorteado de 2 a 8:
  metros para **cm** (×100); km para **metros**
  (×1000); horas para **minutos** (×60); dias
  para **horas** (×24); kg para **gramas**
  (×1000); dúzias para **unidades** (×12); e
  semanas para **dias** (×7).
- **O/P/A/Z** (ou as direções do joystick 1)
  move o cursor `>` entre os **4 cartões**
  em 2×2, com o resultado certo e vizinhos
  de um passo da unidade, em ordem girada;
  **M** (ou fogo) confirma. Erro ou tempo
  esgotado custa uma vida, e a mensagem
  mostra o resultado certo.
- **Nível:** fácil dá 20 s por rodada, normal
  15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo
  restante, 10 por acerto da sequência e 50
  extras nas perguntas de KG e SEMANA.
  **Cota:** 6 acertos (padrão) ou 10. São
  3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300
  mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título. **Q** é inerte
  no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas;
  a linha de informação mostra rodada, tempo e
  sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O programa original é um utilitário de
  conversão; virou partida solo curta: quiz
  de 4 cartões sobre as 7 conversões de
  unidades, com distratores vizinhos, níveis,
  tempo, vidas, cota, pontos e bônus do
  padrão da frente. Do original vêm o tema,
  o título e as fórmulas da ajuda.
- Controles do MC-1000 (O/P/A/Z e M, ou
  joystick 1).
- Textos em português, sem acentos, como no
  padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/conversion.c`) gera três
versões, cada uma com fita gaming/TLOAD e
reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `conversion.wav` / `.cas` | `conversion-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `conversion-mono.wav` / `.cas` | `conversion-mono-basic.wav` / `.cas` |
| SG6 em blocos | `conversion-sg6.wav` / `.cas` | `conversion-sg6-basic.wav` / `.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos
sobre fundo preto, com o placar também em
blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming
  mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no
  `build.sh`:

| Build | BSS_END |
|---|---|
| `conversion` | `$302E` |
| `conversion-basic` | `$320C` |
| `conversion-mono` | `$3051` |
| `conversion-mono-basic` | `$322F` |
| `conversion-sg6` | `$31D2` |
| `conversion-sg6-basic` | `$33B0` |

## Previews e testes

- 6 previews conferidos visualmente:
  `preview.png`, `preview-mono.png`,
  `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com
  piloto que lê a conversão, recalcula o
  resultado certo (valor × fator), confere
  distratores distintos e na faixa, move o
  cursor 2×2 nos quatro sentidos, confirma o
  certo até fechar a cota de 6 pelo teclado e
  um acerto pelo joystick 1, além de Q inerte,
  pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em
  simulação Z80; não prova carga de fita, som,
  teclado/joystick físicos nem temporização em
  hardware real.
- A SG6 é tela cheia em blocos: não mistura
  texto e blocos célula a célula, e o placar vai
  em blocos. O EMU1000 não renderiza SG6; para
  essa versão, use o MAME/MAME4droid ou hardware
  compatível.
- As fitas usam `-Cz--fast`; em hardware real
  pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

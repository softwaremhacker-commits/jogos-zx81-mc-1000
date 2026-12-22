# Sums? No Problem! — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 401 da frente ZX 81 - MC 1000. Conta não é
problema: o jogador prevê o que o `PRINT` do ZX81
mostra para cada expressão — respeitando a prioridade
dos operadores, os parênteses, a potência `**`, o
negativo, o decimal e a notação científica — entre
quatro cartões, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **“The
Blacksmiths Apprentice and the Rat”** (conto/fábula
clássica). Não foi localizada edição ZX81/TS1000
confirmada desse título — só o conto. Pela regra de
troca da frente, ele foi substituído por um programa
ZX81 confirmado ainda não convertido:

- **Sums? No Problem!**, capítulo 7 de **Robin
  Norman**, no livro **ZX81 BASIC Book** (Newnes,
  **1982**), páginas **18–21**;
- o corpo da edição confere a mecânica: `PRINT` de
  uma expressão faz o ZX81 trabalhar como calculadora
  e mostrar a resposta; os operadores são `+`, `-`,
  `*` (vezes), `/` (dividido) e `**` (potência, como
  em `2**3 = 8`); a prioridade é `**` primeiro, depois
  `*` e `/`, por último `+` e `-` — logo `2+3*4`
  vale 14, e não 20; parênteses mudam a ordem,
  inclusive aninhados, de dentro para fora; negativos
  e decimais valem (`7-12`, `125/48`); número grande
  ou pequeno demais sai em notação científica
  (`7E+13`, `7E-6`), que também pode ser digitada.

Anti-duplicado: slug `sums-no-problem`, título e fonte
livro+páginas 18–21 foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes sem hífen, com espaço e tudo junto — livres.
É distinto de **Simple Sums** e de **Sums and Fun for
Infants**, já convertidos de outras fontes. As irmãs
da 401 reivindicaram em paralelo
`tidy-up-your-programs`, `putting-in-data` e
`saving-programs-and-data`, sem colisão com este. A
pasta reservada `cogitado-blacksmiths-apprentice-rat/`
foi renomeada para `sums-no-problem/` só após
confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição,
com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/
  difícil), **B** alterna a cota (6 ou 10 contas),
  **H** abre a ajuda e **ENTER** começa no teclado.
  Começar pelo joystick 1 também é possível — quem
  começa escolhe o controle, sem misturar.
- Cada rodada gira por um dos **7 temas** do capítulo,
  em ciclo, com o tema no topo e a listagem de 4
  linhas (10–40): **prioridade** (`PRINT 3+4*5`, o `*`
  antes do `+`), **parênteses** (`PRINT (3+4)*5`),
  **potência** (`PRINT 4**2+3`), **negativo**
  (`PRINT 3-8`), **decimal** (`PRINT 7/2` = 3.5),
  **científica** (`PRINT 7*10**5` = `7E+5`, ou
  `PRINT 7/10**5` = `7E-5`) e **aninhado**
  (`PRINT ((3+4)*5)-4`, de dentro para fora). As
  linhas 20–30 trazem a dica do tema.
- **O/P/A/Z** (ou as direções do joystick 1) move o
  cursor `>` entre os **4 cartões** A–D em 2×2, com as
  respostas embaralhadas — os distratores são os erros
  clássicos (somar antes de multiplicar, esquecer a
  potência, trocar o sinal, errar o expoente). **M**
  (ou fogo) confirma. Erro ou tempo esgotado custa
  uma vida e mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e
  difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante,
  10 por acerto da sequência e 50 extras nos temas
  potência e científica. **Cota:** 6 contas (padrão)
  ou 10. São 3 vidas; na metade da cota ganha-se uma
  vida extra. Cumprir a cota dá bônus de 300 mais 100
  por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça,
  **T** volta ao título. **Q** é inerte no teclado,
  pois é o “baixo” do joystick 1.
- O placar mostra pontos, contas/cota e vidas; a
  linha de informação mostra rodada, tempo e sequência
  (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O capítulo do livro ensina a usar o ZX81 como
  calculadora; virou partida solo curta: prever a
  saída do `PRINT` entre 4 cartões, 7 temas girando,
  operandos sorteados, níveis, tempo, vidas, cota,
  pontos e bônus são acréscimos do padrão da frente.
  Do original vêm os operadores `+ - * / **`, a
  prioridade, os parênteses (inclusive aninhados),
  negativos, decimais e a notação científica `E`. As
  expressões de exemplo são novas e curtas para caber
  na tela, com glifos `*`, `(` e `)` desenhados na
  fonte 3×5 do conjunto.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/sums-no-problem.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva
BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com
`.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `sums-no-problem.wav` / `sums-no-problem.cas` | `sums-no-problem-basic.wav` / `sums-no-problem-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `sums-no-problem-mono.wav` / `sums-no-problem-mono.cas` | `sums-no-problem-mono-basic.wav` / `sums-no-problem-mono-basic.cas` |
| SG6 em blocos | `sums-no-problem-sg6.wav` / `sums-no-problem-sg6.cas` | `sums-no-problem-sg6-basic.wav` / `sums-no-problem-sg6-basic.cas` |

Na CG6, fundo azul, textos amarelos e destaques
vermelhos. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre
fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway,
  `-Cz--audio -Cz--fast`; modo de jogo (gaming mode)
  e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas
  (tema, listagem, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `sums-no-problem` | `$37E3` |
| `sums-no-problem-basic` | `$39C1` |
| `sums-no-problem-mono` | `$3806` |
| `sums-no-problem-mono-basic` | `$39E4` |
| `sums-no-problem-sg6` | `$3987` |
| `sums-no-problem-sg6-basic` | `$3B65` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto
  que lê tema e operandos, confere a fórmula da
  resposta certa por tema e que o cartão certo é essa
  resposta, move o cursor 2×2 nos quatro sentidos,
  confirma a resposta certa até fechar a cota de 6
  pelo teclado e um acerto pelo joystick 1, além de Q
  inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre
    branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode
  ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

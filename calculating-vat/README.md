# Calculating VAT — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 621 da frente ZX 81 - MC 1000, fila A.
A calculadora de VAT vira quiz: diante de uma conta com a taxa
padrão de 15%, escolhe-se, entre quatro cartões, a resposta
certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Brush Men / Apprentice Rat"**. Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **Calculating VAT**, type-in ZX81/Spectrum BASIC de **John Jameson**, revista ***ZX Computing***, edição de **outubro/novembro de 1982**, **p. 113**;
- o corpo da edição confere: na seção "Dratted vat", o programa calcula o VAT com taxa padrão de **15 por cento** — se a taxa não for 15, entra-se a taxa antes —, pergunta quanto custa um item e mostra a tabela **COST / VAT / COST+VAT** (o `SCROLL` da listagem é do ZX81) — não é só de Spectrum nem de ZX80.

Anti-duplicado: slug `calculating-vat`, título, variante sem hífen (`calculatingvat`) e fonte revista+edição+página (ZX Computing, outubro/novembro de 1982, p. 113) foram conferidos nos três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e em todas as pastas `sequencia-*/`, incluindo as pastas já reservadas nas sequências 621 e 622 do lote — livres. O **VAT** já convertido é outro programa (Home Computing Weekly, autor e fonte distintos), e o outro programa da mesma página, **Area Calculator**, também já foi convertido, com título distinto. A pasta reservada `cogitado-brushmen-apprentice-rat/` foi renomeada para `calculating-vat/` imediatamente após a escolha do substituto, e as sequências 621 e 622 foram reconferidas logo após renomear e antes de finalizar — sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 contas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 contas**, em ciclo, com a taxa de 15%: **TAXA?** (a taxa padrão é 15PC), **VAT100?** (VAT de 100 é 15), **TOT100?** (total de 100 é 115), **VAT200?** (VAT de 200 é 30), **TOT40?** (total de 40 é 46), **VAT60?** (VAT de 60 é 9) e **MUDA?** (se a taxa não é 15, ela ENTRA antes).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria conta; **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de cálculo de VAT; virou partida solo curta: quiz de 4 cartões sobre as 7 contas com a taxa de 15%, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os do artigo (taxa padrão de 15%; taxa diferente entra antes; custo de um item; tabela COST / VAT / COST+VAT).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente; o sinal de porcentagem vira `PC` por falta de glifo na fonte do jogo.

## Versões e fitas

O mesmo fonte C (`src/calculating-vat.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `calculating-vat.wav` / `.cas` | `calculating-vat-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `calculating-vat-mono.wav` / `.cas` | `calculating-vat-mono-basic.wav` / `.cas` |
| SG6 em blocos | `calculating-vat-sg6.wav` / `.cas` | `calculating-vat-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (conta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `calculating-vat` | `$349A` |
| `calculating-vat-basic` | `$3678` |
| `calculating-vat-mono` | `$34BD` |
| `calculating-vat-mono-basic` | `$369B` |
| `calculating-vat-sg6` | `$363E` |
| `calculating-vat-sg6-basic` | `$381C` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a conta da memória, confere a resposta certa do VAT, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

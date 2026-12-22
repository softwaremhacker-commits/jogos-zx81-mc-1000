# A Small Business Payroll Program — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 592 da frente ZX 81 - MC 1000, fila A.
O programa de folha de pagamento de uma pequena empresa vira partida curta: diante de uma conta da folha (horas da semana, bruto, desconto, líquido, custo do empregador), escolhe-se, entre quatro cartões, o valor certo, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Summitmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **A Small Business Payroll Program**, type-in ZX81/TS1000 de **Pattison**, revista **SYNC**, **vol. 3, n. 2**, **março/abril de 1983**, **pp. 28, 30–33**: folha de pagamento para até **35 empregados**; entram nome, salário por hora, estado civil, isenções e situação; a cada período entram as horas de cada semana e o programa mostra, por empregado, o **bruto**, os **descontos itemizados** (SDI por hora, FICA, aposentadoria do empregado, imposto retido) e o **líquido**, além do **resumo da folha** e da **lista de custo do empregador** (bruto mais benefícios como seguro-saúde, aposentadoria e acidente de trabalho);
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `a-small-business-payroll-program`, título e fonte revista+edição+páginas (SYNC vol. 3 n. 2, pp. 28, 30–33) foram conferidos nos três catálogos (`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e em todas as pastas `sequencia-*/` das três faixas paralelas, incluindo variantes com e sem hífen (`asmallbusinesspayrollprogram`, `small-business-payroll`, `payroll-program` — nenhuma ocorrência como título convertido) e as pastas paralelas das sequências 591 e 592 — livres. A pasta reservada `cogitado-summitmen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as regras e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 contas**, em ciclo: **HORAS?** (38+40+36+40 = 154H), **BRUTO?** (154 horas a $10/h = $1540), **DESCONTO?** (20% de $800 = $160), **LIQUIDO?** ($800 − $160 = $640), **CUSTO?** ($800 + $120 de benefícios = $920), **TOTAL?** ($640 + $520 = $1160) e **LIMITE?** (lista até 35 empregados).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos (soma errada, líquido no lugar do desconto, custo sem benefício); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência (LIQUIDO? e TOTAL? valem 50 a mais). **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O utilitário original cadastra empregados e imprime a folha; virou partida solo curta: quiz de 4 cartões sobre as 7 contas acima, com valores redondos de exemplo (desconto único de 20% no lugar das tabelas SDI/FICA/imposto do original), distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema, o título, o limite de 35 empregados e o roteiro horas → bruto → descontos → líquido → custo do empregador.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/a-small-business-payroll-program.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `a-small-business-payroll-program.wav` / `.cas` | `a-small-business-payroll-program-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `a-small-business-payroll-program-mono.wav` / `.cas` | `a-small-business-payroll-program-mono-basic.wav` / `.cas` |
| SG6 em blocos | `a-small-business-payroll-program-sg6.wav` / `.cas` | `a-small-business-payroll-program-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (conta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `a-small-business-payroll-program` | `$3542` |
| `a-small-business-payroll-program-basic` | `$3720` |
| `a-small-business-payroll-program-mono` | `$3565` |
| `a-small-business-payroll-program-mono-basic` | `$3743` |
| `a-small-business-payroll-program-sg6` | `$36E6` |
| `a-small-business-payroll-program-sg6-basic` | `$38C4` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a conta da memória, confere o valor certo, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

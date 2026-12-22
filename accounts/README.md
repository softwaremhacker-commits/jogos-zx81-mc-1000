# Accounts — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 356 da frente ZX 81 - MC 1000. Cinco contas
bancárias com saldo vivo: a cada lançamento, some o crédito
ou subtraia o débito e escolha o novo saldo certo entre
quatro cartões, antes que o fiscal roube seu tempo.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Jackdaw and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um type-in
ZX81 confirmado ainda não convertido:

- **Accounts** (Bank Account), type-in **ZX81** de
  **Professor Salaman** (Cardiff);
- revista ***ZX Computing***, edição de
  **outubro/novembro de 1983**, página **29**, seção
  ZX81 Business;
- o corpo da edição confere a mecânica: programa de conta
  bancária com cinco contas (corrente dele, corrente dela,
  depósito, building society e ações), lançamentos com
  data, crédito ou débito e valor, e o novo total de cada
  conta calculado a cada entrada.

Anti-duplicado: slug `accounts`, título e fonte
revista+edição+página foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres. Domestic
Accounts Program, Bank Statement e VAT já convertidos são
outros programas, de outras fontes. A pasta reservada
`cogitado-jackdaw-dog/` foi renomeada para `accounts/` só
após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do corpo da edição, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 acertos), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada rodada mostra uma das **5 contas** com o saldo
  atual (corrente ele 420, corrente ela 365, depósito 800,
  poupança 650 e ações 520 no início) e um lançamento:
  descrição (salário, juros, dividendo, venda, reembolso e
  depósito nos créditos; aluguel, mercado, luz, cheque,
  imposto e tarifa nos débitos), sinal e valor. Os saldos
  **persistem** entre rodadas: o lançamento é postado na
  conta de qualquer jeito, como no original.
- **O/P** e **A/Z** movem o cursor entre os **4 cartões**
  com o novo saldo (um certo, três errados: sinal trocado
  e desvios para cima/baixo) e **M** (ou fogo) confirma.
  No joystick 1, as direções e o fogo fazem o mesmo.
- **Nível A:** fácil com valores redondos de 10 a 90 e
  30 s por lançamento; normal com valores de 15 a 194 e
  25 s; difícil com valores de 37 a 486, desvios curtos
  (1 ou 10) e 20 s. Débito nunca estoura o saldo da conta.
- O **fiscal** cruza o topo de tempos em tempos e, ao
  chegar ao cofre, rouba **5 s** do relógio. Acerto vale
  50 + 25 por nível + segundos restantes; erro ou tempo
  esgotado custa uma vida e mostra o saldo certo.
- **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, acertos/cota, vidas e tempo; as
  linhas de informação mostram conta e saldo
  (`CORR ELE 420`) e o lançamento (`LUZ -60`).

## Adaptações declaradas

- O utilitário original virou partida solo curta: cartões
  de novo saldo, descrições de lançamento, saldos iniciais
  fixos, fiscal que rouba tempo, níveis, tempo por
  lançamento, pontos, vidas, cota e bônus são acréscimos
  do padrão da frente. Do original vêm as cinco contas, o
  lançamento de crédito/débito com valor e o novo total
  calculado e postado a cada entrada. A building society
  virou **poupança** e as correntes dele/dela aparecem
  abreviadas (`CORR ELE`/`CORR ELA`) para caber na tela.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/accounts.c`) gera três versões, cada
uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6
builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `accounts.wav` / `accounts.cas` | `accounts-basic.wav` / `accounts-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `accounts-mono.wav` / `accounts-mono.cas` | `accounts-mono-basic.wav` / `accounts-mono-basic.cas` |
| SG6 em blocos | `accounts-sg6.wav` / `accounts-sg6.cas` | `accounts-sg6-basic.wav` / `accounts-sg6-basic.cas` |

Na CG6, céu azul, fachada do banco, pilhas de moedas e
textos amarelos, telhado e porta vermelhos, gramado verde.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o placar
também em blocos (dígitos 3×3 próprios para o saldo ficar
legível).

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador
  7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena
  20×10 são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `accounts` | `$356A` |
| `accounts-basic` | `$3748` |
| `accounts-mono` | `$34F9` |
| `accounts-mono-basic` | `$36D7` |
| `accounts-sg6` | `$359A` |
| `accounts-sg6-basic` | `$3778` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  confere a aritmética do novo saldo (saldo ± valor),
  cartão certo igual ao novo saldo, cartões distintos e
  lançamento postado na conta, além de fiscal roubando
  tempo, erro, metade com vida extra, cota pelo teclado,
  tempo esgotado, pausa, cota 10, nível difícil e acerto e
  derrota pelo joystick 1:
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

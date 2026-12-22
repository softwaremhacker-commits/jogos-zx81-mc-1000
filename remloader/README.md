# REMloader — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 581 da frente ZX 81 - MC 1000. Código de máquina no ZX81 vai bem dentro de um REM no início do BASIC, mas digitar REMs longos é duro nos dedos e nos olhos: a rotina de 96 bytes do REMloader entrega um REM de qualquer tamanho. Aqui você monta o procedimento escolhendo, entre quatro cartões, o passo certo de cada etapa — linhas 1, 2, 3 e 15, os 96 pontos, o POKE e o SAVE final.

## Origem e troca declarada

O cogitado reservado da sequência era **"Ilwacomen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **REMloader**, type-in **ZX81** de **L F W Rowe**, revista ***Popular Computing Weekly***, vol. 1, n. 9, **17 de junho de 1982**, página **15** (seção Open Forum);
- o corpo da edição confere: o cabeçalho diz "on ZX81"; o texto explica que o melhor lugar para o código de máquina é um REM no início do BASIC, seguro contra sobrescrita e fácil de salvar e carregar, mas que digitar REMs longos e não perder a conta é muito difícil; a rotina, de apenas **96 bytes**, entrega um REM de qualquer comprimento, sem limite além da RAM disponível. O procedimento: digitar na **linha 1** um REM de **96 pontos** (ou outro caractere), entrar a parte em BASIC deixando a **linha 2 livre** — é onde o REM novo surge —, manter o **REM solitário da linha 3** como segurança, nunca apagá-lo (sem ele, a tela pode entrar em loop sem fim se o REM da linha 2 for maior que a tela), digitar na **linha 15** o loader de código de máquina preferido e fazer POKE dos códigos nos 96 bytes da linha 1; no fim, **SAVE** de tudo. É material do ZX81, não de Spectrum nem de ZX80. Na mesma edição, Quote Unquote (p. 16) e Pontoon (p. 13) já foram convertidos e são outros itens.

Anti-duplicado: slug `remloader`, variantes `rem-loader` e "rem loader", título e fonte revista+edição+página foram conferidos nos três catálogos (principal, faixa B e faixa C), em `repo/` e em todas as pastas `sequencia-*/` das três faixas — livres (REM Statements, The 'REM' Command Routine, The 'REM' Token e The 'REM' Token Section são outros itens). A pasta reservada `cogitado-ilwacomen-apprentice-rat/` foi renomeada para `remloader/` logo ao decidir o substituto, e as pastas de `sequencia-581/` e `sequencia-582/` foram reconferidas antes de finalizar, sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do corpo da edição, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada sorteia uma de **14 perguntas** sobre o procedimento do REMloader (onde vai o código, tamanho da rotina, o que tem na linha 1, a linha 2 livre, onde surge o REM novo, o REM solitário da linha 3, o que nunca fazer com ele, o loop da tela, a linha 15 do loader, os POKEs nos 96 bytes, o limite do REM, o SAVE final, o comprimento N e o byte baixo em 16514), mostrada em duas linhas, com **4 cartões** de respostas candidatas em ordem girada.
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` pela lista de cartões, um passo por toque; **M** (ou fogo) escolhe o cartão. Escolha errada marca o cartão com **X** e conta uma tentativa. **3 erros na mesma pergunta** ou o fim do tempo custam uma vida, e a mensagem mostra a resposta certa.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 2 por segundo restante, menos 15 por tentativa, com 50 extras se acertar de primeira. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e tentativas da rodada (`ROD2 T19 TENT1`).

## Adaptações declaradas

- O original é um utilitário type-in, não um jogo; aqui o procedimento vira quiz solo de 4 cartões sobre 14 perguntas tiradas do texto da revista. Do original vêm o título, a rotina de 96 bytes, o REM de qualquer tamanho sem limite além da RAM, as linhas 1 (96 pontos), 2 (livre, onde o REM surge), 3 (REM solitário de segurança, nunca apagar) e 15 (loader com POKE nos 96 bytes), a pergunta pelo comprimento N, o POKE em 16514 e o SAVE final.
- Níveis de tempo, 3 erros por vida, vidas, cota, pontos e bônus são do padrão da frente.
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/remloader.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `remloader.wav` / `.cas` | `remloader-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `remloader-mono.wav` / `.cas` | `remloader-mono-basic.wav` / `.cas` |
| SG6 em blocos | `remloader-sg6.wav` / `.cas` | `remloader-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `remloader` | `$350B` |
| `remloader-basic` | `$36E9` |
| `remloader-mono` | `$3531` |
| `remloader-mono-basic` | `$370F` |
| `remloader-sg6` | `$36AF` |
| `remloader-sg6-basic` | `$388D` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta e os cartões da memória, confere pergunta/dica e cartões distintos com resposta única, erra e confere o X e a tentativa contada, move o cursor nos quatro sentidos, acerta até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por 3 erros em cada pergunta:
  - CG6: **95/95**;
  - RG6: **96/96** (checagem extra preto sobre branco);
  - SG6: **95/95**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

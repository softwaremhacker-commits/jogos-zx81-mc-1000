# Checkbook Management — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 541 da frente ZX 81 - MC 1000.
Os dois programas de talão de cheques do ZX81 viram quiz: diante de uma pergunta sobre os códigos de débito e crédito, o número do cheque, as transações na tela, a RAM de cada programa, a ROM exigida e a economia dos tokens, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Newportmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **Checkbook Management**, type-in ZX81 de **George Repicky**, revista ***SYNC***, **vol. 3, nº 1**, edição de **janeiro/fevereiro de 1983**, **pp. 27-28**;
- o corpo da edição confere: são dois programas BASIC de talão de cheques para o ZX81 (atualizar o saldo e conferir o extrato), cada um exigindo a ROM de 8K e cabendo em 1K de RAM, não de Spectrum nem de ZX80.

Anti-duplicado: slug `checkbook-management`, título e fonte revista+edição+página (SYNC, vol. 3, nº 1, janeiro/fevereiro de 1983, pp. 27-28) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes e as pastas paralelas da sequência 541 — livres. É distinto de **Checkbook Balance**, outro título e outra fonte (livro de Tim Hartnell), já convertido. A pasta reservada `cogitado-newportmen-apprentice-rat/` foi renomeada para `checkbook-management/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre o talão de cheques: **DEBITO?** (código 0), **CREDITO?** (código 1), **CHEQUE?** (o cheque entra pelo seu número), **TELA?** (a tela guarda 11 transações), **RAM?** (cada programa cabe em 1K de RAM), **ROM?** (a ROM exigida é a de 8K) e **TOKENS?** (os tokens economizam 17 bytes na linha 260).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (códigos 1/2/9 e 0/2/9, valor/data/banco, 8/16/24 transações, 2K/8K/16K de RAM, ROM de 4K/16K/1K, 7/27/70 bytes); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de talão de cheques; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas do talão, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os dos programas (código 0 débito; código 1 crédito; cheque pelo número; 11 transações na tela; 1K de RAM cada; ROM de 8K; 17 bytes economizados com tokens na linha 260).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/checkbook-management.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `checkbook-management.wav` / `.cas` | `checkbook-management-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `checkbook-management-mono.wav` / `.cas` | `checkbook-management-mono-basic.wav` / `.cas` |
| SG6 em blocos | `checkbook-management-sg6.wav` / `.cas` | `checkbook-management-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `checkbook-management` | `$34F4` |
| `checkbook-management-basic` | `$36D2` |
| `checkbook-management-mono` | `$3517` |
| `checkbook-management-mono-basic` | `$36F5` |
| `checkbook-management-sg6` | `$3698` |
| `checkbook-management-sg6-basic` | `$3876` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa do talão de cheques, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

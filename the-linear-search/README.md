# The Linear Search — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 541 da frente ZX 81 - MC 1000.
O programa de arquivos com busca linear do ZX81 vira quiz: diante de uma pergunta sobre o bloco de dados de 13000 bytes, a linha REM dos dados, a busca em linguagem de máquina, o tempo de varredura, a linha REM da palavra de busca, o endereço da rotina MC SEARCH e as linhas de um arquivo novo, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Reedsportmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título; é conto/fábula clássica. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **The Linear Search**, type-in ZX81/TS1000, revista ***SYNC***, **vol. 3, nº 6**, edição de **novembro/dezembro de 1983**, **pp. 72–82**;
- o corpo da edição confere: é programa de armazenamento e recuperação de arquivos para ZX81/TS1000, com bloco de dados de 13000 bytes numa linha REM (linha 11), palavra de busca na linha REM 1 e rotina de busca em linguagem de máquina (MC SEARCH, a partir de 16552) que varre os 13000 bytes em menos de um segundo; arquivo novo entra em 4 linhas. Não é de Spectrum nem de ZX80.

Anti-duplicado: slug `the-linear-search`, variante `linear-search`, título e fonte revista+edição+páginas (SYNC, vol. 3, nº 6, novembro/dezembro de 1983, pp. 72–82) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo as pastas paralelas da sequência 541 — livres. A pasta reservada `cogitado-reedsportmen-apprentice-rat/` foi renomeada para `the-linear-search/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre a busca linear: **TAMANHO?** (o bloco de dados tem 13000 bytes), **ONDE?** (os dados ficam na linha REM 11), **LINGUA?** (a busca roda em linguagem de máquina), **TEMPO?** (varre tudo em menos de 1 segundo), **COMANDO?** (a palavra de busca vai na linha REM 1), **ROTINA?** (MC SEARCH começa em 16552) e **ARQUIVO?** (arquivo novo tem 4 linhas).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (1000/32000/659 bytes, REM 1/REM 5/tela, BASIC/FORTH/PASCAL, 1 minuto/7 minutos/1 hora, REM 5/REM 11/tela, 16507/16658/16396, 2/8/32 linhas); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário de arquivos; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da busca linear, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os do programa (13000 bytes; dados na REM 11; busca em linguagem de máquina; menos de 1 segundo; palavra de busca na REM 1; MC SEARCH em 16552; arquivo novo em 4 linhas).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/the-linear-search.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `the-linear-search.wav` / `.cas` | `the-linear-search-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `the-linear-search-mono.wav` / `.cas` | `the-linear-search-mono-basic.wav` / `.cas` |
| SG6 em blocos | `the-linear-search-sg6.wav` / `.cas` | `the-linear-search-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `the-linear-search` | `$354A` |
| `the-linear-search-basic` | `$3728` |
| `the-linear-search-mono` | `$356D` |
| `the-linear-search-mono-basic` | `$374B` |
| `the-linear-search-sg6` | `$36EE` |
| `the-linear-search-sg6-basic` | `$38CC` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da busca linear, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

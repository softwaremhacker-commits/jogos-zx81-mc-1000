# Notes on the System Variables — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 500 da frente ZX 81 - MC 1000.
As notas sobre as variáveis de sistema da ROM do ZX81 viram quiz: diante de uma pergunta sobre o endereço de uma variável de sistema na RAM, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"The Bradawlmen Apprentice and the Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — é conto/fábula clássica, sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Notes on the System Variables**, pp. **28–29** da **Parte A (0000H–0F54H)** de **The Complete Timex TS1000/Sinclair ZX81 ROM Disassembly**, de **Ian Logan** e **Frank O'Hara** (Melbourne House, **1982**): notas sobre as variáveis de sistema na RAM — **ERR-NR** em **4000**, **RAMTOP** em **4004**, **D-FILE** em **400C**, **VARS** em **4010**, **E-LINE** em **4014**, **FRAMES** em **4034** e **CDFLAG** em **403B**;
- o sumário e o corpo da edição conferem: a Parte A lista "Notes on the SYSTEM VARIABLES" nas pp. 28–29, após os literais RST 0028 e antes do índice, e os endereços acima são os das variáveis de sistema do ZX81/TS1000. É material do ZX81/TS1000, não de Spectrum nem de ZX80.
- O primeiro candidato, The 'Flow Diagram' for Part A, foi abandonado por colisão com pasta paralela na sequência 500, conforme o brief.

Anti-duplicado: slug `notes-on-the-system-variables`, título e fonte livro+ano+parte+páginas+seção foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen e as pastas paralelas da sequência 500 — livres (distinto de `system-variables`, capítulo do manual ZX81 BASIC Programming, e das demais seções do Logan já convertidas). A pasta reservada `cogitado-bradawlmen-apprentice-rat/` foi renomeada para `notes-on-the-system-variables/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas da seção: **ERR-NR?** (fica em 4000), **RAMTOP?** (4004), **D-FILE?** (400C), **VARS?** (4010), **E-LINE?** (4014), **FRAMES?** (4034) e **CDFLAG?** (403B).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos da própria tabela (4001/4002/4004, 4002/4006/4007, 400A/400E/4010, 400E/4012/4014, 4012/4016/4018, 4032/4036/4038, 4039/403C/405D); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante, 10 por acerto da sequência e 50 extras nas perguntas de VARS e FRAMES. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- A seção original é texto de referência da desmontagem da ROM; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da seção Notes on the System Variables, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Da seção vêm o tema, o título e os fatos (ERR-NR 4000, RAMTOP 4004, D-FILE 400C, VARS 4010, E-LINE 4014, FRAMES 4034, CDFLAG 403B).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/notes-on-the-system-variables.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `notes-on-the-system-variables.wav` / `.cas` | `notes-on-the-system-variables-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `notes-on-the-system-variables-mono.wav` / `.cas` | `notes-on-the-system-variables-mono-basic.wav` / `.cas` |
| SG6 em blocos | `notes-on-the-system-variables-sg6.wav` / `.cas` | `notes-on-the-system-variables-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `notes-on-the-system-variables` | `$348D` |
| `notes-on-the-system-variables-basic` | `$366B` |
| `notes-on-the-system-variables-mono` | `$34B0` |
| `notes-on-the-system-variables-mono-basic` | `$368E` |
| `notes-on-the-system-variables-sg6` | `$3631` |
| `notes-on-the-system-variables-sg6-basic` | `$380F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da seção, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

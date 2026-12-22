# Making Backups for Machine Language Tapes — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 564 da frente ZX 81 - MC 1000.
Copiar a fita de um programa em linguagem de máquina que carrega acima do RAMTOP e ignora o SAVE vira quiz: diante de uma pergunta sobre os bytes do RAMTOP, o valor normal com 16K, o RAMTOP após POKE 16389,124, quantos bytes isso protege, o RAMTOP com 100/125, quantos bytes protege e o que a cópia para a segunda fita pede, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Umatillamen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Making Backups for Machine Language Tapes**, type-in ZX81 de **Jack Ryan**, revista **SYNC vol. 3 n. 1**, **janeiro/fevereiro de 1983**, **p. 40**: no corpo da edição, utilitários em linguagem de máquina carregados acima do RAMTOP ignoram os comandos SAVE; há dois métodos de cópia — para uma segunda fita (com o ALC, controle automático de nível, desligado) ou com o PEEK e o POKE do ZX81; o endereço do RAMTOP fica nos bytes **16388/16389**, normalmente **32768** com 16K (bytes 0 e 128); **POKE 16389,124** baixa o RAMTOP para **31744** e protege **1024** bytes; **100/125** dá **32100** e protege **668** bytes;
- o corpo da edição confere: é material do ZX81, não de Spectrum nem de ZX80.

Anti-duplicado: slug `making-backups-for-machine-language-tapes`, título e fonte revista+edição+página (SYNC vol. 3 n. 1, p. 40) foram conferidos nos três catálogos, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`making-backups`, `makingbackups` — nenhuma ocorrência como título convertido) e as pastas paralelas da sequência 564 — livres. A pasta reservada `cogitado-umatillamen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, tiradas do artigo: **RAMTOP?** (bytes em 16388), **NORMAL?** (32768 com 16K), **POKE124?** (RAMTOP 31744), **PROTEGE?** (1024 bytes), **100/125?** (RAMTOP 32100), **PROTEGE?** (668 bytes) e **COPIA?** (segunda fita pede ALC OFF).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio artigo (16386/16390/16400, 31744/17408/16384, 32100/32768/31244, 668/2048/512, 31744/32768/32000, 1024/768/600, ALC ON/VOL MAX/VOL MIN); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O artigo original é um utilitário de cópia de fitas; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas de Making Backups for Machine Language Tapes, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do artigo vêm o tema, o título e os fatos (RAMTOP em 16388/16389, normal 32768, POKE 124 → 31744 protegendo 1024, 100/125 → 32100 protegendo 668, cópia com ALC desligado, SYNC vol. 3 n. 1, p. 40).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/making-backups-for-machine-language-tapes.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `making-backups-for-machine-language-tapes.wav` / `.cas` | `making-backups-for-machine-language-tapes-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `making-backups-for-machine-language-tapes-mono.wav` / `.cas` | `making-backups-for-machine-language-tapes-mono-basic.wav` / `.cas` |
| SG6 em blocos | `making-backups-for-machine-language-tapes-sg6.wav` / `.cas` | `making-backups-for-machine-language-tapes-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `making-backups-for-machine-language-tapes` | `$34BE` |
| `making-backups-for-machine-language-tapes-basic` | `$369C` |
| `making-backups-for-machine-language-tapes-mono` | `$34E1` |
| `making-backups-for-machine-language-tapes-mono-basic` | `$36BF` |
| `making-backups-for-machine-language-tapes-sg6` | `$3662` |
| `making-backups-for-machine-language-tapes-sg6-basic` | `$3840` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa do artigo, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

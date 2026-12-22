# Quadratic Formulae — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 571 da frente ZX 81 - MC 1000.
A fórmula quadrática vira quiz: diante de uma pergunta sobre o delta, o denominador da raiz, a soma e o produto das raízes e os casos-limite, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Westonmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **"Quadratic Formulae"**, type-in ZX81 1K de **Julian Clamp**, seção **The 1K Corral**, revista ***ZX Computing***, edição de **outubro/novembro de 1983**, **p. 47**;
- o corpo da edição confere: The 1K Corral é a seção de programas de 1K para o ZX81 daquela edição (a mesma página traz outros type-ins 1K ZX81 da seção), não de Spectrum nem de ZX80.

Anti-duplicado: slug `quadratic-formulae`, título, variantes (`quadratic`, `formulae`, com e sem hífen) e fonte revista+seção+edição+página (ZX Computing, The 1K Corral, outubro/novembro de 1983, p. 47) foram conferidos nos três catálogos, em `repo/` e em todas as pastas `sequencia-*/` das três faixas, incluindo as pastas paralelas da sequência 571 — livres. `quadratic-equations/` já convertido é outro título, de outra fonte (Sinclair Programs, setembro/outubro de 1982, p. 24). A pasta reservada `cogitado-westonmen-apprentice-rat/` foi renomeada para `quadratic-formulae/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre a fórmula quadrática: **DELTA?** (o delta de ax2+bx+c=0 é `B2-4AC`), **RAIZ?** (a fórmula da raiz divide por `2A`), **SOMA?** (a soma das raízes vale `-B/A`), **PROD?** (o produto das raízes vale `C/A`), **DELTA0?** (delta zero dá `1` raiz real), **DELTA-?** (delta negativo dá `NENHUMA` raiz real) e **A=0?** (com a=0 a curva vira `RETA`).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (sinais trocados do delta, da soma e do produto, denominadores vizinhos, contagens de raízes); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um utilitário 1K de cálculo das raízes pela fórmula quadrática; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da fórmula, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os da fórmula (delta b2-4ac; raiz divide por 2a; soma -b/a; produto c/a; delta zero uma raiz; delta negativo nenhuma raiz real; a=0 vira reta).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/quadratic-formulae.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `quadratic-formulae.wav` / `.cas` | `quadratic-formulae-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `quadratic-formulae-mono.wav` / `.cas` | `quadratic-formulae-mono-basic.wav` / `.cas` |
| SG6 em blocos | `quadratic-formulae-sg6.wav` / `.cas` | `quadratic-formulae-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `quadratic-formulae` | `$3505` |
| `quadratic-formulae-basic` | `$36E3` |
| `quadratic-formulae-mono` | `$3528` |
| `quadratic-formulae-mono-basic` | `$3706` |
| `quadratic-formulae-sg6` | `$36A9` |
| `quadratic-formulae-sg6-basic` | `$3887` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da fórmula quadrática, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

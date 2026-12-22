# Adding Feet and Inches — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 538 da frente ZX 81 - MC 1000.
O programa de somar dimensões em pés, polegadas e oitavos vira partida curta: diante de uma soma (P = pés, número depois do P = polegadas), escolhe-se, entre quatro cartões, o total certo, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Chetcomen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um título ZX81 confirmado ainda não convertido:

- **Adding Feet and Inches**, type-in ZX81/TS1000 da revista **SYNC**, **vol. 3, n. 2**, **março/abril de 1983**, **pp. 14 e 16**: programa que soma dimensões em pés, polegadas e oitavos (frações de dezesseis avos fora); 12 polegadas ou mais viram pés e polegadas (16 pol = 1 pé e 4 pol); a entrada separa pés de polegadas com ponto e a fração vai sem hífen nem barra (5-1/2 pol vira `.512`; `.14` vale 1/4 pol); **M** na frente subtrai; ENTER mostra o total com asterisco e **C** limpa;
- o corpo da edição confere: é material do ZX81/TS1000, não de Spectrum nem de ZX80.

Anti-duplicado: slug `adding-feet-and-inches`, título e fonte revista+edição+páginas (SYNC vol. 3 n. 2, pp. 14 e 16) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`addingfeetandinches`, `feet-and-inches` — nenhuma ocorrência como título convertido) e as pastas paralelas da sequência 538 — livres. A pasta reservada `cogitado-chetcomen-apprentice-rat/` foi renomeada para o slug final só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as regras e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 somas**, em ciclo: **SOMA?** (3P4 + 1P9 = 5P1), **FRACAO?** (2P7 1/2 + 1P5 1/2 = 4P1), **CONVERTE?** (16 pol = 1P4), **VIRA PE?** (5P11 + 0P3 = 6P2), **OITAVOS?** (1P7 3/8 + 0P5 5/8 = 2P1), **TIRA?** (4P2 − 1P6 = 2P8) e **CODIGO?** (`.512` vale 5-1/2 pol).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos (pé a menos, polegada a mais/menos, total sem virar pé); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O utilitário original soma dimensões digitadas; virou partida solo curta: quiz de 4 cartões sobre as 7 somas acima, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema, o título e as regras (12 pol = 1 pé, oitavos, código `.512`, M subtrai).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/adding-feet-and-inches.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `adding-feet-and-inches.wav` / `.cas` | `adding-feet-and-inches-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `adding-feet-and-inches-mono.wav` / `.cas` | `adding-feet-and-inches-mono-basic.wav` / `.cas` |
| SG6 em blocos | `adding-feet-and-inches-sg6.wav` / `.cas` | `adding-feet-and-inches-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (soma, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `adding-feet-and-inches` | `$34C9` |
| `adding-feet-and-inches-basic` | `$36A7` |
| `adding-feet-and-inches-mono` | `$34EC` |
| `adding-feet-and-inches-mono-basic` | `$36CA` |
| `adding-feet-and-inches-sg6` | `$366D` |
| `adding-feet-and-inches-sg6-basic` | `$384B` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a soma da memória, confere o total certo, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

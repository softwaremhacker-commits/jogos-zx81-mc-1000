# Union Jack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 538 da frente ZX 81 - MC 1000.
O programinha de 1K que desenha a bandeira britânica no ZX81 vira quiz: diante de uma pergunta sobre a cor do fundo, as três cruzes que a compõem, o país sem cruz, o ano da forma atual e o total de cruzes, escolhe-se, entre quatro cartões, a resposta certa, antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era **"Winchuckmen Apprentice Rat"** (série Apprentice Rat). Não foi localizada edição ZX81/TS1000 confirmada desse título nas buscas — sem jogo ZX81 localizado com esse título. Pela regra de troca da frente, ele foi substituído por um type-in ZX81 confirmado ainda não convertido:

- **Union Jack**, type-in ZX81 de **D. Ibrahim**, seção **The 1K Corral**, revista ***ZX Computing***, edição de **abril/maio de 1984**, **p. 91**;
- o corpo da edição confere: é programa de 1K para o ZX81 (a coluna The 1K Corral é de programas ZX81 de 1K), não de Spectrum nem de ZX80 — diferente de candidatos descartados na conferência do corpo, como Tourist Trap (ZX80 na ZX Computing do verão de 1982; a outra, de 1983, é Spectrum 48K) e Wise Moves (Spectrum no corpo, apesar do sumário).

Anti-duplicado: slug `union-jack`, título e fonte revista+edição+página (ZX Computing, abril/maio de 1984, p. 91) foram conferidos no catálogo, em `repo/` e em todas as pastas `sequencia-*/`, incluindo variantes com e sem hífen (`unionjack` — nenhuma ocorrência como título convertido) e as pastas paralelas da sequência 538 — livres. Candidatos descartados: Tourist Trap e Wise Moves (não são ZX81 no corpo da edição), Anagrams (já convertido como Anagram e Anagrams Against the Clock), 3-Dimensional Cubes (já convertido como Three-Dimensional Cubes), Helicopter e House Name File (variantes já convertidas Helicopter Landing e House Names), SPRF (dentro da matéria Delving Numerically Deeper, já convertida) e Satellite/Smaug's Lair/Smugglers (variantes já convertidas Enemy Satellites, Smaug e Smugglers Bold). A pasta reservada `cogitado-winchuckmen-apprentice-rat/` foi renomeada para `union-jack/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi recriada a partir do título e da descrição pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil), **B** alterna a cota (6 ou 10 acertos), **H** abre a ajuda com as 7 perguntas e **ENTER** começa no teclado. Começar pelo joystick 1 também é possível — quem começa escolhe o controle, sem misturar.
- Cada rodada gira por uma das **7 perguntas**, em ciclo, sobre a bandeira: **FUNDO?** (fundo azul), **RETA?** (cruz reta vermelha de São Jorge, da Inglaterra), **DIAG.BR?** (diagonal branca de Santo André, da Escócia), **DIAG.VM?** (diagonal vermelha de São Patrício, da Irlanda), **SEM CRUZ?** (Gales não tem cruz na bandeira), **ANO?** (forma atual desde 1801) e **CRUZES?** (3 cruzes ao todo).
- **O/P/A/Z** (ou as direções do joystick 1) move o cursor `>` entre os **4 cartões** em 2×2, com a resposta embaralhada e distratores vizinhos do próprio tema (verde/preto/cinza, André/Patrício/Davi, Jorge/Patrício/Davi, Jorge/André/Davi, Escócia/Irlanda/Inglaterra, 1606/1707/1922, 2/4/5 cruzes); **M** (ou fogo) confirma. Erro ou tempo esgotado custa uma vida, e a mensagem mostra o valor certo.
- **Nível:** fácil dá 20 s por rodada, normal 15 s e difícil 10 s.
- Acerto vale 100 pontos, mais 5 por segundo restante e 10 por acerto da sequência. **Cota:** 6 acertos (padrão) ou 10. São 3 vidas; na metade da cota ganha-se uma vida extra. Cumprir a cota dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T** volta ao título. **Q** é inerte no teclado, pois é o "baixo" do joystick 1.
- O placar mostra pontos, acertos/cota e vidas; a linha de informação mostra rodada, tempo e sequência (`ROD2 T19 SEQ1`).

## Adaptações declaradas

- O original é um desenho da bandeira em 1K; virou partida solo curta: quiz de 4 cartões sobre as 7 perguntas da bandeira, com distratores vizinhos, níveis, tempo, vidas, cota, pontos e bônus do padrão da frente. Do original vêm o tema e o título; os fatos são os da bandeira (fundo azul; cruz reta vermelha de São Jorge; diagonal branca de Santo André; diagonal vermelha de São Patrício; Gales sem cruz; forma atual de 1801; 3 cruzes ao todo).
- Controles do MC-1000 (O/P/A/Z e M, ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/union-jack.c`) gera três versões, cada uma com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `union-jack.wav` / `.cas` | `union-jack-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `union-jack-mono.wav` / `.cas` | `union-jack-mono-basic.wav` / `.cas` |
| SG6 em blocos | `union-jack-sg6.wav` / `.cas` | `union-jack-sg6-basic.wav` / `.cas` |

Na CG6, fundo verde, textos amarelos e destaques vermelhos. Na RG6, desenhos pretos sobre fundo branco. Na SG6, os mesmos elementos em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7 reescrito a cada varredura.
- Desenho incremental: só as linhas alteradas (pergunta, cartões, placar) são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `union-jack` | `$34DD` |
| `union-jack-basic` | `$36BB` |
| `union-jack-mono` | `$3500` |
| `union-jack-mono-basic` | `$36DE` |
| `union-jack-sg6` | `$3681` |
| `union-jack-sg6-basic` | `$385F` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`, `preview-mono.png`, `preview-sg6.png`, `preview-title.png`, `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê a pergunta da memória, confere a resposta certa da bandeira, cartões distintos e resposta única, move o cursor 2×2 nos quatro sentidos, confirma o certo até fechar a cota de 6 pelo teclado e um acerto pelo joystick 1, além de Q inerte, pausa, cota 10 e derrota por erros:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não prova carga de fita, som, teclado/joystick físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos célula a célula, e o placar vai em blocos. O EMU1000 não renderiza SG6; para essa versão, use o MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

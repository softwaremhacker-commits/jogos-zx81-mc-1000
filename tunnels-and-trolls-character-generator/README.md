# Tunnels & Trolls Character Generator — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 285 da frente ZX 81 - MC 1000. A guilda pede um
herói de um tipo, com adds mínimos: gere candidatos com
3d6 por atributo, aceite quem serve, recuse quem não serve
e treine o candidato com o ouro dele antes de decidir.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Fox and the
Rhinoceros”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
programa ZX81 confirmado ainda não convertido:

- **Tunnels & Trolls Character Generator**, programa
  **ZX81 16K** de ***The ZX81 Pocket Book***, de **Trevor
  Toms**, Phipps Associates, **1981**, páginas **46–49**
  (fita “TROLLS”);
- o corpo do livro confere a mecânica: o programa gera os
  atributos primos de um personagem novo de fantasia
  rolando três dados por atributo, dá nome ao personagem,
  determina o tipo (guerreiro, mago, ladino ou o raro
  guerreiro-mago) a partir dos atributos, calcula os adds
  pessoais a partir dos atributos primos, sorteia o ouro e
  calcula altura e peso por tabelas correlacionadas, para
  não sair um anão pesado nem um gigante leve; personagem
  com adds negativo era para pular.

Anti-duplicado: slug
`tunnels-and-trolls-character-generator`, título e fonte
livro+ano+página foram conferidos no catálogo, em `repo/`
e em todas as pastas `sequencia-*/`, incluindo variantes
com e sem hífen (`tunnels`, `trolls`, `character
generator`) — livres. A pasta reservada
`the-fox-and-the-rhinoceros/` foi renomeada para
`tunnels-and-trolls-character-generator/` só após confirmar
que o destino não existia.

Nenhuma ROM, código, arte, listagem ou lista de nomes foi
copiada: a mecânica foi recriada a partir do corpo do
livro, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (6 ou 10 recrutas), **H** abre a
  ajuda e **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa escolhe o
  controle, sem misturar.
- Cada candidato é gerado com **3d6** por atributo:
  **FOR, INT, SOR, CON, DES, CAR**, mais **ouro** de
  3d6 × 10, altura e peso correlacionados e nome sorteado.
  As barras na cena mostram os seis atributos; a ficha
  mostra nome, tipo e adds contra o pedido
  (ex.: `MAGO A3/-3`).
- **Tipo** pelo maior atributo primo: FOR = guerreiro,
  INT = mago, SOR = ladino; se os cinco primeiros
  atributos forem 12 ou mais, sai o raro guerreiro-mago.
- **Adds** dos atributos primos (FOR, INT, SOR): acima de
  12 soma o excesso, abaixo de 9 subtrai a falta.
- A guilda pede um tipo com adds mínimos (linha
  `QUER GUERREIRO`). **O/P** escolhe a ação (**ACEITA**,
  **RECUSA**, **TREINA**), **A/Z** escolhe o atributo do
  treino e **M** (ou fogo) executa. No joystick 1, as
  direções e o fogo fazem o mesmo.
- **Treinar** custa 30 do ouro do candidato e dá +1 ao
  atributo escolhido — pode mudar tipo e adds. Máximo de
  3 treinos por candidato.
- Aceitar quem não serve não custa vida, mas gasta o
  candidato; recusar também gasta. Os candidatos por
  pedido são **10/8/6** conforme o nível, e os adds
  pedidos começam em **-3/0/+3**, subindo 1 a cada dois
  recrutas. Pedido vencido sem recruta custa uma vida.
- Recrutar vale 100 pontos, mais 10 por adds positivo e
  5 por candidato restante; treinar vale 5.
- **Cota:** 6 recrutas (padrão) ou 10. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota
  dá bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, recrutas/cota e vidas.

## Adaptações declaradas

- Os nomes do livro viraram nomes próprios em pt-BR
  sorteados de listas novas; altura e peso viraram valores
  métricos aproximados, mantida a correlação entre os
  dois sorteios.
- O tipo passou a sair do maior atributo primo
  (FOR/INT/SOR), com guerreiro-mago quando os cinco
  primeiros atributos são 12 ou mais — leitura simplificada
  e declarada da seleção de tipo do original.
- O jogo da guilda — pedido de tipo com adds mínimos,
  aceitar/recusar/treinar por 30 de ouro, candidatos por
  pedido, níveis, vidas, cota, pontos e bônus — é
  acréscimo do padrão da frente para partida solo curta.
  Do original vêm os 3d6 por atributo, os seis atributos,
  o nome sorteado, o tipo pelos atributos, os adds dos
  primos, o ouro sorteado e altura/peso correlacionados.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C
(`src/tunnels-and-trolls-character-generator.c`) gera três
versões, cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `tunnels-and-trolls-character-generator.wav` / `.cas` | `tunnels-and-trolls-character-generator-basic.wav` / `.cas` |
| RG6 fiel monocromática (preto sobre branco) | `tunnels-and-trolls-character-generator-mono.wav` / `.cas` | `tunnels-and-trolls-character-generator-mono-basic.wav` / `.cas` |
| SG6 em blocos | `tunnels-and-trolls-character-generator-sg6.wav` / `.cas` | `tunnels-and-trolls-character-generator-sg6-basic.wav` / `.cas` |

Na CG6, túnel azul, arco e troll vermelhos, herói, barras
primas e textos amarelos, barras secundárias e chão
verdes. Na RG6, desenhos pretos sobre fundo branco. Na
SG6, os mesmos elementos em blocos sobre fundo preto, com
o placar também em blocos.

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
| `tunnels-and-trolls-character-generator` | `$34E0` |
| `tunnels-and-trolls-character-generator-basic` | `$36BE` |
| `tunnels-and-trolls-character-generator-mono` | `$3480` |
| `tunnels-and-trolls-character-generator-mono-basic` | `$365E` |
| `tunnels-and-trolls-character-generator-sg6` | `$34AB` |
| `tunnels-and-trolls-character-generator-sg6-basic` | `$3689` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que lê
  tipo/adds do candidato contra o pedido da guilda e
  aceita quem serve ou recusa quem não serve — fecha a
  cota de 6 recrutas pelo teclado e recruta pelo joystick
  1, além de treino de +1 por 30 de ouro, aceite errado
  gastando candidato sem custar vida, pausa, cota 10 e
  derrota por pedidos vencidos:
  - CG6: **93/93**;
  - RG6: **94/94** (checagem extra preto sobre branco);
  - SG6: **93/93**.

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
- Nada foi publicado no GitHub e nada foi tocado em
  catálogo, `repo/` ou anexos — só esta pasta, completa
  com 40 itens.

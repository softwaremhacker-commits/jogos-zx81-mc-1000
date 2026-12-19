# Volcanic Dungeon — CCE MC-1000

Clássico confirmado: **Volcanic Dungeon** (Carnell
Software, Roy Carnell e Stuart A. Galloway, 1983, para
**Sinclair ZX81**, ZX Spectrum e Dragon 32/64), sequência
do *Black Crystal* e segundo jogo da trilogia *Third
Continent*. Nas descrições públicas: a bruxa **Magra**
fugiu para a masmorra vulcânica levando a princesa elfa
**Edora**, única que sabe onde estão as sementes da mãe
de todas as árvores; o Cavaleiro da Joia Estrela desce
para matar Magra e resgatar Edora do caixão de vidro. O
jogo é um explorador de masmorra estilo roguelike com
interface de aventura: labirinto enorme de túneis e salas
(300+ no original, guiado pelo mapa do manual), salas de
**fogo/lava** que matam na hora, **fontes** que repõem a
água, **pontes** sobre abismos, monstros errantes,
**pontos de vida e água caindo a cada ação** (vida só
sobe matando monstros, água só nas fontes), cada monstro
só afetado por **arma e defesa específicas** (erro é
morte), no máximo **12 objetos** carregados, um **anel
mágico** indicando a força de Magra, Magra conjurando
**ondas de criaturas** antes do duelo e largando a
**Joia Estrela**, as **Lágrimas do Dragão** apagando a
chama mágica do caixão, a Joia abrindo o caixão ao custo
de **100 pontos de vida** e a fuga com a princesa
gastando **água em dobro**.

Implementação original a partir dessas descrições:
nenhuma ROM foi baixada e nenhum código, texto, desenho
ou som do original foi copiado; mapa, textos em
português, desenhos e sons foram criados para o MC-1000.
Adaptações declaradas: a masmorra é condensada em **24
salas** (6×4) cabendo nos 16 KB, com saídas e avisos de
perigo vizinho na tela em vez do mapa do manual; os
comandos são teclas únicas; os monstros guardam salas
fixas e um **errante** (goblin ou lobos) aparece a cada
8 salas comuns; itens não quebram nem gastam (exceto
dentes da hidra, cabeça da gorgona e lágrimas, de uso
único como no original); a tabela arma/defesa de cada
monstro está na tela de ajuda (**H**), em vez de só na
tentativa e erro; pontos e recorde são desta conversão.

**Preparado por Marcelo Coelho Silva.**

Sequência 18 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Você começa na **Entrada**, com uma faca, 300 de vida
(HP) e 100 de água. Cada passo custa 2 de HP e 2 de
água; pegar objeto custa 2 de HP. **Fontes** repõem a
água a 100 (se houver monstro na fonte, mate-o primeiro);
matar monstro devolve 50 de HP. Salas de **fogo** e o
**abismo** matam ao entrar — a sala vizinha avisa
"CALOR FORTE" ou "ABISMO PERTO". O **anel** na linha de
saídas mostra a proximidade de Magra: `ANEL-` longe,
`ANEL+` perto, `ANEL!` colado.

Encontro com monstro abre o combate: escolha com **V** o
objeto de **ataque** e confirme com **M**, depois o de
**defesa** e **M** de novo — ou **E** para fugir de volta
à sala anterior. Arma ou defesa errada é morte, como no
original:

- **Goblin** — arma comum (faca, espada, prata, porrete
  ou cajado; não lança, tocha nem estaca); qualquer defesa.
- **Lobos** — qualquer arma; qualquer defesa.
- **Vampiro** — estaca, defendendo com a cruz.
- **Aparição** — cajado de santo, defendendo com o
  pentáculo.
- **Hidra** — espada com a tocha na mochila (cortar e
  queimar); larga os **dentes da hidra**, que uma única
  vez chamam guerreiros fantasmas e vencem qualquer
  combate.
- **Gorgona** — espada de prata e escudo; se tiver o
  **saco mágico**, larga a **cabeça**, que petrifica um
  inimigo vivo uma única vez.
- **Dragão** — lança ou espada, defendendo com o escudo;
  larga as **Lágrimas do Dragão**.
- **Magra** — primeiro conjura goblin e lobos; ela mesma
  só cai com a **tocha**, defendendo com o escudo, e
  larga a **Joia Estrela**.

Com as Lágrimas e a Joia, vá à sala da **Edora**: **U**
apaga a chama com as Lágrimas, **U** de novo abre o
caixão com a Joia (−100 HP, venha com vida sobrando).
Com a princesa, volte à **Entrada** — a água cai em
dobro no caminho, então beba nas fontes.

## Controles

- Título: **M** (ou espaço) começa pelo teclado, **fogo
  do joystick** começa pelo joystick, **H** ajuda. Quem
  começa escolhe o dispositivo: não misture no meio do
  jogo (a fiação do joystick 1 divide linhas com o
  teclado — o **Q**, por exemplo, é o "baixo" do joystick).
- Teclado: **N/S/E/W** anda (norte/sul/leste/oeste),
  **T** pega, **V** escolhe o objeto da mochila, **D**
  solta, **U** usa (na sala da Edora), **H** ajuda,
  **R** recomeça.
- Combate: **V** escolhe, **M** confirma ataque e depois
  defesa, **E** foge.
- Joystick: direções andam, **fogo** pega/usa; no combate,
  esquerda/direita escolhem o objeto e fogo confirma
  (fugir continua no **E** do teclado). Se o joystick da
  tela não responder, ative a opção de mapeamento
  JOYSTICK A nas configurações da máquina do emulador.

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo,
`TLOAD`) e alternativa `-basic` (`LOAD` + `RUN`), em WAV
e CAS:

- `volcanic-dungeon` — colorida CG6 128×192.
- `volcanic-dungeon-mono` — fiel monocromática RG6/HGR
  256×192, preto sobre branco, como no ZX81.
- `volcanic-dungeon-sg6` — blocos semigráficos SG6 64×48
  (no MC-1000 o A/S é global na porta $80: tela inteira
  em blocos, HUD em letras de bloco; o EMU1000 não
  renderiza SG6).

Para carregar: copie o WAV para a pasta `roms` ao lado
do `mc1000.zip`, ligue a máquina vazia até o prompt do
BASIC, monte e rebobine a fita (Gerenciador de Arquivos
→ Cassete), digite `TLOAD`, aperte Play no Controle da
Fita e espere (a tela fica parada enquanto a máquina
escuta — é esperado). Alternativa: monte o WAV `-basic`,
digite `LOAD`, Play, depois `RUN`; rebobine antes de
tentar de novo.

As fitas foram geradas com `-Cz--fast` (carga rápida de
emulador); para hardware real, recompilar sem esse
parâmetro. O limite de 16 KB é conferido no `build.sh`
(BSS abaixo de $4000 em todas as variantes).

## Testes e ressalvas

`tests/smoke_z80.py` roda o binário num emulador Z80
genérico (sem BIOS), simulando AY/matriz de teclado e o
interrupt de 368 Hz, com o mesmo roteiro digitado de
verdade nas três versões: título, ajuda, caminho de
vitória completo (pentáculo, estaca, goblin, espada,
tocha, cruz, lobos, escudo, fonte, lança, saco, dragão,
ondas de Magra e a bruxa, mochila cheia com 12 e o 13º
objeto recusado, vampiro, chama apagada, caixão por
100 HP, fuga com água em dobro, vitória), mortes no
fogo, no abismo e por arma errada, hidra/gorgona/
aparição com as combinações certas, dentes da hidra
contra errante, e joystick (fogo começa, direções andam,
fogo pega e confirma combate).

Isso não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick reais: só o teste do Marcelo
no MAME4droid confirma. Se algo sair errado, uma foto da
tela ajuda a diagnosticar.

## Arquivos

- `src/volcanic-dungeon.c` — fonte único (CG6, `-DMONO`,
  `-DSG6`).
- `build.sh` — recompila as três versões × duas fitas e
  confere o BSS.
- `tests/smoke_z80.py` — smoke test descrito acima.
- `preview*.png` — título e jogo (combate com o dragão)
  de cada versão, gerados pelo smoke test.

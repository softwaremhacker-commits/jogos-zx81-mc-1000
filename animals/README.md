# Animals — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 584 da frente ZX 81 - MC 1000.
Um animal doméstico ou de fazenda está
escondido: faça perguntas de sim ou não —
tem duas pernas? penas? sabe nadar? dá
leite? tem chifres? põe ovos? — e palpite
qual é o animal antes que o tempo acabe.

## Origem e troca declarada

O cogitado reservado da sequência era
**“Stevensonmen Apprentice Rat”**. Não foi
localizada edição ZX81/TS1000 confirmada desse
título nas buscas. Pela regra de troca da
frente, ele foi substituído por um type-in
ZX81 confirmado ainda não convertido:

- **Animals**, de **Derek Sayers**, type-in
  para **ZX81**, seção **Open Forum**;
- revista ***Popular Computing Weekly***,
  vol. 2, nº **2**, **13 de janeiro de 1983**,
  p. **24**;
- o corpo da edição confere: o cabeçalho diz
  “on ZX81”; o programa foi escrito para rodar
  num ZX81 e pede que se pense num animal
  doméstico ou de fazenda, fazendo perguntas
  respondidas com **Y** (sim) e **N** (não) —
  tem 2 pernas? tem penas? sabe nadar? dá
  ovos? tem chifres? dá lã? tem rabo cacheado?
  orelhas grandes? — até adivinhar o animal
  (vaca, galinha, pato, ganso, peru, gato,
  porco, ovelha, cabra, coelho, cão, cavalo
  etc.). É material do ZX81, não de Spectrum
  nem de ZX80.

Anti-duplicado: título, slug `animals` e
fonte revista+edição+seção+página foram
conferidos nos três catálogos da frente
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md`,
`catalogo-faixa-c.md`), em `repo/` e em todas
as pastas `sequencia-*/` — livres. A pasta
reservada
`cogitado-stevensonmen-apprentice-rat/` foi
renomeada para `animals/` logo ao decidir o
substituto, como reserva imediata, e as pastas
de `sequencia-583/` e `sequencia-584/` foram
reconferidas antes de finalizar, sem slug
igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi
copiada: a mecânica foi recriada a partir do
título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/
  normal/difícil — muda o tempo por animal:
  25/18/12 segundos), **B** alterna a cota
  (6 ou 10 acertos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo
  joystick 1 também é possível — quem começa
  escolhe o controle, sem misturar teclado e
  joystick na mesma partida.
- A cada animal, são sorteados 4 cartões de
  pergunta. **O/P** ou **A/Z** move o cursor e
  **M** pergunta (no joystick 1, direções +
  fogo); a resposta **SIM** ou **NÃO** aparece
  no cartão. São até **3 perguntas**; a opção
  **PALPITAR** encerra as perguntas antes.
- No palpite, escolha entre **4 animais** com
  o cursor e **M**/fogo, ou direto pelas
  teclas **1 a 4** no teclado. **Q** é inerte
  no teclado (é o “baixo” do joystick 1).
- Acerto vale **100 pontos + 25 por pergunta
  não usada**. Erro — ou o tempo esgotado —
  custa uma vida; são **3 vidas**.
- Na metade da cota, **vida extra**. Cumprir a
  cota paga bônus de **300 + 100 por vida**
  restante.
- **ESPAÇO** pausa: **ENTER** volta, **R**
  recomeça, **T** volta ao título.

Textos em pt-BR sem acentos. Crédito apenas
“Preparado por Marcelo Coelho Silva.”

## Adaptações declaradas

- No original, o jogador pensa no animal e o
  programa pergunta e adivinha; aqui, para o
  jogo ter placar verificável, o animal secreto
  é sorteado pelo programa entre 12 animais da
  fazenda e o jogador faz as perguntas sim/não
  e o palpite final entre 4 animais.
- Nível (A), cota 6/10 (B), 3 vidas, vida extra
  na metade, bônus 300 + 100/vida, pausa e
  ajuda seguem o padrão da frente.
- As perguntas sorteadas vêm de um repertório
  de 14 traços no espírito das do original
  (2 pernas, penas, nadar, leite, chifres,
  ovos, lã, crina, rabo enrolado, barba,
  orelhão, mia/late, pescoção, abana o rabo).

## Versões e arquivos

Mesmo fonte C (`src/animals.c`), três
versões, cada uma com fita principal
gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, `.bin` e `.map`.

- **CG6 colorida**: `animals` +
  `animals-basic`.
- **RG6 fiel preto sobre branco** (`-DMONO`):
  `animals-mono` + `animals-mono-basic`.
- **SG6 em blocos, placar em blocos**
  (`-DSG6`): `animals-sg6` +
  `animals-sg6-basic`.

Modo de jogo com IRQ própria, matriz de
teclado direta via AY-3-8910 com registrador 7
reescrito a cada varredura e desenho
incremental (só a lista, o cursor e o HUD
mudam por quadro). `./build.sh` recompila os
seis builds e confere `BSS_END < $4000`.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os três de título
`preview-title*.png`, conferidos visualmente.

## Testes

Smoke sem pokes em `tests/smoke_z80.py`
(python do venv com `z80` + `pillow`), verde
nas três versões — CG6 94/94, RG6 95/95
(checagem extra preto sobre branco) e SG6
94/94 — cobrindo título, nível, cota, ajuda,
Q inerte, cursor, pergunta sim/não, palpite,
tempo esgotado, metade da cota com vida
extra, bônus, pausa/R/T, cota 10, joystick 1,
derrota e `BSS_END < $4000`.

`BSS_END` dos seis builds: CG6 `$2C49`,
CG6 BASIC `$2E27`, RG6 `$2C6C`, RG6 BASIC
`$2E4A`, SG6 `$2DE1`, SG6 BASIC `$2FBF` —
todos abaixo de `$4000`.

Pasta final com exatamente 40 itens, sem
`__pycache__`.

# Cheops Tomb — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 583 da frente ZX 81 - MC 1000. Explore a tumba
de salas 16 por 5: ache as chaves pequenas, abra as
portas trancadas, pegue a chave grande e saia antes que
o tempo acabe, fugindo dos deuses em patrulha.

## Origem e troca declarada

O cogitado reservado da sequência era **“Ridgefieldmen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca
da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Cheops Tomb**, aventura **ZX81 16K** da **Algor**;
- resenhada por **Philip Joy** na seção **Mind Games** da
  revista ***Sinclair User*** nº 10, **janeiro de 1983**,
  p. 69;
- o corpo da resenha confere a mecânica: sair da tumba,
  um labirinto de salas **16 por 5** com tesouros, armas,
  deuses, monstros, passagens e portas trancadas para as
  quais é preciso achar chaves; o jogador pode ser
  chamado a lutar com monstros de força variável, e o
  objetivo é achar a **chave grande** para sair da tumba,
  com os animais e deuses tentando impedi-lo.

Anti-duplicado: slug `cheops-tomb`, título e fonte
revista+edição+seção foram conferidos nos três catálogos
(`CATALOGO-ZX81.md`, `catalogo-faixa-b.md` e
`catalogo-faixa-c.md`), em `repo/` e em todas as pastas
`sequencia-*/`, incluindo variantes com e sem hífen e a
grafia Cheops' Tomb — livres. É distinto de Pharaoh's
Tomb (Phipps, 1982) e de Pharaoh's Revenge, já
convertidos. A pasta reservada
`cogitado-ridgefieldmen-apprentice-rat/` foi renomeada
para `cheops-tomb/` imediatamente ao decidir o
substituto, e as pastas de `sequencia-583/` e
`sequencia-584/` foram reconferidas antes de finalizar,
sem slug igual de outro conversor. Candidato descartado:
Pinning the Tail on a Donkey (The ZX81 Pocket Book,
1981, p. 9), já convertido como Pin the Tail.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir da descrição pública, com
as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (2 ou 3 fugas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** move para esquerda/direita e **A/Z** para
  cima/baixo; no joystick 1, as direções fazem o mesmo.
  **M** (ou fogo) acende a **tocha**, que atordoa os
  deuses por um tempo; são 3 tochas por tumba.
- A tumba é uma grade de **16×5 salas** com paredes,
  duas **portas trancadas (P)**, uma passagem, tesouros
  (**T**, 100 pontos), chaves pequenas (**C**), uma arma
  (**A**), monstros (**M**), a **chave grande (G)** e a
  **saída (S)** no canto. Chave pequena abre uma porta
  (+25); com arma na mão, encarar um monstro o derruba
  (+50, gasta a arma); sem arma, o monstro custa uma
  vida. A chave grande vale 150 e só com ela a saída
  abre: fugir vale **200 mais o tempo restante**.
- Os **deuses (D)** patrulham as fileiras — 1 no fácil,
  2 no normal, 3 no difícil, mais rápidos a cada nível.
  Encostar num deus custa uma vida e volta ao início da
  tumba, mantendo chaves e tesouros.
- O relógio da tumba é de **180/150/120 segundos**
  conforme o nível; estourar o tempo custa uma vida e
  sorteia uma tumba nova. A linha de informação mostra
  tumba, chaves, arma e tempo (`T1 C0 A0 178`).
- **Cota:** 2 fugas (padrão) ou 3. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, fugas/cota e vidas.

## Adaptações declaradas

- A aventura de comandos digitados do original virou
  exploração em tempo real na grade 16×5, com itens
  sorteados por zona a cada tumba, portas em posições
  fixas, deuses em patrulha previsível, tocha que
  atordoa, relógio por tumba, níveis, vidas, pontos,
  cota e bônus — acréscimos do padrão da frente para
  partida solo curta. Do original vêm a tumba 16 por 5,
  os tesouros, as armas, os deuses e monstros, as
  passagens, as portas trancadas com chaves e a chave
  grande para sair.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da
  frente.

## Versões e fitas

O mesmo fonte C (`src/cheops-tomb.c`) gera três versões,
cada uma com fita gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, com `.bin`/`.map`
de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `cheops-tomb.wav` / `cheops-tomb.cas` | `cheops-tomb-basic.wav` / `cheops-tomb-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `cheops-tomb-mono.wav` / `cheops-tomb-mono.cas` | `cheops-tomb-mono-basic.wav` / `cheops-tomb-mono-basic.cas` |
| SG6 em blocos | `cheops-tomb-sg6.wav` / `cheops-tomb-sg6.cas` | `cheops-tomb-sg6-basic.wav` / `cheops-tomb-sg6-basic.cas` |

Na CG6, chão azul com pontos, paredes e saída amarelas,
portas, explorador e monstros vermelhos, letras amarelas.
Na RG6, desenhos pretos sobre fundo branco. Na SG6, os
mesmos elementos em blocos sobre fundo preto, com o
placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o
  registrador 7 reescrito a cada varredura.
- Desenho incremental: só as células alteradas da grade
  16×5 e as entidades que se moveram são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `cheops-tomb` | `$3723` |
| `cheops-tomb-basic` | `$3901` |
| `cheops-tomb-mono` | `$3748` |
| `cheops-tomb-mono-basic` | `$3926` |
| `cheops-tomb-sg6` | `$37E7` |
| `cheops-tomb-sg6-basic` | `$39C5` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`,
  `preview-title.png`, `preview-title-mono.png` e
  `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que
  lê a grade e planeja o caminho por busca em largura
  (tesouro, chaves, portas, chave grande, saída,
  desviando de monstros e deuses e usando a tocha):
  fecha a cota de 2 fugas pelo teclado, foge uma tumba
  pelo joystick 1 e depois encara monstros sem arma até
  zerar as vidas, além de Q inerte, pausa, cota 3 e
  níveis:
  - CG6: **76/76**;
  - RG6: **77/77** (checagem extra preto sobre branco);
  - SG6: **76/76**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação
  Z80; não prova carga de fita, som, teclado/joystick
  físicos nem temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e
  blocos célula a célula, e o placar vai em blocos. O
  EMU1000 não renderiza SG6; para essa versão, use o
  MAME/MAME4droid ou hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

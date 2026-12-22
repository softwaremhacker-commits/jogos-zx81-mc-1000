# Voyage of Peril — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 360 da frente ZX 81 - MC 1000. Navegue a vela
até o porto do outro lado da carta, conferindo o rumo
com o vento a cada bordo e desviando das rochas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Sculptor and
the Dog”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Voyage of Peril**, de **Norman Brooks**, type-in
  **ZX81** da ***ZX Computing***, **agosto/setembro de
  1985**, **p. 48** — o sumário da edição o anuncia como
  aventura gráfica de estratégia para o ZX81, o índice de
  type-ins da revista o registra como jogo ZX81 em BASIC,
  e a carta de correções do autor na edição de
  dezembro de 1985/janeiro de 1986 cita o fluxograma do
  programa, incluindo o passo “conferir o rumo com o
  vento”;
- a mecânica foi recriada a partir do título e dessa
  descrição pública, com as adaptações declaradas abaixo.

Anti-duplicado: slug `voyage-of-peril`, título e fonte
foram conferidos no catálogo, em `repo/` e em todas as
pastas `sequencia-*/`, incluindo variantes de grafia com
e sem hífen — livres (distinto de `voyager/` e de
`perilous-swamp/`, já convertidos). A pasta reservada
`cogitado-sculptor-dog/` foi renomeada para
`voyage-of-peril/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada.

## Como jogar

- **O/P** gira o rumo em 8 direções (os pontos mostram a
  rota); **A/Z** ajusta a vela de 1 a 3; **M** faz o
  bordo. No joystick 1: esquerda/direita gira o rumo,
  cima/baixo ajusta a vela e o fogo faz o bordo. Quem
  começa (teclado ou joystick) joga até o fim, sem
  misturar; **Q** é inerte no teclado (é o “baixo” do
  joystick 1).
- No bordo o navio anda casas iguais à vela, **+1** com o
  vento a favor do rumo e **−1** (mínimo 1) com o vento
  quase contra; **contra o vento o navio não sai**. O
  vento gira um ponto da rosa após cada bordo.
- Boia de mantimentos vale **25 pontos e +5 s**. Chegar
  ao porto vale **150 + 25 por nível + segundos
  restantes**. Bater numa rocha ou ficar sem mantimentos
  (tempo da viagem) custa uma vida. São **3 vidas**.
- No título: **A** nível (fácil/normal/difícil — 4/7/10
  rochas e 30/24/18 s por viagem), **B** cota (**3 ou
  5** viagens), **H** ajuda, **ENTER** joga.
- Na metade da cota ganha **vida extra**; fechar a cota
  dá bônus de **300 + 100 por vida** restante.
- **ESPAÇO** pausa (ENTER volta, R recomeça, T título).

## Adaptações declaradas

Carta de 20×10 casas com partida e porto nas pontas em
dez viagens alternadas, rumo em 8 direções com pontos de
rota, vela 1–3, regra do vento (a favor +1, quase contra
−1, contra não sai, girando a cada bordo), rochas e
boias de mantimentos, tempo por viagem, pontos, vidas e
cota 3/5 são adaptações desta conversão ao padrão da
frente, recriadas do título e da descrição pública do
original.

## Versões e fitas

Mesmo fonte C (`src/voyage-of-peril.c`), três variantes,
cada uma com fita principal gaming/TLOAD e reserva BASIC
(LOAD+RUN) — 6 builds, 12 fitas WAV/CAS:

| Variante | Gaming | BASIC |
|---|---|---|
| CG6 colorida | `voyage-of-peril.wav` / `.cas` | `voyage-of-peril-basic.wav` / `.cas` |
| RG6 preto sobre branco (`-DMONO`) | `voyage-of-peril-mono.wav` / `.cas` | `voyage-of-peril-mono-basic.wav` / `.cas` |
| SG6 em blocos (`-DSG6`) | `voyage-of-peril-sg6.wav` / `.cas` | `voyage-of-peril-sg6-basic.wav` / `.cas` |

`./build.sh` recompila tudo com o z88dk local do Freeway
(`+mc1000`, `-Cz--audio -Cz--fast`) e confere BSS < $4000.

## Técnica

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito, desenho
incremental (só as casas que mudam). Textos em pt-BR sem
acentos.

| Build | BSS_END |
|---|---|
| voyage-of-peril | $350F |
| voyage-of-peril-basic | $36ED |
| voyage-of-peril-mono | $3530 |
| voyage-of-peril-mono-basic | $370E |
| voyage-of-peril-sg6 | $355C |
| voyage-of-peril-sg6-basic | $373A |

## Previews e testes

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png` e os de título
`preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png`.

Smoke sem pokes (`tests/smoke_z80.py`), tudo verde nas
três versões: CG6 **101/101**, RG6 **102/102** (com a
checagem extra preto sobre branco) e SG6 **101/101**. O
piloto gira o rumo, ajusta a vela, tenta sair contra o
vento, planeja cada bordo pelo vento e pelas rochas até
fechar a cota de 3 viagens pelo teclado (com vida extra
na metade), estoura os mantimentos, pausa/R/T, confere
cota 5 e o difícil, e pelo joystick 1 completa uma
viagem e depois bate nas rochas até perder as vidas.

## Ressalvas

- Na SG6 a tela é toda em blocos (não mistura texto e
  blocos célula a célula): o placar e os textos são
  desenhados em blocos, e a carta aparece como mar azul
  com navio e rota amarelos sobre preto, rochas verdes,
  boias vermelhas e porto amarelo.
- Sem teste em hardware real nem no MAME4droid nesta
  conversão; a validação foi o smoke em emulador Z80.

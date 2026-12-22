# Greyhound Races — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 361 da frente ZX 81 - MC 1000. Aposte no
galgo certo, largue e torça na corrida para fechar a
cota de vitórias sem perder as fichas.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Bear and
the Cat”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela
regra de troca da frente, ele foi substituído por um
type-in ZX81 confirmado ainda não convertido:

- **Greyhound Races**, de **William Smith**, type-in
  **ZX81 16K** da ***ZX Computing***, **junho/julho de
  1983**, **p. 94** — o sumário da edição o anuncia como
  “Greyhound Racing” (p. 94), o índice de type-ins da
  revista o registra como jogo ZX81 em BASIC e a lista
  Sinclair Library confirma a edição ZX81 16K;
- a mecânica foi recriada a partir do título e dessa
  descrição pública, com as adaptações declaradas abaixo.

Anti-duplicado: slug `greyhound-races`, título (e a
variante de sumário “Greyhound Racing”) e fonte
(revista+edição+página) foram conferidos no catálogo, em
`repo/` e em todas as pastas `sequencia-*/`, incluindo
variantes de grafia com e sem hífen — livres (distinto de
`dog-race/`, já convertido, de outra fonte). Candidato
descartado na conferência: Ganeymede II (ZX Computing,
ago/set 1982, p. 18) é o mesmo programa já convertido
como Xylenium Search. A pasta reservada
`cogitado-bear-cat/` foi renomeada para
`greyhound-races/` só após confirmar que o destino não
existia.

Nenhuma ROM, código, arte ou listagem foi copiada.

## Como jogar

- **A/Z** troca o galgo escolhido (o amarelo, na pista);
  **O/P** ajusta a aposta (**10/20/50**); **M** larga.
  No joystick 1: cima/baixo troca o cão, esquerda/direita
  ajusta a aposta e o fogo larga e torce. Quem começa
  (teclado ou joystick) joga até o fim, sem misturar;
  **Q** é inerte no teclado (é o “baixo” do joystick 1).
- Cada cão tem **forma** (4–7): forma maior corre mais,
  mas **paga menos** (forma 7 paga ×3, forma 4 paga ×6).
  O painel mostra forma, pagamento e fôlego do seu cão.
  Se o tempo de escolha acabar, a largada é automática.
- Na corrida, **M/fogo torce**: seu cão avança uma casa
  gastando 1 de **fôlego** (começa com 5 e volta aos
  poucos). A lebre mecânica corre na frente do pelotão.
- Vencer paga **aposta × pagamento** (+25 por nível);
  **2º lugar** devolve a aposta em pontos; fora do pódio
  custa uma vida. São **3 vidas**.
- No título: **A** nível (fácil/normal/difícil — no fácil
  seu cão corre mais, no difícil os rivais correm mais;
  tempo de escolha 30/24/18 s), **B** cota (**3 ou 5**
  vitórias), **H** ajuda, **ENTER** joga.
- Na metade da cota ganha **vida extra**; fechar a cota
  dá bônus de **300 + 100 por vida** restante.
- **ESPAÇO** pausa (ENTER volta, R recomeça, T título).

## Adaptações declaradas

Pista de 20×10 casas com 6 galgos e lebre mecânica,
forma e pagamento por cão em dez corridas alternadas,
aposta 10/20/50, torcida com fôlego, largada automática
pelo tempo, 2º lugar devolvendo a aposta, pontos, vidas
e cota 3/5 são adaptações desta conversão ao padrão da
frente, recriadas do título e da descrição pública do
original.

## Versões e fitas

Mesmo fonte C (`src/greyhound-races.c`), três variantes,
cada uma com fita principal gaming/TLOAD e reserva BASIC
(LOAD+RUN) — 6 builds, 12 fitas WAV/CAS:

| Variante | Gaming | BASIC |
|---|---|---|
| CG6 colorida | `greyhound-races.wav` / `.cas` | `greyhound-races-basic.wav` / `.cas` |
| RG6 preto sobre branco (`-DMONO`) | `greyhound-races-mono.wav` / `.cas` | `greyhound-races-mono-basic.wav` / `.cas` |
| SG6 em blocos (`-DSG6`) | `greyhound-races-sg6.wav` / `.cas` | `greyhound-races-sg6-basic.wav` / `.cas` |

`./build.sh` recompila tudo com o z88dk local do Freeway
(`+mc1000`, `-Cz--audio -Cz--fast`) e confere BSS < $4000.

## Técnica

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito, desenho
incremental (só as casas que mudam). Textos em pt-BR sem
acentos.

| Build | BSS_END |
|---|---|
| greyhound-races | $36E7 |
| greyhound-races-basic | $38C5 |
| greyhound-races-mono | $370A |
| greyhound-races-mono-basic | $38E8 |
| greyhound-races-sg6 | $3605 |
| greyhound-races-sg6-basic | $37E3 |

## Previews e testes

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png` e os de título
`preview-title.png`, `preview-title-mono.png`,
`preview-title-sg6.png`.

Smoke sem pokes (`tests/smoke_z80.py`), tudo verde nas
três versões: CG6 **97/97**, RG6 **98/98** (com a
checagem extra preto sobre branco) e SG6 **97/97**. O
piloto escolhe o galgo de maior forma, aposta alto,
torce na corrida e fecha a cota de 3 vitórias pelo
teclado (com vida extra na metade), confere a largada
automática pelo tempo, pausa/R/T, cota 5 e o difícil, e
pelo joystick 1 vence uma corrida e depois aposta no
pior cão sem torcer até perder as vidas.

## Ressalvas

- Na SG6 a tela é toda em blocos (não mistura texto e
  blocos célula a célula): o placar e os textos são
  desenhados em blocos, e a pista aparece vermelha com
  grama azul, seu cão amarelo, rivais verdes e chegada
  amarela sobre preto.
- Sem teste em hardware real nem no MAME4droid nesta
  conversão; a validação foi o smoke em emulador Z80.

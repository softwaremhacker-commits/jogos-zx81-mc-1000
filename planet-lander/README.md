# Planet Lander — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 587 da frente ZX 81 - MC 1000. A nave desce em
planetas diferentes, cada um puxando com a sua gravidade:
frear com o propulsor, corrigir a deriva e pousar devagar
na plataforma, sem gastar todo o combustível.

## Origem e troca declarada

O cogitado reservado da sequência era **“Parkdalemen
Apprentice Rat”**. Não foi localizada edição ZX81/TS1000
confirmada desse título nas buscas. Pela regra de troca da
frente, ele foi substituído por um clássico ZX81 confirmado
ainda não convertido:

- **Planet Lander**, programa em código de máquina para
  **ZX81 1K**, um dos onze programas 1K da **Cassette One**
  de **Michael Orwin**;
- anunciado em ***Sinclair User*** nº **7**, **outubro de
  1982**, no anúncio “Michael Orwin's ZX81 Cassettes”;
- o corpo do anúncio confere: “CASSETTE 1 (eleven 1k
  programs) machine code: React, Invaders, Phantom aliens,
  Maze of death, Planet lander, Bouncing letters, Bug
  Splat” — é material do ZX81, não de Spectrum nem de ZX80.

Anti-duplicado: título, slug `planet-lander` (variantes
`planet lander` e `planetlander`) e fonte
revista+edição+seção da cassete foram conferidos nos três
catálogos da frente (`CATALOGO-ZX81.md`,
`catalogo-faixa-b.md`, `catalogo-faixa-c.md`), em `repo/` e
em todas as pastas `sequencia-*/` — livres (outros
“lander” e “planet” do catálogo são títulos distintos, de
outras fontes). A pasta reservada
`cogitado-parkdalemen-apprentice-rat/` foi renomeada para
`planet-lander/` logo ao decidir o substituto, como reserva
imediata, e as pastas de `sequencia-587/` e
`sequencia-588/` foram reconferidas antes de finalizar,
sem slug igual de outro conversor.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título e da descrição
pública, com as adaptações declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (3 ou 5 pousos), **H** abre a ajuda e
  **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar teclado e joystick na mesma partida.
- A cada rodada, um planeta na ordem **Mercúrio, Marte,
  Terra, Vênus**, com gravidade própria: fraca em Mercúrio
  (a queda acelera em passos alternados), média em Marte e
  forte na Terra e em Vênus (passo extra de aceleração a
  cada 3), com a tempestade de poeira chegando mais cedo
  em Vênus. A mensagem da rodada anuncia o planeta.
- A nave cai com velocidade crescente. **M** (ou fogo, ou
  **A**/cima) liga o propulsor e freia a queda, gastando
  combustível; **O/P** (ou esquerda/direita do joystick)
  corrige a deriva.
- Pouse na **plataforma de 3 casas** no solo, **devagar** e
  **sem deriva** no toque. Fora da plataforma, rápido
  demais ou derivando, a nave bate e perde uma vida; o
  relógio da rodada esgotado também custa vida.
- Pouso seguro vale **100 + combustível restante + 10 por
  ponto de velocidade abaixo do limite + 25 por planeta na
  ordem** (Mercúrio 0, Marte 25, Terra 50, Vênus 75). A
  **tempestade de poeira** que cruza o alto empurra a nave
  para o lado, mas pousar durante a tempestade **dobra**
  os pontos.
- **Nível A:** fácil tem combustível 90 e pouso seguro até
  velocidade 3; normal, combustível 70 e velocidade 2;
  difícil, combustível 55, velocidade 1 e tempestade mais
  cedo. A plataforma e o ponto de partida mudam a cada
  rodada.
- **Cota:** 3 pousos (padrão) ou 5. São 3 vidas; na metade
  da cota ganha-se uma vida extra. Cumprir a cota dá bônus
  de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o
  “baixo” do joystick 1.
- O placar mostra pontos, pousos/cota e vidas; a linha de
  informação mostra altitude, velocidade, combustível e
  tempo, e as barras COMB e VEL acompanham a descida.

Textos em pt-BR sem acentos. Crédito apenas
“Preparado por Marcelo Coelho Silva.”

## Adaptações declaradas

- Do original só sobrevivem o título e a ficha do anúncio
  (código de máquina, ZX81 1K, Cassette One); a mecânica
  de pouso com propulsor, deriva e plataforma é recriação
  declarada, no espírito do título.
- O rodízio de planetas com gravidades distintas, a
  tempestade de poeira que empurra e dobra os pontos e o
  bônus por planeta são acréscimos declarados.
- Nível (A), cota 3/5 (B), 3 vidas, vida extra na metade,
  bônus 300 + 100/vida, pausa e ajuda seguem o padrão da
  frente.

## Versões e arquivos

Mesmo fonte C (`src/planet-lander.c`), três versões, cada
uma com fita principal gaming/TLOAD e reserva BASIC
(LOAD+RUN): 6 builds, 12 fitas WAV/CAS, `.bin` e `.map`.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `planet-lander.wav` / `planet-lander.cas` | `planet-lander-basic.wav` / `planet-lander-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `planet-lander-mono.wav` / `planet-lander-mono.cas` | `planet-lander-mono-basic.wav` / `planet-lander-mono-basic.cas` |
| SG6 em blocos | `planet-lander-sg6.wav` / `planet-lander-sg6.cas` | `planet-lander-sg6-basic.wav` / `planet-lander-sg6-basic.cas` |

Na CG6, céu azul, nave e plataforma amarelas, solo verde e
informações vermelhas. Na RG6, desenhos pretos sobre fundo
branco. Na SG6, os mesmos elementos em blocos sobre fundo
preto, com o placar também em blocos.

Modo de jogo com IRQ própria, matriz de teclado direta via
AY-3-8910 com registrador 7 reescrito a cada varredura e
desenho incremental (só as células alteradas da grade e o
HUD mudam por quadro). `./build.sh` recompila os seis
builds e confere `BSS_END < $4000`.

Previews: `preview.png`, `preview-mono.png`,
`preview-sg6.png` e os três de título `preview-title*.png`,
conferidos visualmente. Ressalva SG6/MAME4droid do padrão
da frente: a SG6 é conferida no harness próprio (smoke),
sem teste em hardware real; o EMU1000 não renderiza SG6.

## Testes

Smoke sem pokes em `tests/smoke_z80.py` (python do venv com
`z80` + `pillow`), com piloto automático que lê nave,
plataforma, velocidade e altitude e comanda propulsor e
deriva — verde nas três versões: CG6 **94/94**, RG6
**95/95** (checagem extra preto sobre branco) e SG6
**94/94** — cobrindo título, nível, cota, ajuda, Q inerte,
os 3 pousos da cota pelo teclado (Mercúrio, Marte e
Terra), metade da cota com vida extra, bônus, queda sem
propulsor, pausa/R/T, cota 5, difícil, pouso pelo
joystick 1, derrota e `BSS_END < $4000`.

`BSS_END` dos seis builds: CG6 `$3483`, CG6 BASIC `$3661`,
RG6 `$3447`, RG6 BASIC `$3625`, SG6 `$3206`, SG6 BASIC
`$33E4` — todos abaixo de `$4000`.

Pasta final com exatamente 40 itens, sem `__pycache__`.

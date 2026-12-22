# Killer Whale — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 547 da frente ZX 81 - MC 1000. A baleia come peixes
debaixo da água e precisa subir à superfície para respirar antes
que o ar acabe.

## Origem e troca declarada

O cogitado da sequência era **Lafayettemen Apprentice Rat**, sem
edição ZX81/TS1000 confirmada nas buscas. Pela regra da frente, foi
convertido um clássico TS1000 confirmado ainda não convertido, com
a troca declarada aqui e no cabeçalho do fonte:

- **Killer Whale**, jogo da fita **2K Games Pack**, da **Softsync,
  1982**, para TS1000 sem expansão (2K). A descrição pública do
  pacote diz: antes de subir para respirar, a baleia deve comer o
  máximo possível ("Before surfacing for air, the whale must eat
  as much as possible"). Não é Spectrum nem ZX80.
- Anti-duplicado rigoroso de título, slug e variantes com/sem hífen
  (`killer-whale` livre) e de fonte+edição no `CATALOGO-ZX81.md`,
  no `repo/` e em todas as `sequencia-*/`. Os outros jogos da mesma
  fita (Astrowalk, Monster Masher, Dragon Slayer, Star Blaster e o
  já convertido Copter Patrol) são jogos distintos.
- A pasta reservada `cogitado-lafayettemen-apprentice-rat/` foi
  renomeada para `killer-whale/` só depois de confirmar o destino
  livre, sem colisão com as pastas paralelas da sequência.
- Sem ROM, código, arte ou listagem copiados; a mecânica foi
  recriada a partir da descrição pública, com as adaptações abaixo.

## Como jogar

- Arena de 20x10: a baleia nada num mar com três peixes que nadam
  para a esquerda e reentram pela direita. Encostar num peixe o
  come: **50 pontos**.
- **O/P/A/Z** move a baleia; **M** avança 2 casas na direção do
  último movimento horizontal. No joystick 1: direções movem e o
  fogo avança. Quem começa escolhe o controle, sem misturar;
  **Q é inerte no teclado** (é o "baixo" do joystick 1).
- O ar (40) drena debaixo da água e reabastece na superfície
  (fileira de cima). Ficar sem ar custa uma vida. São 3 vidas.
- **A** no título: nível fácil/normal/difícil — peixes mais
  rápidos e dreno de ar mais rápido nos níveis altos; no difícil
  um tubarão persegue a baleia e o toque custa uma vida.
- **B** no título: cota de **10 ou 14 peixes**. Na metade da cota
  ganha uma vida extra; cumprir a cota rende bônus de 300 mais
  100 por vida restante.
- **H** ajuda. **ESPAÇO** pausa: ENTER volta, R recomeça, T título.
- Textos em pt-BR sem acentos.

## Adaptações declaradas

Do original só consta a descrição pública do pacote (comer o
máximo antes de subir para respirar, em 2K). Nesta conversão a
arena, os peixes nadando, o medidor de ar, o avanço com M, o
tubarão do difícil, a cota de 10/14 peixes, os níveis, vidas,
pontos e bônus são adaptações declaradas do conjunto. Desenho,
fonte 3x5 e sons são próprios do conjunto MC-1000.

## Versões e fitas

Mesmo fonte C (`src/killer-whale.c`), três versões, cada uma com
build gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds, 12 fitas
WAV/CAS, com `.bin` e `.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `killer-whale` | `killer-whale-basic` |
| RG6 fiel preto sobre branco (`-DMONO`) | `killer-whale-mono` | `killer-whale-mono-basic` |
| SG6 em blocos (`-DSG6`) | `killer-whale-sg6` | `killer-whale-sg6-basic` |

## Técnica

- z88dk `+mc1000`, `-Cz--audio -Cz--fast`, máquina de 16 KB.
- Modo de jogo (gaming mode), IRQ própria, matriz de teclado direta
  via AY-3-8910 com registrador 7 reescrito a cada varredura.
- Desenho incremental: a arena só é redesenhada quando algo muda
  (baleia, peixes, tubarão); placar e linhas de informação só
  quando o conteúdo muda. Na SG6 o placar também é em blocos.
- `BSS_END` dos 6 builds, todos abaixo de `$4000`:
  CG6 gaming `$2E5B`, CG6 BASIC `$3039`, RG6 gaming `$2E80`,
  RG6 BASIC `$305E`, SG6 gaming `$2E8F`, SG6 BASIC `$306D`.

## Previews e smoke

6 previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png` e `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py`, sem pokes, com piloto que persegue os
peixes, sobe para respirar quando o ar baixa, joga pelo teclado
até cumprir a cota, joga pelo joystick, testa a morte por falta
de ar até a derrota, pausa ENTER/R/T, Q inerte, vida extra na
metade e bônus:

- CG6: **85/85**
- RG6: **86/86** (checagem extra preto sobre branco)
- SG6: **85/85**

## Ressalvas

- SG6 é tela cheia em blocos; placar e textos são em blocos 3x3,
  legíveis mas grosseiros, como no restante do conjunto.
- As fitas usam `-Cz--fast`; em hardware real, se a carga falhar,
  usar a reserva BASIC ou regravar em velocidade normal.
- Pasta final com 40 itens, sem `__pycache__`.

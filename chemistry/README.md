# Chemistry — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O cogitado da sequência 257 era **"The Farmer and His
Sons"** (fábula de Esopo). Nas buscas não apareceu
edição ZX81/TS1000 confirmada desse título — só a fábula
(o pai diz aos filhos que há um tesouro enterrado na
vinha; cavando em busca dele, eles colhem a maior safra
já vista). Sem edição confirmada, foi feita a troca
declarada por um type-in ZX81 ainda não convertido.

**Substituto: Chemistry**, de Dominic Stocqueler, type-in
ZX81 publicado em *Home Computing Weekly* nº 2, **15 de
março de 1983, p. 25** (índice de type-ins da revista,
com a máquina ZX81 registrada para o programa; na mesma
página constam Trap, Mastermind e Starship, também ZX81).

O slug `chemistry` estava livre no catálogo, em `repo/` e
em todas as `sequencia-*/` (conferido antes de fixar,
incluindo variantes com e sem hífen e a fonte
revista+edição+página; nenhum outro Chemistry). A pasta
reservada `the-farmer-and-his-sons/` foi renomeada para
`chemistry/` só após confirmar que o destino não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a
mecânica foi recriada a partir do título, com as
adaptações declaradas abaixo.

## Como jogar

Você é o frasco num laboratório (arena 16×9) e as gotas
de reagente caem do topo. Apanhe na ordem da fórmula:
**A, depois B, depois C, e recomeça** — o líquido do
frasco muda para a cor do reagente pedido e o placar
mostra a letra depois do sinal `>`. Gota certa vale 50
pontos e fechar a fórmula (A+B+C) dá +100. Gota errada
apanhada, ou gota certa perdida no chão, custa uma vida
(são 3); gota errada que cai no chão não faz mal. A cada
cinco gotas vem um catalisador dourado: vale 100, desvia
de lado a cada três fileiras e cair não custa vida.
**M/fogo** agita o frasco e limpa as gotas erradas do ar
— são 3 cargas por jogo, e agitar sem gota errada no ar
perde a carga. Na metade da cota as gotas aceleram.
Cumprir a cota dá bônus de +300, mais +100 por vida
restante.

- **A** no título: nível (fácil/normal/difícil) — gotas
  mais rápidas e surgimento mais frequente.
- **B** no título: cota de 8 ou 12 acertos.
- **H** no título: ajuda.
- **ESPAÇO** durante o jogo: pausa (ENTER volta, R
  recomeça, T volta ao título).

Adaptações declaradas em relação ao original: a química
vira arena de células com frasco livre, gotas A/B/C caindo
na ordem da fórmula, catalisador dourado, agitar para
limpar as gotas erradas com cargas limitadas, pontuação,
cota com bônus, vidas, níveis, pausa e ajuda no padrão
das conversões.

Controles: quem começa escolhe o controle e não se
mistura. Teclado: **O/P** anda para esquerda/direita,
**A/Z** sobe/desce, **M** agita o frasco. Joystick 1:
direções anda, fogo agita. A tecla **Q** é inerte no
teclado, pois é o "baixo" do joystick 1. Textos em
pt-BR sem acentos.

## Versões e fitas

O mesmo fonte C gera três versões, cada uma com fita
principal (gaming/TLOAD) e fita reserva (BASIC,
LOAD+RUN): 6 builds, 12 fitas WAV/CAS.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `chemistry.wav` / `chemistry.cas` | `chemistry-basic.wav` / `chemistry-basic.cas` |
| RG6 fiel (preto sobre branco) | `chemistry-mono.wav` / `chemistry-mono.cas` | `chemistry-mono-basic.wav` / `chemistry-mono-basic.cas` |
| SG6 em blocos | `chemistry-sg6.wav` / `chemistry-sg6.cas` | `chemistry-sg6-basic.wav` / `chemistry-sg6-basic.cas` |

BSS_END dos seis builds (limite $4000, 16 KB), conferidos
no `build.sh`:

| Build | BSS_END |
|---|---|
| chemistry | $34A1 |
| chemistry-basic | $367F |
| chemistry-mono | $34CC |
| chemistry-mono-basic | $36AA |
| chemistry-sg6 | $34AF |
| chemistry-sg6-basic | $368D |

Modo de jogo (gaming mode), IRQ própria, matriz de
teclado direta via AY-3-8910 com reg7 reescrito a cada
varredura e desenho incremental (só as células que
mudam são redesenhadas). Na CG6: fundo verde, frasco
azul com líquido da cor do reagente pedido, gotas azul
(A), vermelha (B) e amarela (C), catalisador dourado e
textos amarelos. Na SG6 cada bloco tem uma cor só,
então o placar e os desenhos são em blocos semigrafados
sobre fundo preto.

## Previews e smoke test

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`,
`preview-title.png`, `preview-title-mono.png` e
`preview-title-sg6.png`.

Smoke test sem pokes (`tests/smoke_z80.py`), tudo verde
nas três versões: CG6 91/91, RG6 92/92 (com a checagem
extra de preto sobre branco) e SG6 91/91. O roteiro
cobre título, A nível, B cota, H ajuda, início no
teclado, Q inerte, andar O/P e A/Z, agitar com M
gastando carga, gota descendo, piloto ficando na
fileira de baixo, indo à coluna da gota certa mais
baixa e saindo da coluna de gota errada até cumprir a
cota (com metade da cota), vitória e bônus, derrota
parado no difícil até zerar as vidas, pausa com
ENTER/R/T, cota 12 e joystick 1 (inclusive o baixo via
Q) cumprindo a cota, além de porta de vídeo, ausência
de violação de direção do AY reg7 e BSS < $4000.

O smoke prova comportamento e desenho em simulação Z80;
não prova carga de fita, som, teclado/joystick físicos
nem temporização em hardware real. Ressalvas: a SG6 é
global (não mistura texto e blocos célula a célula) e o
EMU1000 não renderiza SG6; as fitas foram geradas com
`-Cz--fast`, e para hardware real pode ser preciso
recompilar sem essa opção. O comportamento é descrito
de forma neutra, sem afirmação de teste em hardware.

## Arquivos

Pasta completa com 40 itens: `README.md`, `build.sh`,
`src/chemistry.c`, `tests/smoke_z80.py`, 6 previews e,
por build (6), executável, `.bin`, `.cas`, `.map` e
`.wav`.

Nada foi publicado no GitHub e nada foi tocado em
catálogo, `repo/` ou anexos.

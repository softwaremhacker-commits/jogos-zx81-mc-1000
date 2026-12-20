# Panic (ZX81) para MC-1000

Preparado por Marcelo Coelho Silva.

## Origem e troca declarada

O titulo cogitado era "The Ass in the Lion's Skin" (fabula de
Esopo). Nas buscas nao apareceu edicao ZX81/TS1000 confirmada
com esse nome, apenas a fabula e recontagens dela. Aplicou-se
a troca declarada: a pasta reservada
`the-ass-in-the-lions-skin/` foi renomeada para `panic/` so
apos reconferir que o destino nao existia.

Substituto: **Panic**, type-in da secao ZX-81 de *Sinclair
Programs*, outubro de 1983, pagina 28, conforme o sumario da
edicao. O autor nao foi localizado no material consultado
(OCR da edicao), e isso fica declarado sem inventar nome.
E distinto de Space Panic e de Panic HR, ja convertidos em
sequencias anteriores. Antes de fixar o substituto, slug,
titulo, variantes com e sem hifen e a fonte
revista+edicao+pagina foram conferidos contra o catalogo
ZX81, o repo e todas as pastas `sequencia-*/` (inclusive a
229): sem repeticao.

Nenhuma ROM, codigo, arte ou listagem original foi copiada.
A mecanica foi recriada a partir do titulo e do genero
publico de plataformas com escadas e buracos, com as
adaptacoes declaradas abaixo. A descricao detalhada do
original de 1983 nao foi localizada; nao se afirmam
detalhes nao confirmados dele.

## Como jogar

O heroi anda por 4 andares ligados por escadas, apanhando
chaves e fugindo do monstro que o persegue pelos andares e
escadas.

- **O/P** anda, **A/Z** sobe/desce escada (so nas escadas).
- **M** (fogo) cava um buraco no piso, custando 2 de
  folego. Monstro que pisa no buraco cai um andar, fica
  atordoado e vale +50. Cavar com o monstro ao lado, na
  direcao encarada, derruba ele na hora.
- Chave vale +25 e repoe folego. O folego drena sem parar;
  zerado, perde uma vida. Monstro encostando tambem tira
  vida. Sao 3 vidas.
- Na metade da cota o monstro acelera.
- Cota: **8 ou 12 chaves** (tecla **B** no titulo).
  **A** muda o nivel (facil/normal/dificil), **H** ajuda.
- Bonus ao vencer: 100 por vida restante e 2 por ponto de
  folego restante.
- **ESPACO** pausa; na pausa, **ENTER** volta, **R**
  recomeca, **T** volta ao titulo.
- Quem comeca escolhe o controle: ENTER/M joga no teclado,
  qualquer direcao/fogo do joystick 1 joga no joystick.
  Nao misture os dois no meio do jogo. **Q** e inerte no
  teclado, porque e o "baixo" do joystick 1.
- Textos em pt-BR sem acentos, no padrao da serie.

## Versoes e fitas

O mesmo fonte C (`src/panic.c`) gera tres versoes:

- **CG6 colorida**: heroi e chaves amarelos, monstro e
  escadas vermelhos, sobre verde.
- **RG6 fiel monocromatica** (`-DMONO`): preto sobre branco.
- **SG6 em blocos** (`-DSG6`): placar tambem em blocos.

Cada versao tem a fita principal em modo de jogo (TLOAD,
`-subtype=gaming`) e a reserva BASIC (`LOAD` + `RUN`):
6 builds, 12 fitas WAV/CAS, com `.bin` e `.map` ao lado.

| Build | Fitas | BSS_END |
|---|---|---|
| panic | panic.wav / panic.cas | $3329 |
| panic-basic | panic-basic.wav / panic-basic.cas | $3507 |
| panic-mono | panic-mono.wav / panic-mono.cas | $3354 |
| panic-mono-basic | panic-mono-basic.wav / panic-mono-basic.cas | $3532 |
| panic-sg6 | panic-sg6.wav / panic-sg6.cas | $32E8 |
| panic-sg6-basic | panic-sg6-basic.wav / panic-sg6-basic.cas | $34C6 |

Todos os BSS_END abaixo de $4000, conferidos no `build.sh`
(z88dk `+mc1000` local do projeto Freeway, com
`-Cz--audio -Cz--fast`). Modo de jogo, IRQ propria, matriz
de teclado direta via AY-3-8910 com reg7 reescrito e
desenho incremental.

## Testes

Smoke `tests/smoke_z80.py`, sem pokes, nas tres versoes,
tudo verde: CG6 69/69, RG6 70/70 (checagem extra preto
sobre branco) e SG6 69/69. O piloto automatico vence a cota
de 8 chaves no teclado e no joystick, cavando buracos; o
teste cobre tambem titulo A/B/H, ajuda, pausa
ESPACO/ENTER/R/T, Q inerte, derrota parado e BSS.

Os 6 previews (`preview.png`, `preview-mono.png`,
`preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`) foram
gerados pelo smoke e conferidos visualmente.

Ressalvas: o smoke nao prova a fita, as cores exatas, o
ritmo nem a leitura real de teclado/joystick no MAME4droid
— isso e teste do Marcelo. A versao SG6 nao tem teste em
hardware real e o EMU1000 nao renderiza SG6.

Nada foi publicado no GitHub e nada foi tocado em
catalogo/repo/anexos; o fechamento e do coordenador.

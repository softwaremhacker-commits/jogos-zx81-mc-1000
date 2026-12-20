# TYRANT OF ATHENS — Sinclair ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 52 do conjunto **ZX 81 - MC 1000**. Recriação original,
escrita do zero em C (z88dk, alvo `+mc1000`), a partir de
descrições públicas. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado.

## Troca declarada: Match Day → Tyrant of Athens

O pedido era **Match Day**, mas as descrições públicas consultadas
**não confirmam edição ZX81** dele: é o jogo de futebol da Ocean
de 1984 (Jon Ritman), com plataformas confirmadas ZX Spectrum,
Amstrad CPC e PCW, BBC Micro, Commodore 64 e MSX — sem ZX81.
Por isso houve **troca** para um clássico ZX81 confirmado ainda
não convertido: **Tyrant of Athens** (M.C. Lothlorien, estratégia
para o ZX81 16K e Spectrum, anunciado na época como o jogo mais
vendido da casa). O slug `tyrant-of-athens` estava livre nos slugs
do repositório e na pasta da sequência 52, sem repetir Emlyn
Hughes International Soccer, Sensible Soccer e Kick Off — e fora
do tema futebol, para não colidir com os substitutos já reservados
na sequência.

Nas descrições públicas, o núcleo é governar **Atenas no século V
a.C.**, cercada por cidades gregas hostis e pelo Império Persa,
sobrevivendo tempo bastante para torná-la o Estado mais temido do
Mediterrâneo. É esse núcleo que esta conversão recria.

## O jogo

Cada ano tem duas fases:

- **Planejamento:** decida quantas **tropas** treinar, quantos
  **navios de guerra** e **mercantes** construir, quantos
  **aliados** recebem cidadania ateniense (até metade deles) e
  quanta **comida importar ou exportar** (o preço varia a cada
  ano). O custo total sai do tesouro ao confirmar em **FIM DO
  ANO** — encomenda acima do tesouro é recusada — e os reforços
  só chegam no **fim do ano**, como no original. Tropas são no
  máximo cerca de **1/3 da população**.
- **Batalhas:** 2–3 ataques por ano, por terra e por mar. Em cada
  um, **lute** ou **pague** o invasor para ir embora (pagar custa
  prestígio: alguns aliados se afastam). Vencer traz **tributo** e
  **novos aliados**, mas sempre com baixas; perder custa tropas ou
  navios e o tesouro é saqueado.

No fim do ano entram a **colheita** (cada habitante que não é
tropa produz de 0,7 a 1,3 unidade, conforme o ano), o **consumo**
(1 unidade por habitante), as **minas de prata (4.000 talentos,
como no original)**, o comércio dos mercantes e os reforços
encomendados. **Fome** (estoque abaixo de 1/4 da população) e
tesouro saqueado abaixo de zero geram **desastres**; com **3
desastres o governante é deposto**. Vence quem reinar **10 anos ou
mais com 2,5 vezes mais vitórias que derrotas** — ou ficar
virtualmente invulnerável; fraqueza total e derrotas demais
também encerram o reinado. O **nível é ajustável no título**
(tecla `A`, 1 a 3; nível maior = invasores mais fortes).

## Controles

Quem começa escolhe o controle, e não se mistura no meio da
partida (o joystick 1 divide linhas com o teclado; **Q é o baixo
do joystick 1**):

- **Título:** `H` ajuda; `A` muda o nível (1–3); `M`, espaço ou
  ENTER começa pelo **teclado**; o **fogo do joystick** começa
  pelo joystick.
- **Teclado:** `O`/`K` movem o cursor, `A`/`L` diminuem/aumentam
  a encomenda (segurar repete), `M` confirma — numa linha de
  encomenda, desce para a próxima; em **FIM DO ANO**, fecha o ano.
- **Joystick 1:** direções movem/ajustam, fogo confirma.
- Nas batalhas, qualquer direção alterna **LUTAR/PAGAR** e o
  botão confirma; no relatório do ano, `M`/fogo continua.
- **T** abandona para o título.

## Versões e fitas

Três versões do mesmo fonte, cada uma com a fita principal
(modo de jogo, `TLOAD`) e a alternativa BASIC (`LOAD` + `RUN`),
em WAV e CAS gerados com `-Cz--fast`:

| Versão | Modo de vídeo | Fitas |
|---|---|---|
| Colorida | CG6 128×192, 4 cores (CSS=0, porta $80=$98) | `tyrant-of-athens.wav/.cas`, `tyrant-of-athens-basic.wav/.cas` |
| Fiel monocromática | RG6/HGR 256×192 (porta $80=$9E) | `tyrant-of-athens-mono*.wav/.cas` |
| Blocos | SG6 64×48 elementos (porta $80=$60) | `tyrant-of-athens-sg6*.wav/.cas` |

Na versão CG6 o mar é azul, a colina é verde, o templo é amarelo
e os navios são vermelhos. Na versão SG6 a tela é toda de blocos
(o pino A/S é global na porta $80, sem misturar texto com
blocos): placar, painel e menu são desenhados em letras de bloco.
**O EMU1000 não renderiza SG6**; essa versão foi conferida no
harness próprio do smoke test, pelo datasheet do MC6847.

Para carregar: copie o WAV para a pasta das ROMs, inicie a
máquina até o prompt do BASIC, monte e rebobine a fita, digite
`TLOAD` e dê Play; ou monte a fita `-basic`, digite `LOAD`, dê
Play e depois `RUN`.

## Tamanhos (limite duro de 16 KB)

| Binário | Bytes | BSS_END |
|---|---|---|
| `tyrant-of-athens.bin` | 13676 | $366C |
| `tyrant-of-athens-basic.bin` | 13429 | $384A |
| `tyrant-of-athens-mono.bin` | 13717 | $3695 |
| `tyrant-of-athens-mono-basic.bin` | 13470 | $3873 |
| `tyrant-of-athens-sg6.bin` | 13569 | $3601 |
| `tyrant-of-athens-sg6-basic.bin` | 13322 | $37DF |

BSS abaixo de $4000 nos seis builds, conferido pelo `build.sh`.

## Adaptações e limites

- A troca Match Day → Tyrant of Athens está declarada acima e no
  cabeçalho do fonte: Match Day não teve edição ZX81 confirmada
  nas descrições públicas.
- Valores próprios desta conversão: estado inicial (tesouro
  5.000, população 10.000, tropas 1.200, navios 25, mercantes 10,
  aliados 600, comida 10.000), preços (tropa 3, navio de guerra
  120, mercante 80 talentos; comida 20–40 por 100 unidades),
  força e número dos ataques, baixas, tributos, saque, renda de
  40 talentos por mercante, crescimento populacional de 1% ao ano
  sem fome e pontuação. Mantidos das descrições públicas: minas
  de 4.000/ano, teto de tropas de ~1/3 da população, cidadania
  para até metade dos aliados, consumo de 1 por habitante,
  reforços só no ano seguinte, 3 desastres e a vitória aos 10
  anos com 2,5× mais vitórias que derrotas.
- Simplificações declaradas: colheita de 0,7–1,3 por produtor
  (o original cita 0,5–1,5), fome quando o estoque cai abaixo de
  1/4 da população, encomenda limitada ao tesouro disponível,
  pagar o invasor não conta como vitória nem derrota, e aos 14
  anos o reinado é julgado pela maioria simples de vitórias.
- Desenhos, fonte, sons e textos são próprios desta conversão.
- Modo de jogo do MC-1000 na fita principal: página de variáveis
  reinicializada, placar espelhado nas variáveis do modo, IRQ da
  ROM não encadeada e tick próprio; matriz do teclado lida direto
  pelo AY-3-8910, com o registrador 7 reescrito a cada varredura;
  desenho incremental (linhas do menu, cursor e painel só
  redesenham quando mudam).
- As fitas usam `-Cz--fast`, pensado para emulador; em hardware
  real pode ser preciso regerar sem o `--fast`.

## Testes

`tests/smoke_z80.py` roda o binário num emulador Z80 com a matriz
de teclado simulada, o mesmo roteiro nas três versões, jogando de
verdade e sem pokes: título, `A` girando o nível 1→2→3→1, ajuda,
início pelo teclado, **10 anos de bom governo** (encomendas pelo
menu, batalhas lutadas) fechando sem desastre até a vitória com
25 vitórias e nenhuma derrota, encomenda acima do tesouro
recusada, em máquina fresca **exportar toda a comida por 3 anos**
gerando 3 fomes e a deposição, volta ao título e, em outra
máquina fresca, início pelo fogo do joystick, cursor com Q/I,
ajuste com a direita, **pagamento do primeiro invasor** evitando
a batalha, luta nas demais e reforços chegando no ano 2 —
**34/34 verificações em cada versão** (CG6, RG6 e SG6), com
previews de título e de jogo gerados do próprio teste e
conferidos visualmente.

O que o smoke **não** prova: carregamento real da fita, cores e
ritmo exatos no MAME4droid/hardware, leitura do joystick físico e
a renderização SG6 fora do harness (o EMU1000 não renderiza SG6).
Isso só o teste na máquina/emulador do usuário confirma.

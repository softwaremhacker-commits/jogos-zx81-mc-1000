# Alphanumerics — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

Conversão da sequência 342 da frente ZX 81 - MC 1000: jogo de pensar
de letras e números num estúdio de TV, com telão de fichas, duas
mesas, apresentador e uma ampulheta que rouba tempo.

## Origem e troca declarada

O cogitado da sequência era a fábula de Esopo **"The Cat and the
Bear"**, mas nenhuma edição ZX81/TS1000 dela foi localizada nas
buscas. Vale, portanto, a troca declarada: o substituto é
**Alphanumerics**, type-in ZX81 de **Darren-John Norbury**, de
Andover, publicado na **ZX Computing, fevereiro/março de 1986,
p. 116**. O corpo da edição foi conferido: jogo de pensar para 1 ou
2 jogadores, com rodadas de letras (escolher vogal ou consoante até
juntar 9 letras) e rodadas de números (5 números e um alvo),
vencendo o maior placar.

Anti-duplicado rigoroso: o título/slug `alphanumerics` estava livre
no catálogo, em `repo/` e em todas as `sequencia-*/`, com e sem
hífen, conferindo também revista+edição+página e o corpo das
edições. Descartados no caminho, entre outros: Stopwatch (no corpo
é ZX-80), Cover the Box (é Shut the Box, já convertido), Fire
Brigade (no corpo é Fire Escape, já convertido), Clearance,
Generate e Amaze (Spectrum) e Alphabetical Sorting (já convertido).
A pasta reservada `cogitado-cat-bear/` só foi renomeada para
`alphanumerics/` depois de confirmado o destino livre.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica foi
recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

As rodadas alternam letras e números, contra o relógio:

- **Letras**: faça 9 escolhas entre **VOGAL** e **CONSOANTE** (no
  máximo 4 vogais e 6 consoantes; o excedente vira o outro tipo).
  Com as 9 letras no telão, escolha entre 4 cartões a palavra que
  pode ser formada com elas.
- **Números**: 5 números sorteados e um alvo; escolha entre 4
  cartões a conta que acerta o alvo (multiplicação aparece com `X`).

Acerto vale `50 + 25 × nível + segundos restantes`. Erro ou tempo
esgotado custa uma vida e mostra a resposta certa. São 3 vidas;
ao atingir metade da cota ganha-se uma vida extra; completar a cota
rende bônus de 300 + 100 por vida restante. Uma ampulheta cruza o
topo do estúdio e rouba 5 segundos.

No título: **A** alterna o nível (fácil/normal/difícil — muda
palavra, conta e tempo: 30/25/20 s por rodada), **B** alterna a
cota (**6 ou 10 acertos**) e **H** abre a ajuda. **ENTER** começa
pelo teclado; começar pelo joystick 1 fixa o controle nele — quem
começa escolhe, sem misturar. Controles: O/P esquerda/direita,
A/Z sobe/desce, M confirma (joystick 1 equivalente). **Q** é inerte
no teclado. **ESPAÇO** pausa; na pausa, ENTER volta, R recomeça e
T volta ao título. Textos em pt-BR sem acentos.

## Adaptações declaradas

- Partida solo curta contra o relógio, em vez do duelo de placar
  para 1 ou 2 jogadores do original.
- Nas letras, em vez de montar a palavra livremente, escolhe-se a
  palavra formável entre 4 cartões; as letras da palavra-alvo são
  entregues primeiro no tipo pedido, garantindo que ela sempre sai
  das 9 fichas. Palavras pt-BR próprias (12 no total, por nível) e
  distratores gerados por variantes que não saem das letras.
- Nos números, a conta certa usa o número grande (25/50/75/100) e
  um pequeno (1 a 9); fácil soma/subtrai, normal inclui
  multiplicação e difícil só multiplica.
- Cenário de estúdio de TV, ampulheta que rouba 5 s, tempo por
  rodada, pontos, vidas, cota 6/10 e bônus são acréscimos da
  conversão, no padrão da frente.

## Versões e fitas

Mesmo fonte C (`src/alphanumerics.c`), três versões, cada uma com a
fita principal gaming/TLOAD e a reserva BASIC (LOAD+RUN) — 6
builds, 12 fitas WAV/CAS, com `.bin` e `.map`:

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `alphanumerics` | `alphanumerics-basic` |
| RG6 fiel preto sobre branco (`-DMONO`) | `alphanumerics-mono` | `alphanumerics-mono-basic` |
| SG6 em blocos (`-DSG6`) | `alphanumerics-sg6` | `alphanumerics-sg6-basic` |

Cada variante tem executável sem extensão, `.bin`, `.cas`, `.map` e
`.wav`. Recompilar com `./build.sh` (z88dk `+mc1000` local do
Freeway, `-Cz--audio -Cz--fast`), que confere `BSS_END < $4000`
nos seis builds:

| Build | BSS_END |
|---|---|
| `alphanumerics` | `$3DD4` |
| `alphanumerics-basic` | `$3FB2` |
| `alphanumerics-mono` | `$3D63` |
| `alphanumerics-mono-basic` | `$3F41` |
| `alphanumerics-sg6` | `$3D67` |
| `alphanumerics-sg6-basic` | `$3F45` |

## Técnica e testes

Modo de jogo, IRQ própria, matriz AY direta com reg7 reescrito e
desenho incremental, no padrão da frente.

Smoke `tests/smoke_z80.py`, sem pokes, verde nas três versões
gaming: **CG6 100/100, RG6 101/101** (a checagem extra é o preto
sobre branco) **e SG6 100/100**, cobrindo título, nível, cota,
ajuda, escolha das 9 letras, acerto/erro, ampulheta, metade com
vida extra, cota e bônus, tempo esgotado, pausa ENTER/R/T, cota 10,
nível difícil, joystick, derrota e `BSS_END < $4000`. Os 6 previews
(`preview*.png`, título e jogo de cada versão) foram conferidos
visualmente.

Ressalvas: a SG6 é tela cheia em blocos semigáficos e o EMU1000
não a renderiza; o smoke em emulador não prova fita, som, teclado
físico nem hardware real; as fitas usam `-Cz--fast`, que pode
exigir recompilar sem essa opção para hardware real.

Pasta final com 40 itens, sem `__pycache__`.

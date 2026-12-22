# On Your Marks — ZX81 → MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 588 da frente ZX 81 - MC 1000. As quatro provas da
suíte educacional rodam em rotação: ache a tecla, sapo vezes,
atire no número e dezena/unidade.

## Origem e troca declarada

Cogitado da sequência: **Molallamen Apprentice Rat**. Não há
edição ZX81/TS1000 confirmada desse título nas buscas (nenhum
jogo ZX81 localizado com esse nome), portanto vale a regra de
troca.

Substituto: **On Your Marks**, suíte educacional para crianças
de 6 a 10 anos, escrita para o ZX81 16K, resenhada em
*ZX Computing*, dezembro de 1982/janeiro de 1983, pp. 61–64.
O corpo da edição confere: "ON YOUR MARKS is a suite of
educational programs for children aged six to 10. Written for
the 16K ZX81, the programs aim to make the maximum use of the
graphics capabilities of the computer." O menu da suíte no
corpo da edição é: 1 FIND THE KEY, 2 FROGS MULTIPLICATION,
3 SHOOT THE NUMBER, 4 TENS AND LIMITS. Não é Spectrum nem
ZX80 (a mesma edição traz programas dos três; este é 16K ZX81).

Anti-duplicado: título, slug `on-your-marks`, variantes com e
sem hífen e fonte+edição+páginas livres nos três catálogos
(CATALOGO-ZX81.md, catalogo-faixa-b.md, catalogo-faixa-c.md),
no repo e em todas as sequencia-*/. A pasta reservada foi
renomeada para o slug final ao decidir o substituto e as
pastas de sequencia-587/ e sequencia-588/ foram reconferidas
antes de finalizar, sem colisão.

Nenhuma ROM, código, arte ou listagem foi copiada; a mecânica
foi recriada a partir do título e da descrição pública, com as
adaptações declaradas abaixo.

## Como jogar

As quatro provas do menu original rodam em rotação, cada uma
com 4 cartões de resposta:

1. **Ache a Tecla** (FIND THE KEY): a letra pedida entre 4 letras.
2. **Sapo Vezes** (FROGS MULTIPLICATION): multiplicação de 2 a 9;
   as moedas de ouro viram sapos com o tempo — o contador M
   desce com o relógio e cada moeda restante vale 2 pontos.
3. **Atire no Número** (SHOOT THE NUMBER): o número pedido
   entre 4 números próximos.
4. **Dezena e Unidade** (TENS AND LIMITS): soma de dois números;
   primeiro a dezena do resultado, depois a unidade.

- Acerto vale 100 pontos (+2 por moeda no sapo); erro ou tempo
  esgotado custa 1 das 3 vidas.
- Título: **A** nível (tempo por prova: fácil 20 s, normal 15 s,
  difícil 10 s), **B** cota (8 ou 12 acertos), **H** ajuda.
- Metade da cota dá vida extra; cumprir a cota dá bônus de
  300 + 100 por vida restante.
- Quem começa escolhe o controle, sem misturar: teclado
  (ENTER/M começa; O/P/A/Z move, M confirma, teclas 1–4
  respondem direto; Q é inerte no teclado, pois é o "baixo"
  do joystick 1) ou joystick 1 (direções e fogo).
- Pausa com ESPAÇO: ENTER volta, R recomeça, T volta ao título.
- Textos em pt-BR sem acentos.

## Adaptações declaradas

- A suíte original é um menu de programas educacionais; aqui as
  quatro provas do menu viram rodadas em rotação de um jogo só,
  com vidas, cota, nível e placar no padrão do conjunto.
- Find the Key vira escolher a letra pedida entre 4 cartões
  (no original, achar a tecla no teclado).
- Frogs Multiplication mantém as moedas de ouro que viram sapos
  com o tempo, como bônus decrescente.
- Tens and Limits vira soma pedindo dezena e depois unidade.

## Versões e fitas

Mesmo fonte C (`src/on-your-marks.c`), três variantes, cada uma
com fita principal gaming/TLOAD e reserva BASIC (LOAD+RUN):
6 builds, 12 fitas WAV/CAS, além de `.bin`/`.map`.

| Variante | Gaming | BASIC |
|---|---|---|
| CG6 colorida | `on-your-marks` | `on-your-marks-basic` |
| RG6 fiel preto sobre branco (`-DMONO`) | `on-your-marks-mono` | `on-your-marks-mono-basic` |
| SG6 em blocos, placar em blocos (`-DSG6`) | `on-your-marks-sg6` | `on-your-marks-sg6-basic` |

`./build.sh` recompila os seis e confere `BSS_END < $4000`:

| Build | BSS_END |
|---|---|
| on-your-marks | $2D9E |
| on-your-marks-basic | $2F7C |
| on-your-marks-mono | $2DC1 |
| on-your-marks-mono-basic | $2F9F |
| on-your-marks-sg6 | $2F36 |
| on-your-marks-sg6-basic | $3114 |

## Técnica

Modo de jogo com IRQ própria; matriz de teclado direta via
AY-3-8910, reescrevendo o registrador 7 a cada varredura;
desenho incremental (só linhas que mudam); som pelo AY sem
bloquear o jogo.

## Previews e smoke

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`.

Smoke `tests/smoke_z80.py`, sem pokes, verde nas três versões
(CG6 93/93; RG6 94/94, com a checagem adicional preto sobre
branco; SG6 93/93), cobrindo título, nível, cota, ajuda, as
provas em rotação, acerto, metade da cota com vida extra,
bônus, tempo esgotado, pausa (ENTER/R/T), teclado com Q inerte,
joystick 1 e derrota.

## Ressalvas

Validação em simulação Z80 (smoke) e previews gerados dela;
sem teste em hardware real nem no EMU1000 nesta conversão.
Fitas WAV rápidas (`--fast`).

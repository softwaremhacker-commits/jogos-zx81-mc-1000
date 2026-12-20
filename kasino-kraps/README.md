# Kasino Kraps — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 71 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Persona 5**, mas não se confirmou edição ZX81
dele nas descrições públicas: é da Atlus/P-Studio, lançado em 2016
para PS3 e PS4 (depois Switch, PS5, Windows e Xbox), sem nenhuma
edição Sinclair. No lugar entrou **Kasino Kraps** (Timex Computer
Corporation, ZX81 16K, 1983), clássico confirmado do ZX81 e ainda
não convertido no conjunto (conferido nas pastas já convertidas e
nas outras pastas da sequência 71 antes de codar).

## O jogo

Mesa completa de craps de cassino, com várias apostas simultâneas e
prêmios fiéis aos de cassino, como nas descrições públicas do
original. Saldo inicial **200**, meta **1000**, ficha de **5/10/25**
(**D** no título escolhe; **H** mostra a ajuda). Oito categorias:

- **PASS** (1:1) — no tiro inicial, 7/11 ganha e 2/3/12 perde;
  outro total vira o **ponto**, que deve repetir antes de sair 7.
- **DONT** (1:1) — o inverso do pass; o 12 inicial empata.
- **FIELD** (1:1) — ganha com 2/3/4/9/10/11/12; o 2 paga 2:1 e
  o 12 paga 3:1.
- **ANY7** (4:1) — ganha se sair 7. **CRAPS** (7:1) — 2/3/12.
- **HARD6/HARD8** (9:1) — ganha só com o par 3+3 / 4+4; perde no
  7 ou no total fácil.
- **BIG68** (1:1) — ganha com 6 ou 8; perde no 7.

Field, any7 e craps resolvem a cada rolagem; hard e big ficam na
mesa até resolver; pass/dont ficam até o ponto resolver e não podem
ser retiradas com o ponto marcado (nem entrar com ponto marcado).
Teto de 200 por categoria. Sem saldo para a ficha mínima e sem
aposta na mesa, a sessão acaba; bater 1000 vence a mesa.

Recriação original a partir das descrições públicas do original:
nenhuma ROM foi baixada e nenhum código, texto ou desenho original
foi copiado. Adaptações declaradas: oito categorias (o original
tinha mais tipos), BIG 6/8 combinado numa categoria só, ponto só se
marca havendo aposta pass/dont na mesa, aposta vencedora sai da
mesa, teto de 200 por categoria e meta de 1000 como moldura da
sessão.

## Controles

Quem começa escolhe o controle — não misture os dois no meio do jogo:

- **Teclado** (comece com **M**, espaço ou ENTER): **7/6** move o
  cursor, **8** aposta uma ficha, **5** retira uma ficha,
  **M**/espaço rola os dados, **P** pausa, **X** volta ao título.
- **Joystick 1** (comece com o fogo): cima/baixo move o cursor (o
  baixo é a linha do **Q** na matriz), direita aposta, esquerda
  retira, fogo rola os dados, fogo+baixo pausa.

## Versões e fitas

Três versões, cada uma em fita principal (modo de jogo, `TLOAD`) e
alternativa (BASIC, `LOAD` + `RUN`), em WAV e CAS — 12 fitas:

| Versão | Principal (TLOAD) | Alternativa (LOAD+RUN) |
|---|---|---|
| Colorida CG6 128×192 | `kasino-kraps.wav/.cas` | `kasino-kraps-basic.wav/.cas` |
| Fiel mono RG6/HGR 256×192 | `kasino-kraps-mono.wav/.cas` | `kasino-kraps-mono-basic.wav/.cas` |
| Blocos SG6 64×48 | `kasino-kraps-sg6.wav/.cas` | `kasino-kraps-sg6-basic.wav/.cas` |

Na SG6 o placar vai em letras de bloco (o A/S é global na porta
$80, sem mistura texto+blocos); o EMU1000 não renderiza SG6.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e rebobine
a fita (Gerenciador de Arquivos → Cassette), digite `TLOAD` e aperte
Play no Controle da Fita. Na fita alternativa, digite `LOAD`, Play, e
depois `RUN`. As fitas foram geradas com `-Cz--fast` (carga rápida de
emulador); para hardware real, regrave sem essa opção pelo
`build.sh`.

## Técnica

z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM,
desenho incremental (só o que muda), matriz de teclado direta pelo
AY-3-8910 com o registrador 7 reescrito a cada varredura. Limite duro
de 16 KB: BSS abaixo de $4000 nos seis builds, conferido no
`build.sh` (CG6 $2785/$2963, mono $27A9/$2987, SG6 $281A/$29F8).
Smoke test em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões, teclado e joystick, sem pokes): título,
ajuda, ficha, pausa, cursor, apostas nas oito categorias, rolagem
com resolução das apostas de um tiro, ponto marcado e resolvido,
volta ao título e joystick completo — 34 checks por versão, todos
OK.

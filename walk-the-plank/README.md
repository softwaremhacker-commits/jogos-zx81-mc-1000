# Walk the Plank — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 75 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Cities: Skylines**, mas não se confirmou
edição ZX81 dele nas descrições públicas (é um jogo de 2015, para
PC e consoles, sem edição Sinclair). No lugar entrou **Walk the
Plank** (Novus Software), clássico confirmado do ZX81 de 16K — a
resenha da época resume a regra: adivinhar um número ou ser
empurrado para fora do navio pirata, andando pela prancha a cada
erro — e ainda não convertido no conjunto (conferido nas pastas já
convertidas e nas outras pastas da sequência 75 antes de codar).

## O jogo

O capitão escolheu um **número secreto de 1 a 99** e o pirata está
na ponta da prancha, com um tubarão rondando o mar lá embaixo.
Monte seu palpite dígito a dígito e confirme: se acertar, o pirata
está salvo; se errar, ele **anda um passo pela prancha** e você
recebe a dica **MAIOR!** ou **MENOR!**, com o intervalo ainda
possível mostrado no topo ("ENTRE 51 E 99"). A prancha tem **8
passos**: no oitavo erro o pirata cai no mar e você perde uma das
**3 vidas**. Acertar vale **100 pontos mais 20 por passo que
sobrou** da prancha. Salve **5 piratas** para vencer e ficar com o
tesouro. Com busca binária (chutar sempre o meio do intervalo)
dá para acertar em no máximo 7 palpites — mas um palpite
descuidado aproxima o pirata da água.

Recriação original a partir das descrições públicas do original:
nenhuma ROM foi baixada e nenhum código ou desenho original foi
copiado — navio, prancha, pirata e desenhos são novos, seguindo a
regra pública (adivinhar o número ou andar pela prancha até cair).
Adaptações declaradas: número de 1 a 99, palpite montado dígito a
dígito, dica maior/menor com intervalo na tela, prancha de 8
passos, 3 vidas, 5 piratas para salvar e a pontuação acima.

## Controles

Quem começa escolhe o controle — não misture os dois no meio do jogo:

- **Teclado** (comece com **M**, espaço ou ENTER): **5/8** escolhe
  o dígito (dezena/unidade, sublinhado na tela), **7/6** sobe/desce
  o dígito, **M** ou espaço confirma o palpite, **P** pausa, **X**
  volta ao título. **H** no título mostra a ajuda.
- **Joystick 1** (comece com o fogo): esquerda/direita escolhe o
  dígito, cima/baixo mexe no dígito (o baixo é a linha do **Q** na
  matriz), fogo confirma o palpite, fogo+baixo pausa.

## Versões e fitas

Três versões, cada uma em fita principal (modo de jogo, `TLOAD`) e
alternativa (BASIC, `LOAD` + `RUN`), em WAV e CAS — 12 fitas:

| Versão | Principal (TLOAD) | Alternativa (LOAD+RUN) |
|---|---|---|
| Colorida CG6 128×192 | `walk-the-plank.wav/.cas` | `walk-the-plank-basic.wav/.cas` |
| Fiel mono RG6/HGR 256×192 | `walk-the-plank-mono.wav/.cas` | `walk-the-plank-mono-basic.wav/.cas` |
| Blocos SG6 64×48 | `walk-the-plank-sg6.wav/.cas` | `walk-the-plank-sg6-basic.wav/.cas` |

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
`build.sh` (CG6 $25CA/$27A8, mono $25F4/$27D2, SG6 $2594/$2772).
Smoke test em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões, teclado e joystick, sem pokes e sem ler o
número secreto): título, ajuda, pausa, edição do palpite dígito a
dígito, campanha completa salvando os 5 piratas por busca binária
usando só a dica maior/menor (800 pontos, 30 palpites, nenhuma
queda), volta ao título e joystick (escolher dígito, subir/descer
com Q no baixo, confirmar com fogo, pausa) — 38 checks por versão,
todos OK.

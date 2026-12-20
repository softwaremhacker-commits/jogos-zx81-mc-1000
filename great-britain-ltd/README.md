# Great Britain Ltd — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 67 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Minecraft**, mas não se confirmou edição ZX81
dele nas descrições públicas: é da Mojang, lançado em 2011 para PC,
sem nenhuma edição Sinclair. No lugar entrou **Great Britain Ltd**
(Simon W. Hessel, ZX81, 1982), clássico confirmado do ZX81 e ainda
não convertido no conjunto (conferido nas pastas já convertidas e nas
outras pastas da sequência 67 antes de codar).

## O jogo

Simulação de governo: você é o primeiro-ministro e chanceler. Escolha
o partido no título (tecla **D**: Trabalhista, Conservador, Liberal ou
Social-Democrata — cada um começa com inflação, desemprego, saldo e
popularidade próprios) e, a cada ano, fixe o orçamento em 8
alavancas: impostos de **renda**, **IVA**, **petróleo** e **tabaco**,
e gastos com **saúde**, **escola**, **habitação** e **benefícios**
(gastos andam de 5 em 5). Inflação, desemprego, saldo e popularidade
reagem às suas escolhas: imposto alto enche o caixa e esfria a
economia, mas derruba a popularidade; gasto generoso agrada e gera
déficit. A cada ano um setor de gasto é a **reforma especialmente
importante** (marcado com `*`): gastar 60 ou mais nele rende
popularidade extra. Depois de 5 anos vem a **noite da eleição**, com
a contagem das cadeiras na tela: com maioria (326 de 650) você segue
para outro mandato, cada vez mais apertado; sem maioria, fim de
governo.

Recriação original a partir das descrições públicas do original:
nenhuma ROM foi baixada e nenhum código, texto ou desenho original
foi copiado. Adaptações declaradas: o orçamento anual vira 8
alavancas com cursor; a reforma do ano é um dos setores de gasto; a
eleição conta as cadeiras na tela.

## Controles

Quem começa escolhe o controle — não misture os dois no meio do jogo:

- **Teclado** (comece com **M**, espaço ou ENTER): **7/6** sobe/desce
  o cursor, **5/8** ajusta a alavanca, **M**/espaço (fogo) fecha o
  ano, **P** pausa, **X** volta ao título. No título, **D** troca o
  partido e **H** mostra a ajuda.
- **Joystick 1** (comece com o fogo): cima/baixo move o cursor
  (o baixo é a linha do **Q** na matriz), esquerda/direita ajusta,
  fogo fecha o ano, fogo+baixo pausa.

## Versões e fitas

Três versões, cada uma em fita principal (modo de jogo, `TLOAD`) e
alternativa (BASIC, `LOAD` + `RUN`), em WAV e CAS — 12 fitas:

| Versão | Principal (TLOAD) | Alternativa (LOAD+RUN) |
|---|---|---|
| Colorida CG6 128×192 | `great-britain-ltd.wav/.cas` | `great-britain-ltd-basic.wav/.cas` |
| Fiel mono RG6/HGR 256×192 | `great-britain-ltd-mono.wav/.cas` | `great-britain-ltd-mono-basic.wav/.cas` |
| Blocos SG6 64×48 | `great-britain-ltd-sg6.wav/.cas` | `great-britain-ltd-sg6-basic.wav/.cas` |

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
desenho incremental (só a linha que muda), matriz de teclado direta
pelo AY-3-8910 com o registrador 7 reescrito a cada varredura.
Limite duro de 16 KB: BSS abaixo de $4000 nos seis builds, conferido
no `build.sh`. Smoke test em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões, teclado e
joystick, sem pokes): título, ajuda, troca de partido, cursor e
ajuste das alavancas, reforma do ano, fechamento dos 5 anos, eleição
com contagem de cadeiras, novo mandato e joystick completo.

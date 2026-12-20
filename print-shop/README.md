# Print Shop — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

## Troca declarada: Ring a Ring o' Roses → Print Shop

O cogitado era **Ring a Ring o' Roses**, mas não há edição
ZX81/TS1000 confirmada desse jogo: nas buscas (NVG/WOS,
Sinclair Library, Timex/Sinclair Computers, zx81stuff) só
aparece a cantiga infantil da roda, em que as crianças
giram de mãos dadas e caem no fim. Por isso houve troca,
com a pasta renomeada de `ring-a-ring-o-roses/` para
`print-shop/` dentro da sequência 140.

Substituto: **Print Shop**, da CCS (Cases Computer
Simulations, 1982), simulação de gestão com edição ZX81
16K confirmada: a Sinclair Library lista a versão ZX81
16K entre as outras versões, e o anúncio da CCS em
*Sinclair Programs* (maio/1983) oferece os programas de
gestão para 16K ZX81. O slug `print-shop` estava livre no
catálogo, no `repo/` e na sequência 140 (conferido antes
de fixar o substituto e de novo antes de escrever).

Recriação original em C, com textos em pt-BR sem acentos e
desenho próprio: sem ROM, código ou arte copiados do
original.

## O jogo e as adaptações

A mecânica foi recriada das descrições públicas (dono de
uma gráfica pequena, 12 semanas para lucrar mais de
4.000, decidindo funcionários, estoque e tipo de papel,
preço dos serviços e agenda da semana, em 3 escalas de
dificuldade), com adaptações declaradas:

- Decisões em menu com cursor: funcionários (1 a 6),
  compra de papel (+20 folhas por 300), preço do serviço
  (100 a 900) e fechar a semana.
- A demanda cai quando o preço sobe; a capacidade é de
  3 serviços por funcionário e cada serviço consome
  4 folhas. Custos semanais: salários e aluguel.
- Eventos aleatórios próprios: prensa quebra, cliente
  grande, papel estraga. Caixa negativo fecha o banco.
- Opções no título: **A** alterna a dificuldade/meta de
  lucro (3.000/4.000/5.500), **B** alterna as semanas
  (12/16/8). Vence atingindo a meta no fim do prazo.

## Controles

- Título: **A** meta, **B** semanas, **H** ajuda,
  **M**/ENTER/espaço joga no teclado; fogo ou direção do
  joystick 1 joga no joystick. Quem começa escolhe o
  controle; não misture teclado e joystick na mesma
  partida.
- Teclado: **A**/**Z** move o cursor, **O**/**P** ajusta,
  **M** confirma. **T** pausa (ENTER volta, **T** de novo
  sai para o título), **R** recomeça a partida. **Q** é o
  baixo do joystick 1 e fica inerte no teclado.
- Joystick 1: cima/baixo move o cursor, esquerda/direita
  ajusta, fogo confirma (sem pausa nem recomeço).

## Versões e fitas

Três versões, cada uma com a fita principal (modo de jogo,
`TLOAD`) e a reserva BASIC (`LOAD` + `RUN`): 6 builds, 12
fitas WAV/CAS, com `.bin`/`.map` ao lado.

| Versão | Principal | Reserva BASIC |
|---|---|---|
| CG6 colorida | `print-shop` | `print-shop-basic` |
| RG6 fiel monocromática (preto sobre branco) | `print-shop-mono` | `print-shop-mono-basic` |
| SG6 em blocos (placar em blocos) | `print-shop-sg6` | `print-shop-sg6-basic` |

Na SG6 a tela toda é de blocos semigráficos: no MC-1000 o
SG4/SG6 é global pela porta `$80`, sem mistura de texto e
blocos célula a célula, então o placar também é desenhado
em blocos. O EMU1000 não renderiza SG6 e não há teste em
hardware real dessa versão.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte
e rebobine a fita, digite `TLOAD` e aperte Play. Se não
carregar, use a fita `-basic` correspondente: monte,
`LOAD`, Play, e depois `RUN` (rebobine antes de tentar de
novo).

## Build

`./build.sh` recompila as três variantes (CG6, `-DMONO`,
`-DSG6`), cada uma gaming e BASIC, com o z88dk local do
projeto do Freeway (alvo `+mc1000`), e confere
`BSS_END < $4000` (16 KB) nos seis builds:

- `print-shop.bin` — BSS_END `$22D9`
- `print-shop-basic.bin` — BSS_END `$24B7`
- `print-shop-mono.bin` — BSS_END `$22FF`
- `print-shop-mono-basic.bin` — BSS_END `$24DD`
- `print-shop-sg6.bin` — BSS_END `$247D`
- `print-shop-sg6-basic.bin` — BSS_END `$265B`

Modo de jogo com IRQ própria de tick, teclado lido direto
da matriz pelo AY-3-8910 (registrador 7 reescrito a cada
varredura), desenho incremental sem flicker e sem padrões
que o sccz80 miscompila (ex.: soma de comparações
booleanas).

## Smoke

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões
em emulador Z80 genérico, sem pokes (só leitura de
variáveis): opções A/B, ajuda, Q inerte no teclado,
cursor nas duas direções, contratar/reduzir funcionário,
comprar papel, subir/baixar preço, fechar a semana com
lucro coerente, relógio, pausa e recomeço e joystick
(cursor, ajuste e confirmação com o fogo), com
conferência do modo de vídeo, do BSS e do registrador 7
do AY. Resultado: **38/38 verificações em cada versão**
(CG6, RG6 e SG6), e os 6 previews PNG (`preview*.png`,
`preview-title*.png`) foram conferidos visualmente — a
RG6 é preta sobre branco.

O smoke não prova carga de fita, cores exatas, ritmo nem
leitura de teclado/joystick no MAME4droid real: isso é
teste de Marcelo no aparelho. A SG6, além disso, não tem
teste em hardware e o EMU1000 não a renderiza.

Preparado por Marcelo Coelho Silva.

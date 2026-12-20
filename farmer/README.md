# Farmer — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 58 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

A sequência pedia **Prince of Persia**, mas nenhuma edição ZX81
dele se confirmou em descrições públicas: o jogo de Jordan
Mechner (1989) saiu para Apple II, DOS, Amiga, consoles e
outros; nas máquinas Sinclair só há versões ZX Spectrum 128K
não oficiais (1996 em diante) e SAM Coupé — sem ZX81 (listas
de plataformas e catálogo Sinclair, onde Prince of Persia
consta apenas como Spectrum 128K/SAM Coupé/ATM). Entra
**Farmer** (CCS — Cases Computer Simulations, 1983, ZX81; no
Spectrum saiu como Corn Cropper): simulador de fazenda
comercial de trigo — começa com 50 mil, 30 acres, um trator e
dois trabalhadores e deve acumular 250 mil em ativos,
decidindo a cada mês (no máximo 3 decisões) plantar, irrigar,
adubar, pulverizar, colher, vender, comprar terra/máquinas e
contratar, contra clima, pragas, geada, ratos, incêndio e
preços (descrições públicas do catálogo Sinclair e das
instruções da versão Corn Cropper). Conferido sem duplicata
nos 228 slugs já convertidos e nas pastas da sequência 58
(ainda vazia ao reservar esta).

Implementação original em C (z88dk, `+mc1000`) a partir dessas
descrições públicas: nenhuma ROM baixada, nenhum código,
desenho ou texto do original copiado — desenhos, textos e
sons são próprios.

## O jogo

Valores em centenas: caixa inicial 500 (= 50 mil), meta 2500
(= 250 mil) em ativos (caixa + terra pelo preço do mês +
trigo em estoque + tratores), em até 60 meses.

- Menu de 10 itens, **3 decisões por mês** (passar o mês não
  conta): plantar, irrigar, adubar, pulverizar, colher,
  vender trigo, comprar terra (+5 acres), comprar trator,
  contratar trabalhador e passar o mês.
- A lavoura leva 2 meses para amadurecer; madura e não
  colhida no mês seguinte, perde-se. Rendimento por acre
  conforme adubo, pulverização, água (chuva + irrigação) e
  danos de pragas/geada.
- Capacidade de plantio: 10 acres por trabalhador + 15 por
  trator. Salários e manutenção são cobrados ao passar o mês.
- Preço do trigo (1 ou 2) e da terra (8–14) variam por mês;
  guardar trigo para vender no mês de preço 2 rende o dobro.
- Eventos ao passar o mês: seca, pragas (se não pulverizou),
  geada, ratos no estoque e incêndio.
- Vence ao atingir 2500 em ativos; perde falido (caixa abaixo
  de -50) ou ao fim dos 60 meses. Recorde da sessão.

Adaptações: prazo de 60 meses, valores/preços/rendimentos
próprios em centenas, um único campo de trigo (sem mapa de
talhões) e eventos simplificados.

## Controles

Quem começa escolhe o controle; não misture os dois no meio.

- **M**, espaço ou ENTER no título: teclado. **O/P** sobe/desce
  o cursor do menu (também 5/8, 7/6 e A), **M**/espaço
  confirma.
- **Fogo do joystick 1** no título: joystick — cima/baixo
  (Q é o baixo do joystick 1 na matriz) e esquerda/direita
  movem o cursor, fogo confirma.
- **H**: ajuda. **T** durante o jogo: volta ao título.

## Versões e fitas

Três versões, cada uma com fita principal (modo de jogo, `TLOAD`)
e alternativa (BASIC `LOAD` + `RUN`), em WAV e CAS (`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `farmer.wav/.cas` | `farmer-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `farmer-mono.wav/.cas` | `farmer-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `farmer-sg6.wav/.cas` | `farmer-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é global, sem mistura
texto+blocos): placar e menu em letras de bloco 3×3, faixa do
campo na cor do estágio da lavoura. **O EMU1000 não renderiza
SG6** — essa versão é para hardware/emulador com suporte ao modo.

Para carregar: monte o WAV, rebobine, digite `TLOAD` e dê Play;
na alternativa, `LOAD`, Play e depois `RUN`.

## Construção e limites

`./build.sh` recompila as três versões × dois carregadores com o
z88dk local e confere o limite duro de 16 KB (BSS abaixo de
`$4000`) nos seis builds:

| Build | Bytes | BSS_END |
|---|---:|---:|
| farmer.bin | 9267 | $2533 |
| farmer-basic.bin | 9020 | $2711 |
| farmer-mono.bin | 9300 | $2554 |
| farmer-mono-basic.bin | 9053 | $2732 |
| farmer-sg6.bin | 8973 | $240D |
| farmer-sg6-basic.bin | 8726 | $25EB |

Modo de jogo com página reinicializada e placar espelhado, IRQ
própria sem encadear a da ROM (tick 368 Hz), desenho incremental
(cabeçalho, campo, mensagem e menu só quando mudam; mover o
cursor redesenha só as duas linhas afetadas), matriz de teclado
direta via AY com o registrador 7 reescrito a cada varredura.
Sem soma de comparações booleanas em C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três versões num
emulador Z80 genérico (requer `z80` e Pillow): título, ajuda,
início pelo teclado, cursor O/P, plantar/adubar/pulverizar,
quarta decisão recusada (3 por mês), passar o mês com a lavoura
crescendo, irrigar, amadurecer, colher, vender, comprar terra,
vitória pela meta e, em máquina fresca, início pelo fogo do
joystick com Q (baixo) descendo o cursor, cima/esquerda/direita
e fogo confirmando o plantio.
Resultado: **30/30 nas três versões** (CG6, RG6 e SG6), previews
`preview*.png` conferidos visualmente. O smoke não prova carga por
fita, cores exatas nem ritmo no hardware — isso fica para o teste
no MAME4droid/hardware.

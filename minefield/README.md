# Minefield — ZX81 → CCE MC-1000 (troca declarada)

Preparado por Marcelo Coelho Silva.

Sequência 63 do conjunto **ZX 81 - MC 1000**.

## Troca de título

O título pedido era **Metal Gear Solid**. Não se
confirmou edição ZX81: Metal Gear Solid (Konami,
1998) é de PlayStation/PC nas descrições públicas
consultadas, sem ZX81. O substituto é **Minefield**
(R&R Software, 1981, ZX81, na lista pública de jogos
do ZX81): atravessar um campo de minas invisíveis
deduzindo a posição pelo número de minas vizinhas
indicado a cada passo; pisar numa mina mata.
Conferido sem duplicata nos 248 slugs já convertidos
e nas pastas da sequência 63 ao reservar esta.

Implementação original em C (z88dk, `+mc1000`) a
partir dessa descrição pública: nenhuma ROM baixada,
nenhum código, desenho ou texto do original copiado.

## O jogo

Campo 16×11 visto de cima. Saia da fileira de baixo
e chegue à fileira de cima. Cada casa visitada mostra
quantas minas tocam nela (cima/baixo/esquerda/
direita) e o detector (DET) do HUD repete o número
da casa atual. Pisar numa mina custa uma das três
vidas, a mina explode visível e você renasce na
partida. No título, **Z/X** escolhe a dificuldade
(12/17/22 minas no nível 1); atravessar soma 500
mais 100 por vida restante e 20 por bandeira certa,
sobe o nível e acrescenta 3 minas (teto 40).

- **Bandeiras**: fogo planta/retira bandeira na casa
  à frente (adaptação declarada); casa com bandeira
  não pode ser pisada.
- **Gemas**: três escondidas valem 100 pontos cada
  (adaptação declarada). Casa nova segura vale 10.
- A geração garante um caminho seguro da partida à
  meta (adaptação declarada), então todo campo é
  atravessável por dedução e cuidado.
- Sem vidas, tela final com nível, passos, placar e
  recorde.

## Controles

Quem começa escolhe o controle; não misture os dois
no meio.

- **M**, espaço ou ENTER no título: teclado. **O/P**
  esquerda/direita, **I** sobe, **A** desce,
  **M**/espaço bandeira.
- **Fogo do joystick 1** no título: joystick —
  direções movem (Q é o baixo do joystick 1 na
  matriz), fogo planta/retira bandeira.
- **H**: ajuda. **T** durante o jogo: volta ao título.

O HUD mostra nível, pontos, vidas, minas, bandeiras
e detector (na SG6, forma curta em letras de bloco).

## Versões e fitas

Três versões, cada uma com fita principal (modo de
jogo, `TLOAD`) e alternativa (BASIC `LOAD` + `RUN`),
em WAV e CAS (`-Cz--fast`):

| Versão | Modo | Principal | Alternativa |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `minefield.wav/.cas` | `minefield-basic.wav/.cas` |
| Fiel | RG6/HGR 256×192 monocromática (`$80=$9E`) | `minefield-mono.wav/.cas` | `minefield-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `minefield-sg6.wav/.cas` | `minefield-sg6-basic.wav/.cas` |

Na SG6 a tela inteira é de blocos (o pino A/S é
global, sem mistura texto+blocos): placar e mensagens
em letras de bloco 3×3 e o campo em blocos 64×48.
**O EMU1000 não renderiza SG6** — essa versão é para
hardware/emulador com suporte ao modo.

Para carregar: monte o WAV, rebobine, digite `TLOAD`
e dê Play; na alternativa, `LOAD`, Play e depois
`RUN`.

## Construção e limites

`./build.sh` recompila as três versões × dois
carregadores com o z88dk local e confere o limite
duro de 16 KB (BSS abaixo de `$4000`) nos seis
builds:

| Build | Bytes | BSS_END |
|---|---:|---:|
| minefield.bin | 9750 | $2716 |
| minefield-basic.bin | 9503 | $28F4 |
| minefield-mono.bin | 9779 | $2733 |
| minefield-mono-basic.bin | 9532 | $2911 |
| minefield-sg6.bin | 10641 | $2A91 |
| minefield-sg6-basic.bin | 10394 | $2C6F |

Modo de jogo com página reinicializada e placar
espelhado, IRQ própria sem encadear a da ROM (tick
368 Hz), desenho incremental (só as células que
mudam, HUD e mensagem quando mudam), matriz de
teclado direta via AY com o registrador 7 reescrito
a cada varredura. Sem soma de comparações booleanas
em C/sccz80.

## Teste

`tests/smoke_z80.py` roda o mesmo roteiro nas três
versões num emulador Z80 genérico (requer `z80` e
Pillow): título, ajuda, dificuldade Z/X, início pelo
teclado, subir I com o detector conferido contra a
grade real de minas, O/P/A, bandeira com fogo (põe e
tira), mina tirando uma vida e renascendo, atravessar
forçando a meta, nível 2 com mais minas, fim de jogo
forçando a última vida e, em máquina fresca, início
pelo fogo do joystick com Y/1 andando, I subindo,
Q (baixo) descendo e fogo pondo bandeira. Resultado:
**29/29 nas três versões** (CG6, RG6 e SG6),
previews `preview*.png` conferidos visualmente. O
smoke não prova carga por fita, cores exatas nem
ritmo no hardware — isso fica para o teste no
MAME4droid/hardware.

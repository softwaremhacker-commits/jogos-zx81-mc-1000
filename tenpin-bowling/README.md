# Tenpin Bowling — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Tenpin** do Sinclair ZX81
(Phipps Associates, coletânea *The Nowotnik Puzzle and
Other Diversions*, de David Nowotnik: pista no topo da
tela, cartões de pontos para um ou dois jogadores
abaixo, partida em dez frames, força da entrega indicada
pelo jogador — entrega mais forte é menos precisa, mas
derruba mais pinos ao acertar — e pontuação fiel ao
boliche, com strikes e spares) e das regras públicas do
tenpin bowling. Nenhuma ROM foi baixada e nenhum código,
desenho ou som do original foi copiado; desenhos, modelo
de queda dos pinos e sons foram criados para o hardware
do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado
OAB-ES 28266.**

Sequência 17 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Pista vertical com os dez pinos em triângulo (1-2-3-4)
no topo e o cartão de pontos embaixo, como no original.
**1 ou 2 jogadores** alternando por frame, **10 frames**,
pontuação fiel: strike vale 10 mais as próximas duas
bolas, spare vale 10 mais a próxima, e o décimo frame
tem as bolas de bônus com reposição de pinos pelas
regras (strike repõe, spare repõe para a terceira bola,
strike seguido de bola comum deixa a terceira nos pinos
restantes). O cartão mostra marcas (X, /, -) e o
acumulado de cada frame assim que o bônus sai.

Cada entrega tem duas etapas, como no original:

1. **Mira** — posicione a bola na pista (guia pontilhado
   nas versões CG6/RG6). Mirar para fora da pista manda a
   bola para a canaleta.
2. **Força de 1 a 10** — o medidor oscila e você trava
   no ponto desejado. Força maior derruba mais pinos na
   cadeia de quedas (cada pino caído pode derrubar os
   vizinhos; os cantos 7 e 10 são mais duros), mas desvia
   mais a bola do ponto mirado — no máximo, pode acabar
   na canaleta. Durante a rolagem, O/P aplicam um leve
   efeito (hook) para corrigir a trajetória.

Adaptações declaradas: a mira posicional com guia, o
medidor de força oscilante e o efeito durante a rolagem
são a forma desta conversão de indicar posição e força;
o modelo de queda (bola acerta os pinos no caminho e a
queda se propaga aos vizinhos com probabilidade
crescente com a força) é original. Na versão SG6 o
cartão é resumido em mini-fonte (marca principal de cada
frame e total), sem guia de mira nem linhas da pista,
por causa da cor por célula do semigráfico.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `tenpin-bowling.wav/.cas`, `tenpin-bowling-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `tenpin-bowling-mono.wav/.cas`, `tenpin-bowling-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `tenpin-bowling-sg6.wav/.cas`, `tenpin-bowling-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
pista amarela, canaletas azuis, pinos vermelhos com
faixa amarela e bola azul sobre fundo azul. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com canaletas pretas. A **SG6** é a pista em
blocos sobre fundo preto, com HUD e cartão em fonte
mini 3×3 e pinos como blocos vermelhos únicos.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. Cada célula de caractere do SG6 (2×3 blocos) tem
uma cor só, então células vizinhas podem herdar a cor
uma da outra nas células compartilhadas. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio
que decodifica o SG6 (`tests/smoke_z80.py
tenpin-bowling-sg6`) e ainda não foi conferida no
MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`;
inicie a máquina até o prompt do BASIC; monte e rebobine a
fita (Gerenciador de Arquivos → Cassete); digite `TLOAD` e
aperte Play no Controle da Fita. A tela fica parada depois
do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome,
digite `LOAD`, aperte Play e depois `RUN`. Rebobine antes
de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

No título: **1/2** escolhem o número de jogadores, **H**
abre a ajuda, **M**/espaço/ENTER começam pelo teclado e
o **fogo** do joystick começa no modo joystick. Quem
abre pelo fogo joga de joystick (não misture as direções
no meio da partida).

Na partida:

- **O/P** movem a mira (joystick: esquerda/direita).
- **M**/espaço/ENTER (ou **fogo**) travam a mira e
  depois soltam a bola na força mostrada no medidor.
- **O/P** durante a rolagem aplicam efeito à bola
  (joystick: esquerda/direita).
- **T** abandona a partida e volta ao título. No fim,
  **M**/fogo volta ao título.

## Construção e testes

Fonte único em `src/tenpin-bowling.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910). `./build.sh` recompila as três versões
nas duas fitas e confere BSS < `$4000`. Sem soma de
comparações booleanas no fonte (o sccz80 miscompila esse
padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 14152 bytes / `$3848`, CG6 BASIC
13905 / `$3A26`; mono gaming 14182 / `$3866`, mono BASIC
13935 / `$3A44`; SG6 gaming 13457 / `$3591`, SG6 BASIC
13210 / `$376F`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões),
jogados de verdade na matriz: título, ajuda e volta,
partida de 1 jogador com mira movida por tecla e força
travada no medidor, canaleta mirando para fora da pista
valendo zero, **partida completa de 10 frames até o fim**
com o total conferido por motor de pontuação em Python a
partir das bolas registradas (CG6: 205 pontos em 16
bolas; mono: 220 em 14; SG6: 202 em 15, nos roteiros
executados), posição montada no décimo frame de 2
jogadores (terceira bola após dois strikes, vez passando
ao segundo jogador e fim com totais e vencedor
conferidos) e, em máquina fresca, joystick (fogo começa,
direita mira, fogo trava a mira e solta a bola).
**23/23 verificações em cada versão** (CG6, mono RG6 e
SG6). As prévias saem do framebuffer desse teste.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/tenpin-bowling.c` — código-fonte completo e
  original (as três versões por `-DMONO`/`-DSG6`).
- `tenpin-bowling.bin` / `.cas` / `.wav` — colorida
  principal (modo de jogo/TLOAD; BSS até `$3848`).
- `tenpin-bowling-basic.bin` / `.cas` / `.wav` —
  colorida reserva `LOAD` + `RUN` (BSS até `$3A26`).
- `tenpin-bowling-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$3866`).
- `tenpin-bowling-mono-basic.bin` / `.cas` / `.wav` —
  fiel reserva (BSS até `$3A44`).
- `tenpin-bowling-sg6.bin` / `.cas` / `.wav` — blocos
  SG6 principal (TLOAD; BSS até `$3591`).
- `tenpin-bowling-sg6-basic.bin` / `.cas` / `.wav` —
  SG6 reserva (BSS até `$376F`).
- `tenpin-bowling*.map` — símbolos dos builds (o smoke
  lê as variáveis por eles).
- `build.sh` — recompila as seis variantes com o z88dk
  local do projeto do Freeway e confere BSS < `$4000`.
- `tests/smoke_z80.py` — smoke test em emulador Z80
  genérico, parametrizado pelo nome do binário.
- `preview.png` / `preview-title.png` — prévia do jogo e
  do título da colorida (framebuffer do smoke, ×4).
- `preview-mono.png` / `preview-title-mono.png` — idem, da
  fiel monocromática.
- `preview-sg6.png` / `preview-title-sg6.png` — idem, da
  versão em blocos SG6.

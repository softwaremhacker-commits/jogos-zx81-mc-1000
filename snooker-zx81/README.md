# Snooker — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Snooker para Sinclair ZX81 16K**
(edição ZX81 catalogada nas bases de software Sinclair,
ao lado de *Sinclair Snooker* para ZX81) e das regras
públicas do snooker. Nenhuma ROM foi baixada e nenhum
código, desenho ou som do original foi copiado; física,
desenhos, sons e o adversário foram criados para o
hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 16 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Mesa vista de cima, seis caçapas, branca, vermelhas e as
seis cores nos pontos oficiais (amarela 2, verde 3,
marrom 4, azul 5, rosa 6, preta 7), linha de baulk e D.

- Com vermelhas na mesa, a tacada alterna **vermelha (1)
  e cor**: encaçapar continua a vez (break) e a cor
  **volta ao ponto** enquanto houver vermelhas.
- Sem vermelhas, as cores são encaçapadas **em ordem,
  2 a 7**, sem voltar; a preta encerra o frame e vence
  quem tiver mais pontos (empate declarado).
- **Falta** — sem contato, primeiro contato em bola
  ilegal, encaçapar bola ilegal ou a branca: o
  adversário recebe o maior entre 4 e os valores
  envolvidos (até 7) e a vez passa. Vermelhas
  encaçapadas em falta ficam fora; cores voltam ao ponto.
- Branca encaçapada: **bola na mão dentro do D** para o
  próximo jogador (mova com as direções e confirme).

Modos (teclas **1–3** no título): **1** solo (treino,
falta desconta do seu placar), **2** dois jogadores e
**3** contra o computador (padrão). **V** escolhe 6, 10
(padrão) ou 15 vermelhas; **D** o nível do computador
(1–3, erro de mira decrescente). O computador mira na
bola fantasma da bola legal mais perto para a caçapa
mais perto dela.

Adaptações declaradas: sem *free ball*, sem regra do
*miss*, sem declaração de cor nomeada (qualquer cor vale
na vez da cor), recolocação simplificada (ponto próprio
ou logo abaixo dele), empate sem preta recolocada e
física própria (colisão elástica de massas iguais,
tabelas com perda e atrito, sem efeito/spin).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `snooker-zx81.wav/.cas`, `snooker-zx81-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `snooker-zx81-sg6.wav/.cas`, `snooker-zx81-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `snooker-zx81-mono.wav/.cas`, `snooker-zx81-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — mesa
verde, tabelas amarelas, vermelhas vermelhas e branca
amarela com ponto; como a paleta tem só 4 cores, as
cores 2–7 levam o **número do valor desenhado na bola**.
A **monocromática RG6** é a fiel ao ZX81, preto sobre
branco, com o mesmo número nas cores. A **SG6** é a
leitura em blocos: bola de 2×2 elementos (a cor é por
célula de 2×3), sem número — o alvo da vez vai no HUD.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou
SG6, **sem misturar texto com blocos**. Por isso título e
ajuda da versão SG6 vão em letras de bloco. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio que
decodifica o SG6 (`tests/smoke_z80.py snooker-zx81-sg6`) e ainda
não foi conferida no MAME4droid nem em hardware real.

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

Quem começa escolhe o modo de entrada: **M/espaço** =
teclado, **fogo** = joystick (não misture no meio do jogo).
No título, **1–3** escolhem o modo, **V** as vermelhas,
**D** o nível e **H** abre a ajuda.

- Teclado: **O/P** gira a mira (linha pontilhada),
  **Q/A** aumenta/reduz a força (1–10), **ENTER/M/espaço**
  taca. Na bola na mão, O/P/Q/A posicionam no D e
  ENTER/M confirma. **T** abandona e volta ao título.
- Joystick 1: esquerda/direita giram a mira, cima/baixo
  ajustam a força e **fogo** taca/confirma.

## Construção e testes

Fonte único em `src/snooker-zx81.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo
de jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio
de 368 Hz, matriz lida direto pelo AY-3-8910). Posições e
velocidades em dezesseis avos de pixel, física em 4
subpassos por quadro. `./build.sh` recompila as três
versões nas duas fitas. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 15633 bytes / `$3E11`, CG6 BASIC
15386 / `$3FEF`; mono gaming 15647 / `$3E1F`, mono BASIC
15400 / `$3FFD`; SG6 gaming 15486 / `$3D7E`, SG6 BASIC
15239 / `$3F5C`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões; precisa do pacote Python
`z80` no `PYTHONPATH`): título, ajuda e volta, 15
vermelhas, nível, solo, mira e força pela matriz, tacada
sem contato (falta de 4); posições montadas na memória
para encaçapar vermelha (vale 1, pede cor) e azul (vale
5, recolocada no ponto, abre a sequência final), falta
de primeiro contato ilegal (5 pontos) e preta final
encerrando o frame com placar espelhado; modo computador
com falta dando 4 pontos ao CPU e tacada automática dele;
em máquina fresca, início, mira e tacada por fogo.
**29/29 verificações em cada versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

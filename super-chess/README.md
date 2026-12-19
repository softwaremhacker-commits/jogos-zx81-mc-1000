# Super Chess — CCE MC-1000

Conversão homebrew em implementação original a partir de
descrições públicas do **Super Chess** para Sinclair ZX81
(CP Software, 1982, cassete para 16K; a edição
norte-americana da Softsync é descrita na imprensa da
época como programa de 16K com 10 níveis de dificuldade,
mais forte que as versões da Sinclair/Timex). As regras
são as clássicas públicas do xadrez. Nenhuma ROM foi
baixada e nenhum código, desenho ou som do original foi
copiado; motor, peças e sons foram criados para o
hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 15 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Xadrez completo contra o computador, com **10 níveis
(0–9)**, estilo **tático/posicional**, escolha de cor,
modo **2 jogadores** e modo **computador × computador**:

- Todos os lances legais: **roque** (com as casas de
  passagem livres de xeque), **captura en passant** e
  **promoção com escolha da peça** (Q/R/B/N).
- Xeque, **xeque-mate**, afogamento e empate por
  **50 lances** ou **material insuficiente**.
- **Desfazer** (U) volta o lance do computador e o seu;
  **desistir** (R), **novo jogo** (N), último lance e
  nível na tela, coordenadas A–H/1–8 no tabuleiro.

### Cortes declarados (limite duro de 16 KB)

Para caber nos 16 KB de fábrica (BSS abaixo de `$4000`
em todas as variantes — sem repetir o estouro do
1K ZX Chess da sequência 04), a busca foi limitada e
parte do escopo cortada, declaradamente:

- Busca negamax alfa-beta de profundidade **1** (níveis
  0–1), **2** (2–3), **3** (4–7) e **4 com teto de
  tempo de ~25 s** (8–9); busca de capturas
  (quiescence) do nível 6 em diante; ruído de avaliação
  nos níveis 0, 2 e 4; ordenação simples em duas
  passadas (capturas/promoções primeiro). Sem livro de
  aberturas nem tabela de transposição — os níveis altos
  são mais lentos e mais fracos que os do original.
- Geração de lances limitada a **40 lances
  pseudo-legais por posição** (varredura a partir do
  lado de quem joga); em posições muito complexas,
  lances além do limite são ignorados pela busca.
- Histórico de **40 meios-lances** para desfazer;
  **sem** empate por triplice repetição, **sem** dica de
  lance, **sem** tela de ajuda e sem entrada por
  notação algébrica (joga-se com o cursor).
- O núcleo (geração de lances, ataques, fazer/desfazer,
  avaliação, busca e desenho das peças) é assembly Z80
  original, escrito para caber no limite.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `super-chess.wav/.cas`, `super-chess-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `super-chess-sg6.wav/.cas`, `super-chess-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `super-chess-mono.wav/.cas`, `super-chess-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
casas amarelas/verdes sobre fundo azul, peças brancas
vermelhas e pretas azuis, com contorno amarelo. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco, peças brancas e pretas com contorno invertido.
A **SG6** é a leitura em blocos sobre fundo preto, com
as peças em letras de bloco (P N B R Q K; brancas
vermelhas, pretas em preto sobre a casa) e painel
lateral com vez, último lance e nível.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Cada célula
de caractere do SG6 (2×3 blocos) tem uma cor só, então
a letra da peça pode tingir o fundo da própria célula.
O **EMU1000 não renderiza SG6**: a versão foi testada
em harness próprio que decodifica o SG6
(`tests/smoke_z80.py super-chess-sg6`) e ainda não foi
conferida no MAME4droid nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da
versão escolhida para a pasta `roms`, ao lado de
`mc1000.zip`; inicie a máquina até o prompt do BASIC;
monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da
Fita. A tela fica parada depois do `TLOAD` enquanto a
máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no
nome, digite `LOAD`, aperte Play e depois `RUN`.
Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em
hardware real pode ser preciso regenerar sem essa opção
pelo `build.sh`.

## Controles

No título: **O/P** ou **0–8** escolhem o nível, **T**
alterna tático/posicional, **V** o modo (contra CPU,
2 jogadores, CPU × CPU), **C** a cor. Quem começa
escolhe o modo de entrada: **M/espaço/ENTER** = teclado,
**fogo** = joystick (não misture no meio do jogo).

- Teclado: **O/P/Q/A** movem o cursor, **ENTER/M/espaço**
  pega e solta a peça, **U** desfaz, **N** novo jogo,
  **R** desiste. Na promoção, **Q/R/B/N** escolhem a
  peça (ENTER = dama).
- Joystick 1: direções movem o cursor, **fogo** pega e
  solta. U/N continuam no teclado.

## Construção e testes

Fonte único em `src/super-chess.c` (as três versões
saem de `-DMONO` e `-DSG6`), compilado com z88dk
`+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto
pelo AY-3-8910). `./build.sh` recompila as três versões
nas duas fitas. Sem soma de comparações booleanas no
fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS
abaixo de `$4000`): CG6 gaming 15492 bytes / `$3D84`,
CG6 BASIC 15245 / `$3F62`; mono gaming 15562 / `$3DCA`,
mono BASIC 15315 / `$3FA8`; SG6 gaming 14726 / `$3A86`,
SG6 BASIC 14479 / `$3C64`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões;
precisa do pacote Python `z80` no `PYTHONPATH`):
título e opções (nível, estilo, modo, cor), início com
20 lances legais, lance ilegal recusado, e2–e4 com
resposta do computador, desfazer, e posições montadas
na memória para **roque**, **en passant**, **promoção a
cavalo**, **xeque-mate do jogador** (Ta8#) e
**xeque-mate do computador** (…Dxg2#, nível 3); em
máquina fresca, início por fogo (joystick) com cursor,
pegar e jogar pelo fogo. **24/24 verificações em cada
versão** (CG6, SG6 e mono RG6).

O que os testes não provam: carga por fita, cores
exatas, ritmo (o redesenho completo da tela leva
~2 s; cursor e seleção redesenham só as casas afetadas)
e leitura de teclado/joystick no aparelho — isso só o
teste no MAME4droid do Marcelo confirma (e, para o
SG6, se o driver do MAME renderiza o modo). Se algo
sair errado, uma foto da tela ajuda a diagnosticar.

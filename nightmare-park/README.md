# Nightmare Park — CCE MC-1000

Conversão homebrew do clássico **Nightmare Park** (ZX81, 1981)
para o CCE MC-1000, em implementação original a partir das
descrições públicas do jogo: nenhuma ROM foi baixada e nenhum
código, texto, desenho ou som do original foi copiado. Mapa,
nomes, textos em português, desenhos e sons foram criados para
o hardware do MC-1000.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 10 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## Regras confirmadas nas descrições públicas

Antes de converter, o jogo e as regras foram conferidos em
descrições públicas (análise do programa no Timex/Sinclair
Computers, descrição do MobyGames e resenha de partida no
ZX81). Elas concordam no essencial, e esta conversão segue
essa descrição:

- O objetivo é **atravessar o parque do início [S] ao fim [F]**,
  movendo-se pelos caminhos do labirinto nas quatro direções
  (norte, sul, leste, oeste).
- **Sair do caminho é cair no abismo** e encerrar a partida.
- Pelo trajeto, **encontros aleatórios disparam minijogos**;
  as criaturas só deixam passar quem vence a tarefa.
  **Falhar em qualquer minijogo é fim de jogo.**
- Os minijogos descritos: **conta com cronômetro** (o
  Matemático Louco), **teste de memória** (sequência de
  letras), **adivinhar um número** (entre 10 e 30, em poucas
  tentativas), **dados** (o Jogador), **portas** (um tigre
  atrás de uma de três), **zumbis se aproximando** (derrubados
  com as teclas 1 a 8), **granizo/dardos caindo** para desviar
  e o **ogro**, que mostra o próprio nome num relance para o
  jogador repetir.

Adaptações declaradas (limite duro de 16 KB e jogabilidade):
mapa original de 15×11 (caminho mínimo de 64 passos, todos os
caminhos alcançáveis); encontro a cada 6–11 passos, sem repetir
o minijogo anterior (no original a chance é a cada casa, o que
as descrições apontam como cruel); dados como aposta de
maior/menor que o dado mostrado (empate repete); limites de
tempo próprios em cada minijogo; pontuação de 100 por minijogo
vencido mais os passos, e na saída 1000 − 5×passos + 100×
minijogos (mínimo 100). Um jogador, só teclado (os minijogos
pedem dígitos e letras).

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `nightmare-park.wav/.cas`, `nightmare-park-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `nightmare-park-mono.wav/.cas`, `nightmare-park-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `nightmare-park-sg6.wav/.cas`, `nightmare-park-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida — noite azul,
caminho amarelo, cerca viva verde, jogador e fim vermelhos. A
**RG6** é a fiel ao ZX81, preto sobre branco, com o mesmo mapa
e os mesmos desenhos em pixel. A **SG6** é a leitura em blocos
sobre fundo preto, no espírito dos blocos do ZX81 já coloridos.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4 ou SG6,
**sem misturar texto com blocos**. Por isso placar e mensagens
da versão SG6 vão em letras de bloco, sem troca de porta no
meio do quadro, e a decoração do título sai nessa versão. Cada
célula de caractere do SG6 (2×3 blocos) tem uma cor só. O
**EMU1000 não renderiza SG6**: a versão foi testada em harness
próprio que decodifica o SG6 (`tests/smoke_z80.py
nightmare-park-sg6`) e ainda não foi conferida no MAME4droid
nem em hardware real.

## Como carregar

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão
escolhida para a pasta `roms`, ao lado de `mc1000.zip`; inicie a
máquina até o prompt do BASIC; monte e rebobine a fita
(Gerenciador de Arquivos → Cassete); digite `TLOAD` e aperte
Play no Controle da Fita. A tela fica parada depois do `TLOAD`
enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de
novo.

As fitas foram geradas com `--fast` (para emulador); em hardware
real pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

- Título: **ENTER/espaço** começa, **H** ajuda.
- Parque: **Q** norte, **A** sul, **O** oeste, **P** leste.
  Cuidado: tentar entrar na cerca viva é sair do caminho.
- Minijogos: digite a resposta e **ENTER** (conta, adivinha,
  nome do ogro; **DEL** corrige); na memória, digite as 5
  letras; nos dados, **1** menor ou **2** maior; nas portas,
  **1–3**; nos zumbis, a **tecla da fileira (1–8)**; no
  granizo, **O/P** desvia.

## Construção e testes

Fonte único em `src/nightmare-park.c` (as três versões saem de
`-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`, modo de
jogo do MC-1000 (IRQ da ROM não encadeada, tick próprio de
368 Hz, matriz completa lida direto pelo AY-3-8910, desenho
incremental no parque, nos zumbis e no granizo). `./build.sh`
recompila as três versões nas duas fitas.

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 13033 bytes / `$33E9`, CG6 BASIC 12786 /
`$35C7`; mono gaming 13044 / `$33F4`, mono BASIC 12797 /
`$35D2`; SG6 gaming 12608 / `$3240`, SG6 BASIC 12361 / `$341E`.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas três versões, digitado de verdade na matriz):
BSS abaixo de `$4000`, porta de vídeo, título, ajuda e volta,
início no S, passos pelo caminho, os oito minijogos forçados um
a um e vencidos (conta, memória, adivinha com palpite errado
antes, dados, portas, zumbis nas teclas 1–8, granizo desviando,
nome do ogro), volta ao parque após cada um, placar espelhado,
abismo ao sair do caminho, tigre encerrando a partida e saída
pelo F com pontuação. **38/38 verificações em cada versão**
(CG6, RG6 e SG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado no aparelho — isso só o teste no MAME4droid
do Marcelo confirma (e, para o SG6, se o driver do MAME
renderiza o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.

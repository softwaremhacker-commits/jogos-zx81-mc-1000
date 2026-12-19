# Football Manager — CCE MC-1000

Conversão homebrew do clássico **Football Manager** (1982, Kevin Toms,
Addictive Games, Sinclair ZX81) para o CCE MC-1000, em implementação
original: nenhuma ROM foi baixada e nenhum código, desenho ou som do
original foi copiado. Times e jogadores são genéricos e inventados,
criados para o hardware do MC-1000 a partir das regras publicamente
descritas do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 04 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

> **Requisito de memória:** o binário tem cerca de 25 KB (BSS até
> `$6439` na versão colorida e `$5FCE` na monocromática) e **exige
> expansão de 48 KB** (PL48/EM1000, ou a PL48 ligada no EMU1000).
> Ele **não cabe nos 16 KB de fábrica** do MC-1000 — é o limite
> conhecido desta conversão, ao contrário das sequências 01–03.

## O jogo

Você assume um clube da **4ª divisão** e tenta subir, temporada após
temporada, até ser campeão da 1ª. São 4 divisões de 8 times, temporada
de 14 rodadas (ida e volta), os 2 primeiros sobem e os 2 últimos caem
(na 1ª, o 1º é campeão nacional; na 4ª, ninguém cai).

- **Escolha do time:** 8 clubes da 4ª divisão, cada um com força e
  caixa iniciais — time forte começa com menos dinheiro.
- **Escalação:** elenco de 16 a 18 jogadores (GOL/DEF/MEI/ATA, com
  habilidade, energia, idade, gols e lesões). Escale os 11 na mão ou
  peça o melhor 11 (tecla P). A força do time sai dos setores
  escalados, da energia e do moral; jogar sem goleiro ou com menos
  de 11 derruba a força.
- **Treino:** um por semana — defesa, meio-campo ou ataque (quem
  treina pode melhorar a habilidade, mas cansa) ou físico (energia
  de todos sobe). Custa dinheiro do caixa.
- **Mercado:** 6 jogadores à venda, renovados a cada rodada; compre
  se houver caixa e vaga no elenco, venda reservas para fazer caixa
  (elenco mínimo de 12, e não dá para vender o único goleiro).
- **Partidas simuladas lance a lance:** os 90 minutos passam na tela
  do campo, com os dois times se mexendo, a bola passeando conforme o
  ataque de cada um e os lances anunciados — gol com nome do autor e
  minuto, chance defendida, bola na trave, falta perigosa. M/fogo
  pula direto para o resultado. Os outros 3 jogos da rodada também
  são simulados e a tabela é atualizada.
- **Finanças:** bilheteria (maior em casa, nas divisões de cima e no
  topo da tabela), salários semanais do elenco, custo do treino,
  prêmios de fim de temporada (subida e título pagam bem). Caixa
  abaixo de −100 mil ou confiança da diretoria a zero é **demissão**
  e fim da carreira.
- **Carreira:** moral e diretoria reagem a resultados e posição;
  jogadores envelhecem, jovens melhoram, veteranos pioram e se
  aposentam; lesões tiram jogador por algumas semanas. O placar de
  carreira soma pontos e gols, com recorde entre carreiras.

## As duas versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6 + cena SG6** | Tabelas CG6 128×192, 4 cores (CSS=0), porta `$80=$98`; partida em semigráfico SG6 64×48 blocos, porta `$80=$60` | `football-manager.wav/.cas`, `football-manager-basic.wav/.cas` | `preview.png`, `preview-title.png`, `preview-table.png`, `preview-sg6.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E`; campo da partida em preto com linhas e jogadores em branco | `football-manager-mono.wav/.cas`, `football-manager-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png`, `preview-table-mono.png`, `preview-match-mono.png` |

Na versão colorida, as tabelas são CG6 (texto amarelo sobre azul,
seleção vermelha, cabeçalho verde) e a **cena da partida troca a tela
inteira para o semigráfico SG6**: campo verde em blocos, mandante
vermelho, visitante azul, bola amarela e placar/lance em letras de
bloco. O A/S do MC6847 é **global** na porta `$80` — não há mistura
de texto com blocos no mesmo quadro; a troca é de tela inteira, entre
a tabela (CG6) e a partida (SG6), e volta ao fim do jogo. O
**EMU1000 só renderiza SG4**: a cena SG6 nele aparece como SG4; ela
foi testada em harness próprio que decodifica o SG6
(`tests/smoke_z80.py`) e ainda não foi conferida no MAME4droid nem em
hardware real.

## Como carregar

É preciso a expansão de 48 KB instalada/ligada (no EMU1000, ligue a
PL48 ou a EM1000).

Fita principal (gaming, `TLOAD`): copie o `.wav` da versão escolhida
para a pasta `roms`, ao lado de `mc1000.zip`; inicie a máquina até o
prompt do BASIC; monte e rebobine a fita (Gerenciador de Arquivos →
Cassete); digite `TLOAD` e aperte Play no Controle da Fita. A tela
fica parada depois do `TLOAD` enquanto a máquina escuta — é esperado.

Alternativa (BASIC): monte o `.wav` com `-basic` no nome, digite
`LOAD`, aperte Play e depois `RUN`. Rebobine antes de tentar de novo.

As fitas foram geradas com `--fast` (para emulador); em hardware real
pode ser preciso regenerar sem essa opção pelo `build.sh`.

## Controles

Quem começa escolhe o modo: **M/espaço** = teclado, **fogo** =
joystick (não misture no meio do jogo — o Q é o "baixo" do joystick 1).

- Teclado: **Q/A** sobe/desce nos menus, **O/P** esquerda/direita
  (troca comprar/vender no mercado; P escala o melhor 11 na tela de
  escalação), **M/espaço/ENTER** confirma, **B** volta.
- Joystick 1: direções + fogo confirma (esquerda volta/troca de modo
  conforme a tela).
- Na partida, **M/fogo** pula para o resultado.

As telas de tabela redesenham por inteiro a cada tecla e levam cerca
de um segundo para atualizar — é o ritmo do jogo, sem pressa.

## Construção e testes

Fonte único em `src/football-manager.c` (a monocromática por `-DMONO`),
compilado com z88dk `+mc1000`, modo de jogo do MC-1000 (IRQ da ROM não
encadeada, tick próprio de 368 Hz, matriz lida direto pelo AY-3-8910).
`./build.sh` recompila as duas versões nas duas fitas. Binários de
24,3 KB (mono) e 25,4 KB (CG6) — ver o requisito de 48 KB acima.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas duas versões, com RAM de 64 KB simulada): título e modo
de jogo, escolha do time, menu, escalação (tira/põe jogador, melhor
11), treino uma vez por semana, mercado (compra e venda), tabela,
finanças, partida com cena SG6/RG6 e pulo para o resultado, soma da
tabela e do caixa na rodada, fim de temporada com subida de divisão,
demissão por caixa negativo e recomeço pelo joystick.
**49/49 verificações na CG6/SG6 e 48/48 na mono RG6** (a CG6 tem uma
verificação a mais: a volta da porta `$80` ao CG6 após a partida).

O que os testes não provam: carga por fita, cores exatas, ritmo e
leitura de teclado/joystick no aparelho — isso só o teste no
MAME4droid/EMU1000 do Marcelo confirma (e, para o SG6, se o driver
renderiza o modo). Se algo sair errado, uma foto da tela ajuda a
diagnosticar.

Limites conhecidos: exige expansão de 48 KB (acima); sem salvar a
carreira em fita; um jogador; a simulação da partida é por
probabilidade de gol por minuto a partir dos setores escalados, sem
táticas além da escalação e do treino; nomes de times e jogadores são
inventados e se repetem entre carreiras.

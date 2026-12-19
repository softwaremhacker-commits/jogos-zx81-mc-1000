# Ship of Doom — CCE MC-1000

Conversão homebrew de **Adventure C: Ship of Doom** (Artic,
Sinclair ZX81) para o CCE MC-1000, em implementação original:
nenhuma ROM foi baixada e nenhum código, texto ou arte do
original foi copiado. O mapa, os enigmas, os textos em
português, as ilustrações dos locais e os sons foram criados
para o hardware do MC-1000 a partir da descrição pública do
jogo (nave capturada por feixe gravitacional, aviso do
androide Fred, cruzador que troca cérebros por microchips e
botão de controle na sala do computador).

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 06 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Em voo de reconhecimento, sua nave é puxada por um feixe
gravitacional para dentro de um cruzador alienígena. Fred, seu
androide, avisa: a tripulação escraviza humanoides trocando
cérebros por microchips. Explore **12 locais** — sua nave,
eclusa, corredor, observatório, sala escura, arsenal, bar
galáctico, banco, sala fria, fábrica de androides, sala de
conversão e sala do computador — coletando **8 itens** (óculos,
bateria, moeda, arma, traje, chave, cartão e um cristal raro
opcional) e resolvendo os enigmas: girar a manivela da eclusa,
óculos para a sala escura, traje para o frio mortal, chave
gelada para o armário do arsenal, bateria para carregar a
arma, moeda para o barman entregar o cartão, atirar no
androide guarda e abrir a porta do computador com o cartão.
**APERTAR BOTAO** desliga o feixe; volte à sua nave e
**DECOLAR** para fugir. Quebrar a janela do observatório ou
sentar na cadeira de conversão mata. Pontuação por itens,
enigmas, botão, cristal (+50) e fuga (+100); recorde na tela
de título.

Parser **verbo + substantivo** em português, digitado no
teclado: `PEGAR OCULOS`, `GIRAR MANIVELA`, `PAGAR BARMAN`,
`INSTALAR BATERIA`, `ATIRAR ANDROIDE`, `APERTAR BOTAO`,
`DECOLAR`, além de `EXAMINAR`, `LARGAR`, `ABRIR`, `USAR`,
`FALAR`, `VESTIR`, `OLHAR`, `AJUDA`, `I` (inventário) e
direções `NORTE/SUL/LESTE/OESTE` ou `N/S/L/O`. Verbos e
substantivos casam pelas **2 primeiras letras** (`PE OCULOS`
funciona; `CADEIRA`×`CARTAO` e `BARMAN`×`BATERIA` se separam
pela 3ª letra). ENTER executa, DEL apaga.

## As duas versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `ship-of-doom.wav/.cas`, `ship-of-doom-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, branco sobre preto, porta `$80=$9E` | `ship-of-doom-mono.wav/.cas`, `ship-of-doom-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: o original é um adventure de texto, então a
**fiel monocromática RG6** reproduz a leitura do ZX81 — texto e
ilustração de cada local em branco sobre preto. A **paralela
colorida CG6** usa fundo azul, texto amarelo e a ilustração de
cada local em blocos coloridos (guarda vermelho, androides
amarelos, gelo branco...). SG6 não foi usado: no MC-1000 de
fábrica o A/S é **global** na porta `$80`, sem misturar texto
com blocos, e as letras de bloco do SG6 caberiam só umas 8
linhas por tela, pouco para descrição, saídas, itens, mensagens
e o comando digitado; as ilustrações em blocos vão em CG6/RG6.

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

Teclado obrigatório, como no original: **ENTER** começa e
executa o comando digitado, **DEL** apaga a última letra.
A tela redesenha a cada comando (leva um instante); a digitação
em si é imediata.

## Construção e testes

Fonte único em `src/ship-of-doom.c` (a variante mono por
`-DMONO`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz completa lida direto pelo AY-3-8910 com reg7 reescrito a
cada varredura, pontuação espelhada nas variáveis do modo de
jogo). `./build.sh` recompila as duas versões nas duas fitas e
confere o limite de 16 KB: binários CG6 de 15.605 bytes
(gaming) e 15.358 (BASIC), mono de 15.625 e 15.378; BSS
terminando em `$3DF5`/`$3FD3` (CG6) e `$3E09`/`$3FE7` (mono) —
**cabe na máquina de 16 KB de fábrica nas quatro variantes, sem
PL48**. Para caber, o escopo foi cortado em relação ao original
(que tinha dezenas de locais e objetos): aqui são 12 locais e
8 itens, textos curtos, ilustrações em tabelas de blocos e
parser de 2 letras; sem salvar partida e sem alienígenas
aleatórios — o guarda da fábrica é o confronto fixo.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas duas versões, digitando comandos de verdade
na matriz): título e porta de vídeo, matriz completa varrida
sem violação de direção do AY, início com ENTER, `EXAMINAR
FRED`, `DECOLAR` falhando com o feixe ligado, eclusa fechada e
`GIRAR MANIVELA`, AJUDA/inventário/comando desconhecido, sala
escura barrada sem óculos, `PEGAR OCULOS` com erro corrigido
pelo DEL, bateria, moeda no banco, arma trancada, sala fria
barrada sem traje, traje, chave no gelo, `ABRIR ARMARIO`,
arma, `INSTALAR BATERIA`, `PAGAR BARMAN` e cartão, fábrica e
cristal, leste barrado pelo guarda, `ATIRAR ANDROIDE`, porta
do computador barrada e `ABRIR PORTA`, `APERTAR BOTAO`, volta
à nave, **vitória com 355 pontos e recorde**, recomeço e morte
quebrando a janela do observatório. **49/49 verificações em
cada versão** (CG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado no aparelho — isso só o teste no
MAME4droid do Marcelo confirma. Se algo sair errado, uma foto da
tela ajuda a diagnosticar.

Limites conhecidos: mapa de 12 locais e 8 itens (o original era
maior); textos curtos sem acentos (fonte 3×5 própria); parser
de 2 letras aceita abreviações generosas; um jogador; sem
salvar partida; redesenho da tela a cada comando leva um
instante.

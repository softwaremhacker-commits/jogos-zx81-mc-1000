# Inca Curse — CCE MC-1000

Conversão homebrew de **Adventure B: Inca Curse** (Artic,
Sinclair ZX81) para o CCE MC-1000, em implementação original:
nenhuma ROM foi baixada e nenhum código, texto ou arte do
original foi copiado. O mapa, os enigmas, os textos em
português, as ilustrações dos locais e os sons foram criados
para o hardware do MC-1000 a partir da descrição pública do
jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 06 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Você está numa clareira da selva sul-americana, junto a um
templo inca intocado. Entre, saqueie os tesouros e **volte à
clareira vivo**: um só tesouro já conclui a aventura, mas cada
um vale pontos — medalhão (200), moedas (150), vaso (250),
esmeralda (400), ídolo (500) e diadema (600) — e a ganância é
o risco. São **11 locais** (clareira, degraus, antecâmara, sala
do fogo, sala dos servos, sala do sacrifício, nicho, piscina
sagrada, galeria, masmorra de areia e cripta) e **4
ferramentas** (faca, galho, tocha e corda), com **limite de
carga de 6 itens**: sair com os 6 tesouros exige largar as
ferramentas pelo caminho. Enigmas: o galho é pesado de folhas
(corte com a faca) e serve de alavanca na porta de pedra e na
pedra do nicho; o medalhão na brasa só sai puxado com o galho;
a tocha acende na sala do fogo e abre a cripta escura (mas
apaga se você mergulhar na piscina atrás do vaso); o ídolo está
ligado a um fio de armadilha de dardos (corte antes de pegar);
a masmorra de areia sobe a cada comando e só se sai pela corda.
Beber da piscina mata. Pontuação máxima **2250** (tesouros +
enigmas + fuga); recorde na tela de título. Atenção: voltar à
clareira carregando tesouro **encerra** a aventura, como no
original — deposite e recolha dentro do templo antes de sair.

Parser **verbo + substantivo** em português, digitado no
teclado: `PEGAR GALHO`, `CORTAR FOLHAS`, `CORTAR FIO`,
`ABRIR PORTA`, `MOVER PEDRA`, `ACENDER TOCHA`, `USAR CORDA`,
além de `EXAMINAR`, `LARGAR`, `OLHAR`, `ESPERAR`, `AJUDA`, `I`
(inventário) e direções `NORTE/SUL/LESTE/OESTE` ou `N/S/L/O`.
Verbos e substantivos casam pelas **2 primeiras letras**
(`PE GALHO` funciona). ENTER executa, DEL apaga.

## As duas versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `inca-curse.wav/.cas`, `inca-curse-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, branco sobre preto, porta `$80=$9E` | `inca-curse-mono.wav/.cas`, `inca-curse-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: o original é um adventure de texto, então a
**fiel monocromática RG6** reproduz a leitura do ZX81 — texto e
ilustração de cada local em branco sobre preto. A **paralela
colorida CG6** usa fundo verde selva, texto amarelo, céu e pedra
azuis, perigo vermelho e ouro amarelo (pirâmide, brasa, ídolo e
tesouros dourados). SG6 não foi usado: no MC-1000 de fábrica o
A/S é **global** na porta `$80`, sem misturar texto com blocos,
e as letras de bloco do SG6 caberiam só umas 8 linhas por tela,
pouco para descrição, saídas, itens, mensagens e o comando
digitado; as ilustrações em blocos vão em CG6/RG6.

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

Fonte único em `src/inca-curse.c` (a variante mono por
`-DMONO`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz completa lida direto pelo AY-3-8910 com reg7 reescrito a
cada varredura, pontuação espelhada nas variáveis do modo de
jogo). `./build.sh` recompila as duas versões nas duas fitas e
confere o limite de 16 KB: binários de 15.005–15.272 bytes, BSS
terminando em `$3C94`/`$3CA8` (gaming) e `$3E72`/`$3E86`
(BASIC) — **cabe na máquina de 16 KB de fábrica nas quatro
variantes, sem PL48**. Para caber, o escopo foi cortado em
relação ao original (que tinha dezenas de locais e 8 tesouros):
aqui são 11 locais, 6 tesouros e 4 ferramentas, textos curtos,
ilustrações em tabelas de blocos e parser de 2 letras.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas duas versões, digitando comandos de verdade
na matriz): título e porta de vídeo, matriz completa varrida
sem violação de direção do AY, início com ENTER, galho pesado
de folhas com erro corrigido pelo DEL, AJUDA/inventário/comando
desconhecido, faca nos degraus, porta de pedra barrando,
cortar folhas, abrir a porta com o galho, medalhão quente sem
galho e puxado com ele, acender a tocha, corda, moedas sob a
pedra, mover a pedra, mãos cheias (6 itens), depósito dos
tesouros na antecâmara, examinar o altar, cortar o fio, ídolo,
vaso mergulhando e apagando a tocha, cripta barrada sem luz,
reacender, diadema, masmorra de areia com contagem, esmeralda,
subir pela corda, largar as ferramentas, recolher os 6
tesouros e **vitória na clareira com 2250 pontos e recorde**,
recomeço e morte nos dardos do altar, recomeço e morte
soterrado na areia. **52/52 verificações em cada versão**
(CG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado no aparelho — isso só o teste no
MAME4droid do Marcelo confirma. Se algo sair errado, uma foto da
tela ajuda a diagnosticar.

Limites conhecidos: mapa de 11 locais e 6 tesouros (o original
era bem maior); textos curtos sem acentos (fonte 3×5 própria);
parser de 2 letras aceita abreviações generosas; um jogador;
sem salvar partida (o original tinha save em fita); redesenho
da tela a cada comando leva um instante.

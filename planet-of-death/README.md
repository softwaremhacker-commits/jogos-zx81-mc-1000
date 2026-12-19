# Planet of Death — CCE MC-1000

Conversão homebrew de **Adventure A: Planet of Death** (Artic,
Sinclair ZX81) para o CCE MC-1000, em implementação original:
nenhuma ROM foi baixada e nenhum código ou texto do original foi
copiado. O mapa, os enigmas, os textos em português, as
ilustrações dos locais e os sons foram criados para o hardware
do MC-1000 a partir da descrição pública do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 05 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Você acorda numa cápsula de fuga caída num planeta hostil. A
nave de resgate, ao sul da planície de cinzas, está sem energia
e sem combustível. Explore **12 locais** — planície, crateras,
floresta de cristal, ruínas, ninho da fera, lago ácido, caverna
escura, laboratório, torre de sinal, cratera tóxica — coletando
**8 itens** (lanterna, barra, fruta, chave, máscara, tanque,
célula e um cristal raro opcional) e resolvendo os enigmas:
a fera faminta guarda a chave, a pedra da caverna esconde o
tanque, a porta do laboratório pede a chave magnética, o gás
tóxico pede máscara e a caverna pede lanterna. Instale a célula
e o tanque na nave e **DECOLAR** para escapar. Beber do lago
ácido mata. Pontuação por itens, enigmas, instalação, cristal
(+50) e fuga (+100); recorde na tela de título.

Parser **verbo + substantivo** em português, digitado no
teclado: `PEGAR LANTERNA`, `ABRIR PORTA`, `DAR FRUTA`,
`MOVER PEDRA`, `INSTALAR CELULA`, `DECOLAR`, além de
`EXAMINAR`, `LARGAR`, `USAR`, `OLHAR`, `AJUDA`, `I`
(inventário) e direções `NORTE/SUL/LESTE/OESTE` ou `N/S/L/O`.
Verbos e substantivos casam pelas **2 primeiras letras**
(`PE LANTERNA` funciona). ENTER executa, DEL apaga.

## As duas versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `planet-of-death.wav/.cas`, `planet-of-death-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, branco sobre preto, porta `$80=$9E` | `planet-of-death-mono.wav/.cas`, `planet-of-death-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: o original é um adventure de texto, então a
**fiel monocromática RG6** reproduz a leitura do ZX81 — texto e
ilustração de cada local em branco sobre preto. A **paralela
colorida CG6** usa fundo azul, texto amarelo e a ilustração de
cada local em blocos coloridos (floresta verde, lago ácido
vermelho, fera vermelha, nave amarela...). SG6 não foi usado:
no MC-1000 de fábrica o A/S é **global** na porta `$80`, sem
misturar texto com blocos, e as letras de bloco do SG6
caberiam só umas 8 linhas por tela, pouco para descrição,
saídas, itens, mensagens e o comando digitado; as ilustrações
em blocos vão em CG6/RG6.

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

Fonte único em `src/planet-of-death.c` (a variante mono por
`-DMONO`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz completa lida direto pelo AY-3-8910 com reg7 reescrito a
cada varredura, pontuação espelhada nas variáveis do modo de
jogo). `./build.sh` recompila as duas versões nas duas fitas e
confere o limite de 16 KB: binários de ~15,1–15,4 KB, BSS
terminando em `$3CE9`/`$3CFD` (gaming) e `$3EC7`/`$3EDB`
(BASIC) — **cabe na máquina de 16 KB de fábrica nas duas
fitas, sem PL48**. Para caber, os textos são curtos, as
ilustrações são tabelas de blocos e o parser casa pelas 2
primeiras letras.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas duas versões, digitando comandos de verdade
na matriz): título e porta de vídeo, matriz completa varrida
sem violação de direção do AY, início com ENTER, `PEGAR
LANTERNA` com erro corrigido pelo DEL, AJUDA/inventário/comando
desconhecido, barra nas crateras, gás tóxico barrado sem
máscara, fruta e fera (chave guardada, `DAR FRUTA`, pegar a
chave), máscara no lago, caverna com lanterna, tanque preso,
`MOVER PEDRA`, cristal na cratera tóxica, porta trancada e
`ABRIR PORTA`, célula no laboratório, `DECOLAR` falhando sem
instalar, instalação da célula e do tanque, **vitória com 355
pontos e recorde**, recomeço e morte bebendo do lago ácido.
**42/42 verificações em cada versão** (CG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado no aparelho — isso só o teste no
MAME4droid do Marcelo confirma. Se algo sair errado, uma foto da
tela ajuda a diagnosticar.

Limites conhecidos: mapa de 12 locais e 8 itens (o original era
maior); textos curtos sem acentos (fonte 3×5 própria); parser
de 2 letras aceita abreviações generosas; um jogador; sem
salvar partida; redesenho da tela a cada comando leva um
instante.

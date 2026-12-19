# Espionage Island — CCE MC-1000

Conversão homebrew de **Adventure D: Espionage Island** (Artic,
Sinclair ZX81) para o CCE MC-1000, em implementação original:
nenhuma ROM foi baixada e nenhum código, texto ou arte do
original foi copiado. O mapa, os enigmas, os textos em
português, as ilustrações dos locais e os sons foram criados
para o hardware do MC-1000 a partir da descrição pública do
jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 06 do conjunto ZX81 → MC-1000. Não publicado no GitHub.

## O jogo

Seu avião de reconhecimento foi atingido sobre a ilha inimiga.
Pegue o paraquedas, vista-o, abra a porta e **SALTE** — e não
esqueça de **PUXAR ALCA** na queda. Já na ilha, explore
**12 locais** — praia, destroços, selva, aldeia, depósito,
posto de guarda, acampamento, escritório, torre de vigia e o
cais escondido — coletando **8 itens** (paraquedas, lanterna,
colar, chave, uniforme, mapa, documentos e um binóculo
opcional) e resolvendo os enigmas: o colar escondido nos
destroços compra a chave da nativa, o depósito trancado e
escuro guarda uniforme e mapa, o guarda só deixa passar quem
veste o uniforme, o mapa revela o código do cofre onde estão
os documentos — o segredo da ilha. De uniforme e com os
documentos, **FUGIR** de barco no cais, rumo ao porta-aviões.
Saltar sem paraquedas, esperar demais na queda ou nadar entre
tubarões mata. Pontuação por itens, enigmas, binóculo (+50) e
fuga (+100); recorde na tela de título.

Parser **verbo + substantivo** em português, digitado no
teclado: `PEGAR PARAQUEDAS`, `VESTIR UNIFORME`, `ABRIR PORTA`,
`SALTAR`, `PUXAR ALCA`, `DAR COLAR`, `ABRIR COFRE`, `FUGIR`,
além de `EXAMINAR`, `LARGAR`, `USAR`, `OLHAR`, `AJUDA`, `I`
(inventário) e direções `NORTE/SUL/LESTE/OESTE` ou `N/S/L/O`.
Verbos e substantivos casam pelas **2 primeiras letras**
(`PE PARAQUEDAS` funciona). ENTER executa, DEL apaga.

## As duas versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `espionage-island.wav/.cas`, `espionage-island-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, branco sobre preto, porta `$80=$9E` | `espionage-island-mono.wav/.cas`, `espionage-island-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: o original é um adventure de texto, então a
**fiel monocromática RG6** reproduz a leitura do ZX81 — texto e
ilustração de cada local em branco sobre preto. A **paralela
colorida CG6** usa fundo azul, texto amarelo e a ilustração de
cada local em blocos coloridos (selva e barracas verdes, barco
vermelho, guarda vermelho...). SG6 não foi usado: no MC-1000 de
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
A tela redesenha a cada comando (leva um instante); digite em
ritmo normal, sem correr.

## Construção e testes

Fonte único em `src/espionage-island.c` (a variante mono por
`-DMONO`), compilado com z88dk `+mc1000`, modo de jogo do
MC-1000 (IRQ da ROM não encadeada, tick próprio de 368 Hz,
matriz completa lida direto pelo AY-3-8910 com reg7 reescrito a
cada varredura, pontuação espelhada nas variáveis do modo de
jogo). `./build.sh` recompila as duas versões nas duas fitas e
confere o limite de 16 KB: binários de 14.634–14.901 bytes, BSS
terminando em `$3B21`/`$3B35` (gaming CG6/mono) e
`$3CFF`/`$3D13` (BASIC CG6/mono) — **cabe na máquina de 16 KB
de fábrica nas quatro variantes, sem PL48**. Para caber, os
textos são curtos, as ilustrações são tabelas de blocos e o
parser casa pelas 2 primeiras letras; o escopo foi reduzido
para 12 locais e 8 itens (o original era bem maior).

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`,
mesmo roteiro nas duas versões, digitando comandos de verdade
na matriz): título e porta de vídeo, matriz completa varrida
sem violação de direção do AY, início com ENTER, salto barrado
com a porta fechada, `PEGAR PARAQUEDAS` com erro corrigido pelo
DEL, vestir/abrir/saltar/`PUXAR ALCA` e pouso,
AJUDA/inventário/comando desconhecido, lanterna e colar
escondido nos destroços, depósito trancado, chave guardada pela
nativa e troca pelo colar, depósito com chave e lanterna,
uniforme, mapa e código do cofre, guarda barrando sem uniforme,
torre e binóculo, documentos presos no cofre, `ABRIR COFRE`,
fuga barrada sem uniforme, **vitória com 315 pontos e recorde**,
recomeço e morte saltando sem paraquedas.
**47/47 verificações em cada versão** (CG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
e leitura de teclado no aparelho — isso só o teste no
MAME4droid do Marcelo confirma. Se algo sair errado, uma foto da
tela ajuda a diagnosticar.

Limites conhecidos: mapa de 12 locais e 8 itens (o original era
maior); textos curtos sem acentos (fonte 3×5 própria); parser
de 2 letras aceita abreviações generosas; um jogador; sem
salvar partida; redesenho da tela a cada comando leva um
instante.

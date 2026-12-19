# Aventuras na Selva — CCE MC-1000

Conversão homebrew do clássico brasileiro **Aventuras na Selva**
(Renato Degiovani, 1983, Sinclair ZX81/TK) para o CCE MC-1000, em
implementação original: nenhuma ROM foi baixada e nenhum código,
texto, mapa, desenho ou som do original foi copiado. O mapa, os
textos em português, os itens, as ilustrações em blocos e os sons
foram criados para o hardware do MC-1000 a partir das descrições
públicas do jogo.

**Preparado pelo Dr. Marcelo Coelho Silva, advogado OAB-ES 28266.**

Sequência 05 do conjunto ZX 81 - MC 1000. Não publicado no GitHub.

## O jogo

Seu avião caiu na selva. Adventure **textual em português**, com
parser de **verbo + objeto** digitado no teclado (ex.:
`PEGAR FACAO`, `IR NORTE`, `ABRIR PORTA`, `ACENDER FOGUEIRA`;
aceita abreviações de 3+ letras e as direções `N`, `S`, `L`, `O`).
São **13 locais** — clareira do avião, mata, rio, margem de lama,
cabana abandonada, trilha de pedras, caverna, cachoeira, mirante,
pântano, árvore gigante e posto de pesquisa — e **14 itens**
(facão, cantil, mapa, fruta, fósforo, remédio, lanterna, corda,
espelho, chave, pilha, madeira, peixe e a estátua de ouro), com
mochila para até 7 objetos.

Sobrevivência importa: **saúde, fome e sede** caem a cada comando
e a cada deslocamento; coma fruta ou peixe (dá para **pescar** no
rio), beba água e encha o cantil. Perigos: o **jacaré** do pântano
(recua diante do facão), a **caverna escura** (sem lanterna com
pilha, tropeça e perde saúde), mosquitos e a cabana **trancada**
(a chave brilha na margem de lama). Objetivo: pegar a **estátua
de ouro** no fundo da caverna e **sinalizar o resgate do mirante**
— fogueira com fósforo e madeira cortada na mata, ou flashes do
espelho da árvore gigante. Sinalizar sem o tesouro também resgata,
mas vale menos. Pontos por explorar, resolver enigmas e pelo
resgate; recorde na tela de título. `AJUDA` lista os comandos,
`PONTOS` lembra o objetivo, `INVENTARIO` mostra a mochila.

## As duas versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `aventuras-na-selva.wav/.cas`, `aventuras-na-selva-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, branco sobre preto, porta `$80=$9E` | `aventuras-na-selva-mono.wav/.cas`, `aventuras-na-selva-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |

Escolha de vídeo: adventure é jogo de texto, então a **fiel
monocromática RG6** reproduz a leitura do ZX81/TK — descrição,
saídas, itens, resposta e estado em branco sobre preto, com a
ilustração do local em silhueta. A **paralela colorida CG6** usa
céu azul, mata verde, texto amarelo e **ilustrações de blocos da
selva por local** (avião caído, rio, cachoeira, cabana, caverna
com o tesouro, mirante com bandeira, pântano com jacaré, árvore
gigante...). SG6 não foi usado: no MC-1000 de fábrica o A/S é
**global** na porta `$80`, sem misturar texto com blocos, e as
letras de bloco do SG6 caberiam só umas 8 linhas por tela, pouco
para descrição, resposta e comando; os blocos vão em CG6.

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

Teclado, digitando os comandos letra a letra e **ENTER** para
executar; **DEL** apaga a última letra. Na tela de título e na de
fim, ENTER (ou M/espaço/fogo do joystick 1) começa. A matriz é
lida inteira (linhas Y0–Y7 × colunas D0–D5) direto pelo
AY-3-8910, com o registrador 7 reescrito a cada varredura.

## Construção e testes

Fonte único em `src/aventuras-na-selva.c` (a variante mono por
`-DMONO`), compilado com z88dk `+mc1000`, modo de jogo do MC-1000
(IRQ da ROM não encadeada, tick próprio de 368 Hz, pontuação
espelhada nas variáveis do modo de jogo). `./build.sh` recompila
as duas versões nas duas fitas. Binários de 14,9–15,3 KB, BSS
terminando em `$3C91`/`$3C95` (gaming CG6/mono) e
`$3E6F`/`$3E73` (BASIC) — **cabe na máquina de 16 KB** nas quatro
fitas, sem expansão.

Smoke tests em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas duas versões, com os comandos **digitados letra a
letra na matriz simulada**): título e porta de vídeo, matriz
inteira varrida sem violação de direção do AY, ajuda, parser
(PEGAR/INVENTARIO/EXAMINAR/ACENDER e comando inválido), caverna
escura barrando sem lanterna, fruta e madeira na mata, chave e
cabana trancada, fósforo e pilha, lanterna do posto acesa, beber/
encher/pescar/comer no rio, mirante, espelho na árvore, jacaré
recua do facão, fundo da caverna com luz, estátua de ouro e
**fogueira no mirante = resgate com tesouro (945 pontos, 27
movimentos)**, recomeço e morte. **46/46 verificações em cada
versão** (CG6 e mono RG6).

O que os testes não provam: carga por fita, cores exatas, ritmo
de redesenho da tela a cada comando e leitura do teclado no
aparelho — isso só o teste no MAME4droid do Marcelo confirma. Se
algo sair errado, uma foto da tela ajuda a diagnosticar.

Limites conhecidos: 13 locais e 14 itens (o original tinha um
mundo maior); parser de um verbo + um objeto, sem artigos nem
frases compostas; textos sem acentos (fonte 3×5 própria); um
jogador; sem salvar partida; a tela redesenha a cada comando
(ritmo de adventure, sem pressa).

# Test Match — CCE MC-1000

Conversão homebrew em implementação original do críquete
de overs limitados, a partir das regras públicas do
esporte: duas entradas (innings), 11 jogadores por time,
10 wickets por entrada, overs de 6 bolas legais,
corridas de 0/1/2/3, boundary de 4, six de 6, wide e
no-ball valendo 1 corrida extra sem contar a bola, troca
de strike em corrida ímpar e no fim do over, alvo igual
ao total da primeira entrada mais 1, vitória por
corridas ou por wickets restantes e empate se os totais
igualarem. Nenhuma ROM foi baixada e nenhum código,
desenho ou som de qualquer original foi copiado; o modelo
probabilístico de cada bola, os desenhos e os sons foram
criados para o hardware do MC-1000.

**Pendência declarada:** a busca pública para confirmar a
edição ZX81 de *Test Match* e suas regras específicas
falhou nesta sessão (ferramenta de busca indisponível nas
tentativas feitas), então a edição ZX81 está **sem
confirmação** — confirmar antes de publicar, como nas
pendências da sequência 19. O jogo entregue é o críquete
pelas regras públicas do esporte, sem presumir detalhes
de nenhuma edição específica.

**Preparado por Marcelo Coelho Silva.**

Sequência 20 do conjunto ZX 81 - MC 1000. Não publicado
no GitHub.

## O jogo

Campo visto de cima, com o pitch no meio, stumps nas duas
pontas, o par de rebatedores, o arremessador, defensores
e a bola na posição do último lance. No título escolhe-se
a duração: **5, 10 ou 20 overs por entrada**.

1. **Primeira entrada — você rebate.** Em cada bola,
   escolha a tacada: **DEFESA** (quase não perde wicket,
   pouca corrida), **NORMAL**, **ATAQUE** ou **ALTA**
   (muito six, muito wicket). Rebatedor do fim da ordem
   é mais fraco e cai mais fácil.
2. **Intervalo** — o total vira alvo para a CPU.
3. **Segunda entrada — você defende.** Em cada bola,
   escolha o arremesso: **RÁPIDA** (mais bolas sem
   corrida), **SWING** (wicket mais fácil no começo),
   **SPIN** (wicket, mas cede singles) ou **YORKER**
   (corta o boundary, mas erra mais wide). A CPU rebate
   com agressão conforme a taxa de corridas de que
   precisa.

O placar mostra total/wickets, overs-bolas, alvo na
segunda entrada e as corridas do par em campo (o `*`
marca quem está no strike). O resultado sai por corridas
(se você defender) ou por wickets restantes (se a CPU
alcançar o alvo), com empate possível.

Adaptações declaradas: sem sorteio de moeda (você sempre
rebate primeiro), sem declaração de entrada, sem detalhe
de LBW/run-out/caught (toda eliminação é "ELIMINADO"),
sem extras além de wide/no-ball e sem placar individual
completo na tela (só o par em campo). O modelo de
probabilidades por tacada/arremesso é original desta
conversão.

## As três versões

| Versão | Modo de vídeo | Fitas (gaming / BASIC) | Previews |
|---|---|---|---|
| **Colorida CG6** | CG6 128×192, 4 cores (CSS=0), porta `$80=$98` | `test-match.wav/.cas`, `test-match-basic.wav/.cas` | `preview.png`, `preview-title.png` |
| **Fiel monocromática** | RG6/HGR 256×192, preto sobre branco, porta `$80=$9E` | `test-match-mono.wav/.cas`, `test-match-mono-basic.wav/.cas` | `preview-mono.png`, `preview-title-mono.png` |
| **Blocos SG6** | Semigráfico 6, 64×48 blocos, 4 cores (CSS=0) + preto, porta `$80=$60` | `test-match-sg6.wav/.cas`, `test-match-sg6-basic.wav/.cas` | `preview-sg6.png`, `preview-title-sg6.png` |

Escolha de vídeo: a **CG6** é a paralela colorida —
campo verde com boundary vermelho, pitch amarelo,
jogadores azuis e bola vermelha sobre fundo azul. A
**monocromática RG6** é a fiel ao ZX81, preto sobre
branco. A **SG6** é o campo em blocos sobre fundo preto,
com placar em mini-fonte e título, mensagens e menu em
letras de bloco.

Ressalvas do semigráfico no MC-1000 de fábrica: o A/S é
**global** na porta `$80` — a tela inteira é texto, SG4
ou SG6, **sem misturar texto com blocos**. Por isso
título, ajuda e mensagens da versão SG6 vão em letras de
bloco. Cada célula de caractere do SG6 (2×3 blocos) tem
uma cor só, então células vizinhas podem herdar a cor
uma da outra nas células compartilhadas. O **EMU1000 não
renderiza SG6**: a versão foi testada em harness próprio
que decodifica o SG6 (`tests/smoke_z80.py
test-match-sg6`) e ainda não foi conferida no MAME4droid
nem em hardware real.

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

No título: **1/2/3** escolhem 5/10/20 overs por entrada,
**H** abre a ajuda, **M**/espaço começam pelo teclado e o
**fogo** do joystick começa no modo joystick. Quem abre
pelo fogo joga de joystick (não misture as direções no
meio da partida).

Na partida:

- **1–4** escolhem a tacada (rebatendo) ou o arremesso
  (defendendo); **O/P** também movem a escolha.
- **M**/espaço (ou **fogo**) lançam a bola.
- Joystick: direções movem a escolha, fogo lança.
- **ENTER** pausa, **0** abandona e volta ao título. No
  intervalo e no fim, **M**/fogo continua.

## Construção e testes

Fonte único em `src/test-match.c` (as três versões saem
de `-DMONO` e `-DSG6`), compilado com z88dk `+mc1000`,
modo de jogo do MC-1000 (IRQ da ROM não encadeada, tick
próprio de 368 Hz, matriz lida direto pelo AY-3-8910).
`./build.sh` recompila as três versões nas duas fitas e
confere BSS < `$4000`. Sem soma de comparações booleanas
no fonte (o sccz80 miscompila esse padrão).

Tamanhos (binário / fim do BSS, limite de 16 KB com BSS <
`$4000`): CG6 gaming 11123 bytes / `$2C73`, CG6 BASIC
10876 / `$2E51`; mono gaming 11155 / `$2C93`, mono BASIC
10908 / `$2E71`; SG6 gaming 10863 / `$2B6F`, SG6 BASIC
10616 / `$2D4D`.

Smoke tests em emulador Z80 genérico
(`tests/smoke_z80.py`, mesmo roteiro nas três versões,
com o módulo `z80` no `PYTHONPATH`), jogados de verdade
na matriz simulada: título, ajuda e volta, escolha de
overs (5/10), início pelo teclado, escolha de tacada por
1–4 e O/P, seis bolas, pausa congelando os lançamentos,
**partida completa de 5 overs por entrada** (primeira
entrada até o intervalo com alvo conferido, defesa com
escolha de arremesso e resultado final conferido por
margem), posição montada de última bola com 9 wickets e
perseguição a 2 corridas do alvo decidindo a partida,
abandono com 0 e, em máquina fresca, joystick (fogo
começa, quatro direções movem a escolha, fogo lança a
bola). **30/30 verificações em cada versão** (CG6, mono RG6 e
SG6; nos roteiros executados, partida de 41/3 contra
37/3 com alvo 42, vitória por 4 corridas, e a posição
montada terminou em empate 51/9). As prévias saem do framebuffer
desse teste.

O que os testes não provam: carga por fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso só
o teste no MAME4droid do Marcelo confirma (e, para o SG6,
se o driver do MAME renderiza o modo). Se algo sair
errado, uma foto da tela ajuda a diagnosticar.

## Arquivos

- `src/test-match.c` — código-fonte completo e original
  (as três versões por `-DMONO`/`-DSG6`).
- `test-match.bin` / `.cas` / `.wav` — colorida principal
  (modo de jogo/TLOAD; BSS até `$2C73`).
- `test-match-basic.bin` / `.cas` / `.wav` — colorida
  reserva `LOAD` + `RUN` (BSS até `$2E51`).
- `test-match-mono.bin` / `.cas` / `.wav` — fiel
  monocromática principal (TLOAD; BSS até `$2C93`).
- `test-match-mono-basic.bin` / `.cas` / `.wav` — fiel
  reserva (BSS até `$2E71`).
- `test-match-sg6.bin` / `.cas` / `.wav` — blocos SG6
  principal (TLOAD; BSS até `$2B6F`).
- `test-match-sg6-basic.bin` / `.cas` / `.wav` — SG6
  reserva (BSS até `$2D4D`).
- `test-match*.map` — símbolos dos builds (o smoke lê as
  variáveis por eles).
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

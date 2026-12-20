# Golden Apple — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 73 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Undertale**, mas não se confirmou edição ZX81
dele nas descrições públicas (é um jogo moderno, sem edição
Sinclair). No lugar entrou **Golden Apple** (*Adventure E*, Artic
Computing, 1983), clássico confirmado do ZX81 — resenha da época
registra a edição para o ZX81 de 16K ao lado da de ZX Spectrum — e
ainda não convertido no conjunto (conferido nas pastas já
convertidas e nas outras pastas da sequência 73 antes de codar).

## O jogo

Aventura de tesouros: você percorre uma grande mansão, um navio e
uma ilha montanhosa em busca da Maçã Dourada. São **13 tesouros**
escondidos pelos três cenários; pegue-os e deposite-os no lugar
seguro, o **estudo** da mansão (100 pontos por tesouro). Vence ao
depositar os 13. Você carrega até 10 itens por vez, então fará
várias viagens.

Ferramentas abrem o caminho: a **chave** (na estufa) destranca a
porta da mansão, a **lâmpada** (na cozinha) ilumina o porão, a
**corda** (no cais) permite subir ao templo da ilha, a **bússola**
(na cabine) permite navegar até a ilha e o **espelho** (na
biblioteca) protege você da estátua que vigia a Maçã Dourada.

Recriação original a partir das descrições públicas do original:
nenhuma ROM foi baixada e nenhum código, texto, mapa ou desenho
original foi copiado — mapa, descrições, itens e enigmas são novos,
seguindo as regras públicas (mansão, navio, ilha montanhosa, 13
tesouros e depósito no lugar seguro). Adaptação declarada: em vez
de digitar comandos de texto, você escolhe num menu (saídas,
**PEGAR**, **DEPOSITAR**, **NAVEGAR**), o que também permite jogar
só com o joystick.

## Controles

Quem começa escolhe o controle — não misture os dois no meio do jogo:

- **Teclado** (comece com **M**, espaço ou ENTER): **7/6** move o
  cursor do menu, **8** escolhe, **P** pausa, **X** volta ao título.
  **H** no título mostra a ajuda.
- **Joystick 1** (comece com o fogo): cima/baixo move o cursor (o
  baixo é a linha do **Q** na matriz), direita ou fogo escolhe,
  fogo+baixo pausa.

## Versões e fitas

Três versões, cada uma em fita principal (modo de jogo, `TLOAD`) e
alternativa (BASIC, `LOAD` + `RUN`), em WAV e CAS — 12 fitas:

| Versão | Principal (TLOAD) | Alternativa (LOAD+RUN) |
|---|---|---|
| Colorida CG6 128×192 | `golden-apple.wav/.cas` | `golden-apple-basic.wav/.cas` |
| Fiel mono RG6/HGR 256×192 | `golden-apple-mono.wav/.cas` | `golden-apple-mono-basic.wav/.cas` |
| Blocos SG6 64×48 | `golden-apple-sg6.wav/.cas` | `golden-apple-sg6-basic.wav/.cas` |

Na SG6 o placar vai em letras de bloco (o A/S é global na porta
$80, sem mistura texto+blocos); o EMU1000 não renderiza SG6.

Para carregar: copie o WAV para a pasta `roms` ao lado do
`mc1000.zip`, ligue a máquina até o prompt do BASIC, monte e rebobine
a fita (Gerenciador de Arquivos → Cassette), digite `TLOAD` e aperte
Play no Controle da Fita. Na fita alternativa, digite `LOAD`, Play, e
depois `RUN`. As fitas foram geradas com `-Cz--fast` (carga rápida de
emulador); para hardware real, regrave sem essa opção pelo
`build.sh`.

## Técnica

z88dk `+mc1000`, modo de jogo, IRQ própria sem encadear a da ROM,
desenho incremental (só o que muda), matriz de teclado direta pelo
AY-3-8910 com o registrador 7 reescrito a cada varredura. Limite duro
de 16 KB: BSS abaixo de $4000 nos seis builds, conferido no
`build.sh` (CG6 $286F/$2A4D, mono $2895/$2A73, SG6 $2838/$2A16).
Smoke test em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões, teclado e joystick, sem pokes): título,
ajuda, pausa, cursor, porta trancada sem a chave, campanha completa
pela mansão, navio e ilha depositando os 13 tesouros e vencendo com
1300 pontos, volta ao título e joystick — 77 checks por versão,
todos OK.

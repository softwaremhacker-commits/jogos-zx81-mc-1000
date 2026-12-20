# Kludo — MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 72 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Hades**, mas não se confirmou edição ZX81
dele nas descrições públicas: as edições Sinclair encontradas são
de ZX Spectrum (aventura de texto espanhola de 1989, aventura da
Adventure Workshop de 1996 e o tiro *Hades Nebula*, de 1987), sem
nenhuma edição ZX81. No lugar entrou **Kludo** (Meow Micros, ZX81,
1983), clássico confirmado do ZX81 e ainda não convertido no
conjunto (conferido nas pastas já convertidas e nas outras pastas
da sequência 72 antes de codar).

## O jogo

O clássico jogo de dedução do assassinato na mansão. Um suspeito,
uma arma e um cômodo ficam escondidos como a solução; as outras
18 cartas são distribuídas, 9 para você e 9 para o computador.
São 6 suspeitos (Mostarda, Ameixa, Verde, Pavão, Escarlate e
Branca), 6 armas (candelabro, adaga, cano, revólver, corda e
chave) e 9 cômodos (estudo, hall, estar, biblioteca, bilhar,
jantar, estufa, salão e cozinha).

A cada turno você sugere um trio (suspeito + arma + cômodo): se o
computador tiver alguma dessas cartas, ele mostra uma delas e ela
fica eliminada no seu caderno (**X** = eliminada, **?** = em
aberto; na versão SG6, em aberto é **\***). Depois o computador
sugere um trio e você mostra uma carta sua, se tiver. Quando
restar um de cada, ligue **ACUSAR:SIM** na lista de suspeitos e
escolha o trio: acertou, caso resolvido (pontos: 1050 − 50 por
turno, mínimo 100); errou, perdeu. O computador também acusa
quando só resta um de cada para ele. O item **CADERNO** mostra as
três listas de eliminação, uma por página.

Recriação original a partir das descrições públicas do original e
das regras públicas do jogo de tabuleiro: nenhuma ROM foi baixada
e nenhum código, texto ou desenho original foi copiado. Adaptações
declaradas: duelo contra o computador (9 cartas para cada um, sem
deslocamento por dados no tabuleiro — a sugestão é feita direto
nas listas), nomes em português pelos codinomes de cor, caderno
de eliminação na tela com dedução automática quando ninguém
mostra um trio desconhecido (logo ele é a solução) e computador
que sugere trios ainda em aberto para ele, só elimina a carta que
você mostra (não faz a dedução do trio sem carta) e acusa quando
só resta um de cada.

## Controles

Quem começa escolhe o controle — não misture os dois no meio do jogo:

- **Teclado** (comece com **M**, espaço ou ENTER): **7/6** move o
  cursor, **8** escolhe (e vira a página do caderno), **5** volta
  uma lista ou sai do caderno, **M**/espaço continua nas telas de
  resultado, **P** pausa, **X** volta ao título. **H** no título
  mostra a ajuda.
- **Joystick 1** (comece com o fogo): cima/baixo move o cursor (o
  baixo é a linha do **Q** na matriz), direita ou fogo escolhe,
  esquerda volta, fogo continua nas telas de resultado,
  fogo+baixo pausa.

## Versões e fitas

Três versões, cada uma em fita principal (modo de jogo, `TLOAD`) e
alternativa (BASIC, `LOAD` + `RUN`), em WAV e CAS — 12 fitas:

| Versão | Principal (TLOAD) | Alternativa (LOAD+RUN) |
|---|---|---|
| Colorida CG6 128×192 | `kludo.wav/.cas` | `kludo-basic.wav/.cas` |
| Fiel mono RG6/HGR 256×192 | `kludo-mono.wav/.cas` | `kludo-mono-basic.wav/.cas` |
| Blocos SG6 64×48 | `kludo-sg6.wav/.cas` | `kludo-sg6-basic.wav/.cas` |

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
`build.sh` (CG6 $2E4E/$302C, mono $2E72/$3050, SG6 $2E17/$2FF5).
Smoke test em emulador Z80 genérico (`tests/smoke_z80.py`, mesmo
roteiro nas três versões, teclado e joystick, sem pokes): título,
ajuda, pausa, cursor, caderno nas três páginas, liga/desliga
acusação, campanha de dedução pelo caderno até acusar o trio certo
e vencer, volta ao título e joystick completo — 44 checks por
versão, todos OK.

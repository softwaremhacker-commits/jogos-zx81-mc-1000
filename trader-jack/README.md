# Trader Jack — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 77 do conjunto **ZX 81 - MC 1000**.

## Troca declarada

O título pedido era **Starfield**, mas as descrições
públicas **não confirmam edição ZX81**. O substituto
anterior, **Sniper**, já estava convertido na sequência 69
e foi descartado como duplicata. O substituto é
**Trader Jack**, da Work Force (1982), confirmado para o
**ZX81** 16K e ainda não convertido neste conjunto (slug
conferido na lista do repositório). A descrição pública da
época diz: aventura de comércio nas ilhas da Polinésia;
com **40.000 libras** comprar e aparelhar o navio, comprar
provisões e carga e comerciar entre as ilhas, com os
riscos e os lucros, até sair milionário ou sem nada.
Recriação original dessas regras públicas, sem ROM, código
ou arte copiados.

## O jogo

Você começa no Taiti com **40.000 libras**, 30 provisões,
casco 100 e porão para 24 cargas. No porto: **COMPRAR**,
**VENDER**, **ESTALEIRO** (provisões, reparo do casco e
ampliação do porão) e **ZARPAR** para outra ilha.
Adaptações declaradas: 6 ilhas (Taiti, Samoa, Fiji, Tonga,
Cook e Havaí), 6 mercadorias (copra, pérola, sândalo,
baunilha, concha e óleo) com preço por ilha — cada uma é
barata onde é produzida e cara na ilha seguinte —,
travessia desviando de **recifes** (casco −12) e recolhendo
**barris** de provisões, tempestades e piratas nas viagens
seguintes, meta de **100.000 libras em 20 viagens** e três
riscos (tecla **A** no título gira 1–3). Sem fortuna, sem
casco ou no fim das viagens, a partida termina com o
veredito e o recorde.

## Controles

Quem começa escolhe o controle — não misture no meio do jogo:

- **Teclado**: **M** (ou espaço/ENTER) começa e seleciona;
  **A/Z** movem o cursor e o navio na travessia, **M**
  segurado acelera, **T** volta.
- **Joystick 1**: o **fogo** começa e seleciona/acelera;
  **cima/baixo** movem cursor e navio (baixo é o **Q** da
  matriz), **esquerda** volta.
- No título, **H** mostra a ajuda. **T** volta ao título
  durante a travessia.

## Versões e fitas

Três versões, cada uma em duas fitas (12 fitas WAV+CAS, com
`-Cz--fast`):

| Versão | Modo | Gaming/TLOAD | BASIC LOAD+RUN |
|---|---|---|---|
| Colorida | CG6 128×192 (`$80=$98`) | `trader-jack.wav/.cas` | `trader-jack-basic.wav/.cas` |
| Fiel mono | RG6 256×192 (`$80=$9E`) | `trader-jack-mono.wav/.cas` | `trader-jack-mono-basic.wav/.cas` |
| Blocos | SG6 64×48 (`$80=$60`) | `trader-jack-sg6.wav/.cas` | `trader-jack-sg6-basic.wav/.cas` |

Na SG6 o A/S é global na porta `$80` (sem mistura de texto
com blocos), o placar vai em letras de bloco e o **EMU1000
não renderiza SG6** — use o MAME4droid ou hardware real para
essa versão.

Carregar: monte o WAV, rebobine, digite `TLOAD` (fitas
gaming) e aperte Play; ou, nas fitas `-basic`, `LOAD`, Play
e depois `RUN`.

## Construção e teste

`./build.sh` recompila os seis builds com z88dk `+mc1000`
(modo de jogo, IRQ própria sem encadear a da ROM, matriz de
teclado via AY com reg7 reescrito a cada varredura, desenho
incremental) e confere **BSS < $4000** (limite de 16 KB) nos
seis. `tests/smoke_z80.py <binário>` roda o mesmo roteiro em
emulador Z80 genérico nas três versões (compra copra no
Taiti, zarpa para Samoa desviando com A/Z, vende com lucro
e navega até o fim pelo teclado; e compra/zarpa pelo
joystick, sem pokes) e gera os previews PNG. Precisa dos
módulos Python `z80` e `pillow` (venv em
`~/workspace/zacman-smoke-venv`).

O que **não** foi provado: carga de fita, cores exatas,
ritmo e leitura de teclado/joystick no aparelho — isso fica
para o teste no MAME4droid ou em hardware real.

Preparado por Marcelo Coelho Silva.

# Zitz — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Sequência 336 da frente ZX 81 - MC 1000. Você é a esponja:
ande pelo rosto do rapaz espinhento e limpe as espinhas que
nascem sem parar, antes que amadureçam e estourem.

## Origem e troca declarada

O cogitado reservado da sequência era **“The Wolf and the
Sheep”** (fábula de Esopo). Não foi localizada edição
ZX81/TS1000 confirmada desse título — só a fábula. Pela regra
de troca da frente, ele foi substituído por um clássico ZX81
confirmado ainda não convertido:

- **Zitz**, type-in para **ZX81 16K** da ***Sinclair
  Programs***, **abril de 1985**, **p. 27** (índice de
  type-ins e corpo da edição conferidos; a listagem credita
  Jason Kennedy e um Steve cujo sobrenome não é legível com
  segurança no texto digitalizado);
- o corpo da edição confere a mecânica: você é a esponja e
  deve limpar as espinhas do rosto do rapaz espinhento em
  tempo limitado, movendo-se com as teclas de cursor; cada
  espinha limpa vale 10 pontos, novas espinhas surgem e o
  recorde fica guardado com o nome do jogador.

Anti-duplicado: slug `zitz`, título e fonte (revista + edição
+ página) foram conferidos no catálogo, em `repo/` e em todas
as pastas `sequencia-*/`, incluindo variantes de grafia com e
sem hífen — livres. A pasta reservada `cogitado-wolf-sheep/`
foi renomeada para `zitz/` só após confirmar que o destino
não existia.

Nenhuma ROM, código, arte ou listagem foi copiada: a mecânica
foi recriada a partir da descrição pública, com as adaptações
declaradas abaixo.

## Como jogar

- No título: **A** alterna o nível (fácil/normal/difícil),
  **B** alterna a cota (12 ou 20 espinhas), **H** abre a ajuda
  e **ENTER** começa no teclado. Começar pelo joystick 1
  também é possível — quem começa escolhe o controle, sem
  misturar.
- **O/P** e **A/Z** movem a **esponja** pelo rosto (no
  joystick 1, as direções fazem o mesmo). Passar sobre uma
  espinha limpa: **10 pontos**, como no original.
- Novas espinhas nascem sem parar (até 6/8/10 ativas conforme
  o nível). Espinha esquecida **amadurece** (fica maior e
  vale **20**) e, se continuar esquecida, **estoura** e custa
  uma vida: no fácil, amadurece em 20 s e estoura em 40 s; no
  normal, 15 s e 30 s; no difícil, 10 s e 20 s.
- **M** (ou fogo) **espreme a esponja**: limpa as espinhas ao
  redor dela, com recarga de alguns segundos.
- **Cota:** 12 espinhas (padrão) ou 20. São 3 vidas; na
  metade da cota ganha-se uma vida extra. Cumprir a cota dá
  bônus de 300 mais 100 por vida restante.
- **ESPAÇO** pausa: **ENTER** volta, **R** recomeça, **T**
  volta ao título. **Q** é inerte no teclado, pois é o “baixo”
  do joystick 1.
- O placar mostra pontos, limpas/cota e vidas; a linha de
  informação mostra quantas espinhas há no rosto e quantas
  já estão maduras (`ESPINHAS 5 M1`).

## Adaptações declaradas

- Do original vêm a esponja, o rosto espinhento, limpar
  passando por cima, os 10 pontos por espinha, as novas
  espinhas surgindo, o tempo limitado e o recorde.
- Espinha que amadurece valendo 20 e estoura custando vida,
  espremer a esponja com M/fogo, níveis, vidas, cota e bônus
  são acréscimos do padrão da frente.
- Controles do MC-1000 (O/P/A/Z, M ou joystick 1).
- Textos em português, sem acentos, como no padrão da frente.

## Versões e fitas

O mesmo fonte C (`src/zitz.c`) gera três versões, cada uma
com fita gaming/TLOAD e reserva BASIC (LOAD+RUN): 6 builds,
12 fitas WAV/CAS, com `.bin`/`.map` de cada build.

| Versão | Gaming/TLOAD | Reserva BASIC |
|---|---|---|
| CG6 colorida | `zitz.wav` / `zitz.cas` | `zitz-basic.wav` / `zitz-basic.cas` |
| RG6 fiel monocromática (preto sobre branco) | `zitz-mono.wav` / `zitz-mono.cas` | `zitz-mono-basic.wav` / `zitz-mono-basic.cas` |
| SG6 em blocos | `zitz-sg6.wav` / `zitz-sg6.cas` | `zitz-sg6-basic.wav` / `zitz-sg6-basic.cas` |

Na CG6, rosto amarelo sobre fundo azul, cabelo/boca/nariz e
espinhas vermelhos, olhos azuis e esponja verde. Na RG6,
desenho preto sobre fundo branco. Na SG6, os mesmos elementos
em blocos sobre fundo preto, com o placar também em blocos.

## Técnica

- z88dk `+mc1000` local do projeto Freeway, `-Cz--audio
  -Cz--fast`; modo de jogo (gaming mode) e IRQ própria.
- Matriz de teclado direta via AY-3-8910, com o registrador 7
  reescrito a cada varredura.
- Desenho incremental: só as células alteradas da cena 20×10
  são redesenhadas.
- `BSS_END < $4000` (16 KB) conferido no `build.sh`:

| Build | BSS_END |
|---|---|
| `zitz` | `$3594` |
| `zitz-basic` | `$3772` |
| `zitz-mono` | `$353D` |
| `zitz-mono-basic` | `$371B` |
| `zitz-sg6` | `$3512` |
| `zitz-sg6-basic` | `$36F0` |

## Previews e testes

- 6 previews conferidos visualmente: `preview.png`,
  `preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
  `preview-title-mono.png` e `preview-title-sg6.png`.
- Smoke `tests/smoke_z80.py`, sem pokes, com piloto que anda
  até a espinha mais perto e limpa, espreme a esponja, fecha
  a cota de 12 pelo teclado, deixa espinha amadurecer e
  estourar no difícil, além de pausa, cota 20, limpeza pelo
  joystick 1 e derrota por estouros:
  - CG6: **101/101**;
  - RG6: **102/102** (checagem extra preto sobre branco);
  - SG6: **100/100**.

## Ressalvas

- O smoke prova comportamento e desenho em simulação Z80; não
  prova carga de fita, som, teclado/joystick físicos nem
  temporização em hardware real.
- A SG6 é tela cheia em blocos: não mistura texto e blocos
  célula a célula, e o placar vai em blocos. O EMU1000 não
  renderiza SG6; para essa versão, use o MAME/MAME4droid ou
  hardware compatível.
- As fitas usam `-Cz--fast`; em hardware real pode ser
  necessário recompilar sem essa opção.
- Pasta completa com 40 itens.

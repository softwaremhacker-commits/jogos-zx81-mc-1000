# Eliminator (ZX81) para o MC-1000

Preparado por Marcelo Coelho Silva.

Conversao da frente ZX 81 - MC 1000, sequencia 330.

## Origem e troca declarada

O cogitado da sequencia era **The Bird, the Beast and the Bat**
(fabula de Esopo). Nas buscas nao foi localizada edicao
ZX81/TS1000 confirmada desse titulo: e a fabula, sem jogo
ZX81 correspondente. Pela regra de troca da frente, foi
convertido um type-in ZX81 confirmado ainda nao convertido:

- **Eliminator**, de Sheldon Maloff.
- **SYNC**, vol. 2, n. 6, **novembro/dezembro de 1982**,
  secao **Just for Fun**, paginas **19-22**, programa
  type-in para **ZX81**.
- Na descricao publica, a nave atravessa a tela e elimina
  as oito estrelas da constelacao passando por cima delas;
  no original, a tecla A desce, a tecla L sobe, sao dez
  travessias e o placar conta as estrelas eliminadas, com
  oito estrelas novas a cada travessia.

Uma primeira escolha de substituto nesta sequencia foi
abandonada na conferencia final por ja existir convertida
com outro titulo; o Eliminator foi conferido livre no
catalogo, em `repo/` e em todas as pastas `sequencia-*/`
(titulo, slug com e sem hifen, fonte revista+edicao+paginas
e variante de mecanica) antes de renomear a pasta reservada
`cogitado-bird-beast-bat/`.

Nenhuma ROM, codigo, arte ou listagem do original foi
copiada. A mecanica foi recriada a partir do titulo e da
descricao publica, com as adaptacoes declaradas abaixo.

## Como jogar

A nave amarela avanca sozinha para a direita, rumo ao
portao verde. Passe por cima das **oito estrelas** de cada
travessia para elimina-las. Os **meteoros** vermelhos
custam uma vida se a nave encostar neles, e a travessia
recomeca.

- **A/Z** sobe/desce, **M** turbo avanca uma coluna na
  hora. Quem comeca escolhe o controle, sem misturar:
  **ENTER** (ou M) comeca no teclado; uma direcao/fogo do
  **joystick 1** comeca no joystick. No teclado a tecla Q
  e inerte, porque e o "baixo" do joystick 1.
- Na tela de titulo: **A** muda o nivel (facil, normal,
  dificil: nave mais rapida e 1, 2 ou 3 meteoros), **B**
  muda a cota (6 ou 10 travessias) e **H** mostra a ajuda.
- **ESPACO** pausa; na pausa, **ENTER** volta, **R**
  recomeca e **T** volta ao titulo.
- Sao 3 vidas. Na metade da cota voce ganha uma vida
  extra. Estrela eliminada vale 50 pontos, travessia vale
  100 e eliminar as oito vale 200 a mais ("ceu limpo").
  Cumprir a cota da bonus de 300 pontos mais 100 por vida
  restante.

Adaptacoes declaradas em relacao a descricao publica:
grade de 20x10, nave avancando sozinha em colunas, A/Z
sobe/desce no padrao da frente (no original A descia e L
subia), turbo M, meteoros que custam vida, pontos, vidas,
niveis e cota de 6 ou 10 travessias (o original tinha dez
travessias fixas).

## Versoes e fitas

Tres versoes graficas do mesmo fonte C, cada uma com build
principal em modo de jogo (gaming/TLOAD) e build reserva
BASIC (LOAD+RUN): 6 builds e 12 fitas WAV/CAS.

| Versao | Principal (TLOAD) | Reserva (BASIC) |
| --- | --- | --- |
| CG6 colorida | `eliminator.wav` / `.cas` | `eliminator-basic.wav` / `.cas` |
| RG6 fiel preto sobre branco | `eliminator-mono.wav` / `.cas` | `eliminator-mono-basic.wav` / `.cas` |
| SG6 em blocos | `eliminator-sg6.wav` / `.cas` | `eliminator-sg6-basic.wav` / `.cas` |

Na SG6 a tela e toda em blocos, inclusive o placar, sem
mistura de texto e blocos celula a celula. Como nas demais
conversoes da frente, o comportamento no MAME4droid segue
o do emulador usado nos testes; ressalvas de hardware real
nao foram verificadas nesta conversao.

## Build e testes

- `./build.sh` compila os 6 builds com o z88dk `+mc1000`
  local, `-subtype=gaming` no principal, `-DMONO` na RG6,
  `-DSG6` na SG6, `-Cz--audio -Cz--fast` nas fitas, e
  confere BSS_END < $4000 nos seis builds.
- BSS_END: CG6 $3294, CG6 reserva $3472, RG6 $3225,
  RG6 reserva $3403, SG6 $2F8C, SG6 reserva $316A
  (conferir a saida do `build.sh` apos qualquer mudanca).
- Smoke sem pokes em `tests/smoke_z80.py`, verde nas tres
  versoes (CG6 95/95, RG6 96/96 com a checagem extra de
  preto sobre branco, SG6 95/95): titulo, ajuda, nivel,
  cota, inicio por teclado e por joystick, Q inerte,
  turbo, estrelas, meteoros por nivel, seis travessias,
  metade com vida extra, cota cumprida e bonus, meteoro
  custando vida, pausa/retorno/reinicio/titulo, cota 10,
  nivel dificil, travessia por joystick e derrota.
- Previews: `preview.png`, `preview-mono.png`,
  `preview-sg6.png` e os tres `preview-title*.png`,
  gerados pelo smoke a partir dos builds e conferidos
  visualmente.

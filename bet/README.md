# Bet — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Conversão local da frente ZX 81 - MC 1000, fila A, sequência 605.

## Origem e troca declarada

O cogitado reservado era "Englewoodmen Apprentice Rat", mas não há
edição ZX81/TS1000 confirmada desse título. Com troca declarada,
entra um type-in ZX81 confirmado ainda não convertido:

- **Jogo:** Bet
- **Autor:** Jo Garner
- **Fonte:** *Computer and Video Games* nº 8, junho de 1982,
  pp. 54–56, seção *Sinclair Selection*
- **Máquina:** ZX81 16K (corpo da edição conferido, não só o
  sumário; o outro jogo da seção, War of the Worlds, 1K, já foi
  convertido, e os demais listados da edição são de outras
  máquinas — PET, Atom, Atari, TI-99/4A, Sharp)

Anti-duplicado conferido por título, slug (`bet`), variantes
com e sem hífen e fonte+edição+página nos catálogos das três
faixas, no repositório local e nas pastas `sequencia-*/`.
Títulos vizinhos já convertidos (Horse Race, Horse Racing,
Pigeon Race, The Gambler) são jogos distintos. As pastas das
sequências 605 e 606 foram reconferidas antes do fechamento,
sem colisão de slug.

A mecânica foi recriada a partir da descrição pública do corpo
da edição: banca de 50 libras, aposta num cavalo de 1 a 5,
corrida em que um cavalo sorteado avança a cada passo;
vencendo, a aposta é multiplicada pelo número do cavalo e
somada à banca; perdendo, a aposta é subtraída. Depois dá para
apostar de novo ou guardar o dinheiro. Nenhum código, texto ou
arte originais foram copiados.

## Como jogar

Escolha o cavalo (raias de cima para baixo, 1 a 5; o seu é o
amarelo na CG6) e o valor da aposta, e dê a largada. Na
corrida, um cavalo sorteado avança 1 passo de cada vez até
alguém completar os 14 passos e cruzar a chegada.

- **Venceu o seu cavalo:** a banca ganha aposta × número do
  cavalo (cavalo 5 paga 5 vezes a aposta, cavalo 1 paga 1 vez).
- **Perdeu:** a banca perde o valor apostado.
- **Torcida:** durante a corrida, M/fogo adianta o seu cavalo
  1 passo, com torcidas limitadas por corrida.

Banca zerada é falência: custa uma vida e a banca é reposta em
50 libras. Três falências encerram o jogo.

### Controles

Quem começa escolhe o controle, sem misturar:

- **Teclado:** ENTER/M/espaço começa; A/Z escolhe o cavalo,
  O/P muda o valor da aposta (5/10/20/50/100, limitado à
  banca), M dá a largada e torce. Q é inerte no teclado (é o
  "baixo" do joystick 1).
- **Joystick 1:** qualquer direção/fogo começa; cima/baixo
  escolhe o cavalo, esquerda/direita muda o valor, fogo dá a
  largada e torce.

### Título, pausa, cota e bônus

- **A** nível: FÁCIL/NORMAL/DIFÍCIL — velocidade da corrida e
  torcidas por corrida (5/4/3).
- **B** cota: **250 ou 400 libras** de banca.
- **H** ajuda.
- **ESPAÇO** pausa: ENTER volta, R recomeça, T volta ao título.
- 3 vidas; **vida extra ao atingir metade da cota**.
- Cumprir a cota dá **bônus de 300 + 100 por vida restante**.

Textos em pt-BR sem acentos. Crédito apenas
"Preparado por Marcelo Coelho Silva."

## Adaptações declaradas

- Os valores de aposta viraram degraus fixos
  (5/10/20/50/100 libras), limitados à banca.
- A torcida que adianta o cavalo 1 passo é acréscimo de
  jogabilidade; no original a corrida é só sorte.
- Cota de 250/400 libras, níveis com velocidade e torcidas,
  falência custando vida com banca reposta, vida extra na
  metade e bônus seguem o padrão da frente de conversões.
- A corrida tem 14 passos até a chegada.

## Variantes e fitas

Mesmo fonte C (`src/bet.c`) em três variantes, cada uma com
fita principal gaming/TLOAD (`-subtype=gaming`) e reserva
BASIC (`LOAD`+`RUN`): 6 builds, 12 fitas WAV/CAS.

| Build | Fitas |
|---|---|
| `bet` (CG6 colorida, gaming) | `.wav` / `.cas` |
| `bet-basic` (CG6, BASIC) | `.wav` / `.cas` |
| `bet-mono` (RG6 preto sobre branco, gaming) | `.wav` / `.cas` |
| `bet-mono-basic` (RG6, BASIC) | `.wav` / `.cas` |
| `bet-sg6` (SG6 em blocos, gaming) | `.wav` / `.cas` |
| `bet-sg6-basic` (SG6, BASIC) | `.wav` / `.cas` |

Cada build tem ainda o executável sem extensão, o `.bin` e o
`.map`. Fitas geradas com `-Cz--audio -Cz--fast`; o `--fast`
acelera a carga, confira no seu equipamento se ele aceita.

`BSS_END` conferido no `build.sh` (todos < $4000, cabe em 16 KB):

| Build | BSS_END |
|---|---|
| bet | $2FD6 |
| bet-basic | $31B4 |
| bet-mono | $2FA1 |
| bet-mono-basic | $317F |
| bet-sg6 | $304B |
| bet-sg6-basic | $3229 |

## Técnica

- CG6 colorida; RG6 fiel preto sobre branco (`-DMONO`); SG6
  tela cheia em blocos (`-DSG6`), placar também em blocos, sem
  misturar texto e blocos célula a célula.
- Modo de jogo (gaming mode) com IRQ própria; reserva BASIC.
- Matriz de teclado direta via AY-3-8910, registrador 7
  reescrito a cada varredura.
- Desenho incremental (só células que mudam).

## Previews e smoke

Seis previews conferidos visualmente: `preview.png`,
`preview-mono.png`, `preview-sg6.png`, `preview-title.png`,
`preview-title-mono.png`, `preview-title-sg6.png`.

Smoke sem pokes em `tests/smoke_z80.py`, verde nas três
versões: CG6 79/79, RG6 80/80 (checagem extra de preto sobre
branco), SG6 79/79. Cobre título, ajuda, nível A, cota B,
início por teclado e por joystick, Q inerte, escolha de
cavalo e valor, corridas com torcida até a cota, vida extra
na metade, bônus, pausa ENTER/R/T e derrota por três
falências.

Ressalvas: testes em emulador (z80 + Pillow); sem teste em
hardware real nem no MAME4droid nesta entrega. Na SG6 os
textos em blocos são apertados por natureza do modo.

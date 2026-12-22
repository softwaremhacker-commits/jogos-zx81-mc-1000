# Demon's Domain — ZX81 → CCE MC-1000

Preparado por Marcelo Coelho Silva.

Conversão local da frente ZX 81 - MC 1000, fila A, sequência 604.

## Origem e troca declarada

O cogitado reservado era "Greeleymen Apprentice Rat", mas não há
edição ZX81/TS1000 confirmada desse título. Com troca declarada,
entra um type-in ZX81 confirmado ainda não convertido:

- **Jogo:** Demon's Domain
- **Autor:** Joseph Nicholson
- **Fonte:** *Your Computer*, agosto de 1982, pp. 36–38
- **Máquina:** ZX81 16K (corpo da edição conferido, não só o sumário)

Anti-duplicado conferido por título, slug (`demons-domain`),
variantes e fonte+edição+página nos catálogos das três faixas,
no repositório local e nas pastas `sequencia-*/`. Buscas por
"demon" só acharam títulos distintos (ex.: Knights & Demons,
Demon Driver). As pastas das sequências 603 e 604 foram
reconferidas antes do fechamento, sem colisão de slug.

A mecânica foi recriada a partir da descrição pública do corpo
da edição: jornada por um domínio subterrâneo demoníaco, sem
volta depois do primeiro passo, com provas impostas pelos
habitantes — granizo de farpas, esmagador, gorila, fogos do
inferno e o leão faminto atrás de uma das portas — e o abismo
aguardando quem falha. Nenhum código, texto ou arte originais
foram copiados.

## Como jogar

Cruze cada câmara (grade 20×10, paredes com vãos) e entre no
portal à direita antes de o tempo acabar. A prova muda a cada
câmara, em ciclo:

1. **Farpas** — granizo de farpas cai sem parar.
2. **Esmagador** — a parede avança da esquerda; não fique para trás.
3. **Gorila** — persegue o herói passo a passo.
4. **Fogos** — chamas do inferno piscam em posições novas.
5. **Leão** — três portas à direita; a faísca dourada marca a
   porta segura. Porta errada é o leão.

Faíscas douradas valem 25 pontos. Câmara vencida vale
100 + 2 por segundo restante. Tocar num perigo, errar a porta
ou deixar o tempo acabar custa uma vida e repete a câmara.

### Controles

Quem começa escolhe o controle, sem misturar:

- **Teclado:** ENTER/M/espaço começa; O/P esquerda/direita,
  A/Z cima/baixo, M grita. Q é inerte no teclado (é o "baixo"
  do joystick 1).
- **Joystick 1:** qualquer direção/fogo começa; direções movem,
  fogo grita.

O **grito** congela os perigos por 4 segundos; são 3 gritos
por câmara. Perigo congelado continua mortal ao toque — desvie.

### Título, pausa, cota e bônus

- **A** nível: FÁCIL/NORMAL/DIFÍCIL — tempo por câmara
  75/60/45 s e perigos mais rápidos.
- **B** cota: **6 ou 10 câmaras**.
- **H** ajuda.
- **ESPAÇO** pausa: ENTER volta, R recomeça, T volta ao título.
- 3 vidas; **vida extra ao atingir metade da cota**.
- Cumprir a cota dá **bônus de 300 + 100 por vida restante**.

Textos em pt-BR sem acentos. Crédito apenas
"Preparado por Marcelo Coelho Silva."

## Adaptações declaradas

- As provas de texto do original (nome do gorila, matemático,
  apostador, duelo, memória) viraram câmaras de ação em grade;
  ficaram as provas espaciais: farpas, esmagador, gorila,
  fogos e portas do leão.
- O grito que congela perigos e as faíscas douradas são
  acréscimos de jogabilidade; a faísca junto à porta segura
  substitui o chute puro das três portas.
- Cota 6/10 câmaras, níveis com tempo, vida extra na metade e
  bônus seguem o padrão da frente de conversões.

## Variantes e fitas

Mesmo fonte C (`src/demons-domain.c`) em três variantes, cada
uma com fita principal gaming/TLOAD (`-subtype=gaming`) e
reserva BASIC (`LOAD`+`RUN`): 6 builds, 12 fitas WAV/CAS.

| Build | Fitas |
|---|---|
| `demons-domain` (CG6 colorida, gaming) | `.wav` / `.cas` |
| `demons-domain-basic` (CG6, BASIC) | `.wav` / `.cas` |
| `demons-domain-mono` (RG6 preto sobre branco, gaming) | `.wav` / `.cas` |
| `demons-domain-mono-basic` (RG6, BASIC) | `.wav` / `.cas` |
| `demons-domain-sg6` (SG6 em blocos, gaming) | `.wav` / `.cas` |
| `demons-domain-sg6-basic` (SG6, BASIC) | `.wav` / `.cas` |

Cada build tem ainda o executável sem extensão, o `.bin` e o
`.map`. Fitas geradas com `-Cz--audio -Cz--fast`; o `--fast`
acelera a carga, confira no seu equipamento se ele aceita.

`BSS_END` conferido no `build.sh` (todos < $4000, cabe em 16 KB):

| Build | BSS_END |
|---|---|
| demons-domain | $352B |
| demons-domain-basic | $3709 |
| demons-domain-mono | $34C8 |
| demons-domain-mono-basic | $36A6 |
| demons-domain-sg6 | $3450 |
| demons-domain-sg6-basic | $362E |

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
versões: CG6 80/80, RG6 81/81 (checagem extra de preto sobre
branco), SG6 80/80. Cobre título, ajuda, nível A, cota B,
início por teclado e por joystick, Q inerte, as seis câmaras
até a cota (incluindo a do leão), vida extra na metade, bônus,
pausa ENTER/R/T e derrota por perda das vidas.

Ressalvas: testes em emulador (z80 + Pillow); sem teste em
hardware real nem no MAME4droid nesta entrega. Na SG6 os
textos em blocos são apertados por natureza do modo.

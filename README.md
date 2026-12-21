# Jogos ZX81 - MC 1000

Os clássicos do Sinclair ZX81, refeitos para o CCE MC-1000. Cada jogo foi
recriado do zero a partir das descrições públicas do original — as regras,
o ritmo e o espírito são os do clássico, mas o código é novo, escrito para
rodar no modo de jogo do MC-1000 e caber nos 16 KB da máquina de fábrica
(as poucas exceções estão declaradas no catálogo).

O trabalho anda em sequências de quatro jogos. Até aqui são as sequências
01 a 305: 1.220 conversões (1.218 títulos únicos; Pyramid e Sword of Peace foram reconvertidos). Onde o título procurado não tem edição
confirmada para o ZX81, entra no lugar um clássico confirmado da máquina,
e a troca fica declarada no catálogo e no README do jogo.

## Como cada jogo é entregue

Quando a cor acrescenta alguma coisa, o jogo vem em mais de uma versão de
vídeo: a fiel monocromática em RG6 (256×192), a colorida em CG6
(128×192, quatro cores) e, quando o desenho pede, a de blocos em SG6.
No MC-1000 de fábrica o semigráfico ocupa a tela inteira e não se mistura
com texto, então placar e mensagens vão em letras de bloco ou no HUD das
versões gráficas.

Cada versão tem fita principal de modo de jogo, para carregar com `TLOAD`,
e fita reserva em BASIC, com `LOAD` e `RUN`, além dos arquivos `.cas` e
das imagens de prévia. As fontes completas de todos os jogos estão nas
pastas deste repositório, uma por jogo, com controles e limites no README
de cada uma. Os pacotes prontos para baixar estão nas Releases: as
sequências 01 a 17 nas v1.0 e v1.1, e um pacote ZIP por sequência, da 18
à 305, na v2.0.

O [catálogo](CATALOGO-ZX81.md) conta a história de cada conversão —
origem do título, trocas declaradas, versões e testes. Abaixo, o índice
completo das sequências.

Preparado por Marcelo Coelho Silva.

## Índice das sequências

### Sequências 01–10

- **01** — 3D Monster Maze · Mazogs · Krazy Kong · Galaxians
- **02** — 3D Defender · Space Raiders · QS Scramble · Centipede
- **03** — Frogger · Fungaloids · QS Asteroids · Catacombs
- **04** — Flight Simulation · Football Manager · Dictator · 1K ZX Chess
- **05** — Black Crystal · Adventure A: Planet of Death · Aventuras na Selva · Cavernas de Marte
- **06** — Adventure B: Inca Curse · Adventure C: Ship of Doom · Adventure D: Espionage Island · Monster Muncher
- **07** — Sorcerer's Castle · 3D Combat Zone · City Patrol · Damper
- **08** — QS Defenda · Thro' the Wall · Gulpman (Gulp II no ZX81) · Trader
- **09** — Croaka-Crawla · Asteroids (Silversoft) · Sea War · Alien Dropout
- **10** — Nightmare Park · Star Trek · Kongs Revenge (substituto do não confirmado ZX81 Kong) · Forty Niner

### Sequências 11–20

- **11** — QS Invaders (substituto do não confirmado The Invaders) · Backgammon · Perilous Swamp · Rocket Man
- **12** — Sorcerer's Island · Starfighter · Bomber (substituto do não confirmado Zucchini) · Merchant of Venus
- **13** — Pyramid · Artist · Super Invasion · Night Gunner (substituto do não confirmado Cosmic Dogfight)
- **14** — Fighter Pilot · Space Shuttle · Golf · Yahtzee
- **15** — Pimania · Breakout (The Hobbit não existiu no ZX81) · Super Chess · Draughts
- **16** — Reversi · Othello · Snooker · Bar Billiards (Pool não se confirmou no ZX81)
- **17** — Darts · Tenpin Bowling · Crazy Balloon · Pinball
- **18** — Volcanic Dungeon · Wumpus Adventure (Wrath of Magra não é ZX81, só Spectrum 48K) · Androids · Chess (Psion)
- **19** — Slippery Sid · Hangman (Zombies não se confirmou) · Lunar Lander · Pontoon
- **20** — Mastermind · Test Match · Derby Day · Millionaire

### Sequências 21–30

- **21** — Poker · Roulette · Fruit Machine · Bingo
- **22** — Dominoes · Cribbage · Rummy · Solitaire
- **23** — Ludo · Snakes and Ladders · Connect Four · Hearts
- **24** — Missile Command · Berzerk · Maze Death Race (Dig Dug não é ZX81) · Q*Bert
- **25** — Joust · Tempest · Galaxy Jailbreak (Battlezone não é ZX81) · Phoenix
- **26** — Invasion Force (Moon Cresta não é ZX81) · Black Star (Gorf não é ZX81) · Carnival · Space Panic
- **27** — Lunar Rescue (Pooyan não é ZX81) · Byte-Man (Mr. Do! não é ZX81) · Puckman (Lady Bug não é ZX81) · The Oracle's Cave (Pengo não é ZX81)
- **28** — Super Glooper (3D Tunnel não é ZX81, só Spectrum) · The Valley · Cosmic Guerilla (Corridors of Genon não é ZX81, só Spectrum 48K) · Grand Prix
- **29** — ZXagon (Knot in 3D não é ZX81, só Spectrum 48K) · Bat Cage (Transylvanian Tower não é ZX81, só Spectrum 48K) · Ground Attack · Meteor Storm
- **30** — Ocean Trader (The Chess Player não é ZX81, só Spectrum 48K) · Sabotage (Earth Defence não é ZX81) · Galactic Trooper (Galactic Warriors não é ZX81, só Spectrum 16K) · Z-Xtricator (Quest Adventure não é ZX81, só Spectrum 48K)

### Sequências 31–40

- **31** — Escape From Manhattan (Escape não é ZX81, só Spectrum) · Super Space Mission (Ship of the Line não é ZX81, só Spectrum) · Dungeons of Doom · Namtir Raiders (Super Spy não é ZX81, só Spectrum)
- **32** — Bubble Bugs (W*H*B não é ZX81, só Spectrum 48K) · Ant Attack (Antiquity Jones não é ZX81, só Spectrum) · Invincible Island · Space Intruders (3D Space Wars não é ZX81, só Spectrum)
- **33** — Bouncing Bert (Farmer Jack não é ZX81, só Spectrum) · Knights & Demons · Greedy Gulch (The Temple of Vran não é ZX81, só Spectrum 48K) · Castle Adventure
- **34** — Pharaoh's Tomb · Gobbleman (The Wizard's Warriors não é ZX81, só Spectrum 48K) · Hopper · Robots (Robot não é ZX81, só Spectrum)
- **35** — Magic Mountain · Bank Robber (Escape from Colditz sem edição ZX81 confirmada) · Munchees (The Sorcerer sem edição ZX81) · Time Bandits
- **36** — I Ching · Alien (The Alien sem edição ZX81 confirmada) · Galactic Patrol (Star Trek da Romik sem edição ZX81) · Battleships (Time Gate é ZX Spectrum 48K)
- **37** — Planetoids · Kingdom · Air Traffic Control · Sudoku
- **38** — Snake · Minesweeper · Lights Out · Tetris (2048 sem edição ZX81)
- **39** — Sokoban · Boulder Logic (Boulder Dash sem edição ZX81) · Rebound (Arkanoid é ZX Spectrum 48K) · JetPac'81 (Columns sem edição ZX81)
- **40** — Lode Runner · Qix · Crazy Kong (Donkey Kong sem edição ZX81 oficial) · Pac-Man

### Sequências 41–50

- **41** — Deflexx (Galaga sem edição ZX81) · Night Driver (BurgerTime sem edição ZX81) · The Damsel and the Beast (Popeye é ZX Spectrum 48K) · Galaxy Warrior (Moon Patrol sem edição ZX81)
- **42** — Galactic Gunner (Time Pilot sem edição ZX81) · Monster Mine (Gyruss sem edição ZX81) · Mothership (Xevious sem edição ZX81) · Subspace Striker (1942 sem edição ZX81)
- **43** — ZOR · Bigflap Attack (Sinistar sem edição ZX81) · Star Wars · Tron
- **44** — Starquest (Dig Dug sem edição ZX81) · Tennis (Ms. Pac-Man é ZX Spectrum 48K) · Millipede · Gunfight (Stargate sem edição ZX81)
- **45** — Manic Miner (Asteroids Deluxe sem edição ZX81) · Alphaprobe (Battlezone sem edição ZX81) · 3D 3D! (Black Widow sem edição ZX81) · Galactic Abductor (Gravitar sem edição ZX81)
- **46** — Snakebite (Chuckie Egg sem edição ZX81) · Avenger (Lunar Jetman é ZX Spectrum 48K) · Pioneer Trail (Atic Atac é ZX Spectrum 48K) · Traffic (Bruce Lee sem edição ZX81)
- **47** — Marine Rescue (Sabre Wulf sem edição ZX81) · Camelot (Knight Lore sem edição ZX81) · Sword of Peace (Jet Set Willy sem edição ZX81) · 3D Grand Prix (Underwurlde sem edição ZX81)
- **48** — City of Xon (Zaxxon sem edição ZX81 clássica) · Star Defence (Congo Bongo sem edição ZX81) · Dallas (Tapper sem edição ZX81; substituto refeito após duplicata de Pharaoh's Tomb ser descartada) · Micro Mouse Goes De-bugging (Spy Hunter sem edição ZX81)
- **49** — Dodgems (Beach Head sem edição ZX81) · Autochef (Raid over Moscow sem edição ZX81) · Ghostbusters · Alien Intruder (Impossible Mission sem edição ZX81)
- **50** — Oregon Trail (Summer Games sem edição ZX81) · Slalom (Winter Games sem edição ZX81) · Castle Colditz (World Games sem edição ZX81) · Man-Eating Budgies (California Games sem edição ZX81)

### Sequências 51–60

- **51** — Airline (Daley Thompson's Decathlon sem edição ZX81) · Olympiade (Track & Field sem edição ZX81) · Astral Convoy (Hyper Sports sem edição ZX81) · Samurai Warrior (Combat School sem edição ZX81)
- **52** — Tyrant of Athens (Match Day sem edição ZX81) · Battle of Britain (Emlyn Hughes International Soccer sem edição ZX81) · Pilot (Sensible Soccer sem edição ZX81) · Soccer (Kick Off sem edição ZX81)
- **53** — Booster (International Karate sem edição ZX81) · Treasure Quest (The Way of the Exploding Fist sem edição ZX81) · Gloops (Barbarian sem edição ZX81) · Roman Empire (IK+ sem edição ZX81)
- **54** — Admiral Graf Spee (Renegade e Green Beret sem edição ZX81; substituto refeito após duplicata de Meteor Storm ser descartada) · Zombies (Target Renegade sem edição ZX81) · 3D Tic-Tac-Toe (Double Dragon sem edição ZX81) · Bears in the Wood (Final Fight sem edição ZX81)
- **55** — Raider (Rampage sem edição ZX81) · Fortress of Zorlac (Shinobi sem edição ZX81) · Pac Rabbit (Golden Axe sem edição ZX81) · Krakit (Strider sem edição ZX81)
- **56** — The Gauntlet (Teenage Mutant Hero Turtles sem edição ZX81) · Brick-Stop (Robocop sem edição ZX81) · Dragon Maze (Batman sem edição ZX81) · Zuckman (Chase H.Q. sem edição ZX81)
- **57** — 3D Formule 1 (Out Run sem edição ZX81) · Galaxy Invaders (After Burner sem edição ZX81) · Wolfpack (Operation Wolf sem edição ZX81) · Nifty Lifty (Wonder Boy sem edição ZX81)
- **58** — Fastlife (Super Mario Bros sem edição ZX81) · Protector (Sonic the Hedgehog sem edição ZX81) · Demolition (Lemmings sem edição ZX81) · Farmer (Prince of Persia sem edição ZX81)
- **59** — Adventure One (SimCity sem edição ZX81) · Civilization · Maze Guzzler (Doom sem edição ZX81) · Wolfenstein 3D
- **60** — Rock Crush (Street Fighter II sem edição ZX81) · Alien Attack (Mortal Kombat sem edição ZX81) · Mission of the Deep (X-COM sem edição ZX81) · Fun Park (Theme Park sem edição ZX81)

### Sequências 61–70

- **61** — The Siege of Fort Apache (Warcraft sem edição ZX81) · Conflict (Command & Conquer sem edição ZX81) · Scramble (Diablo sem edição ZX81) · Gladiators (Half-Life sem edição ZX81)
- **62** — Hopper (Age of Empires sem edição ZX81) · Encounter (StarCraft sem edição ZX81) · Mazeman (Unreal sem edição ZX81) · Gulp! (Quake sem edição ZX81)
- **63** — Pengy (Baldur's Gate sem edição ZX81) · Substrike (Fallout sem edição ZX81) · Daytona (Gran Turismo sem edição ZX81) · Minefield (Metal Gear Solid sem edição ZX81)
- **64** — Hieroglyphics (Final Fantasy VII sem edição ZX81) · 3D Skeleton Maze (Resident Evil sem edição ZX81) · Serpent's Tomb (Tomb Raider sem edição ZX81) · Adventure Quest (Zelda: Ocarina of Time sem edição ZX81)
- **65** — Concentration (Super Mario 64 sem edição ZX81) · Red Alert (GoldenEye 007 sem edição ZX81) · Panic HR (Pokémon Red sem edição ZX81) · Movie Mogul (Chrono Trigger sem edição ZX81)
- **66** — Colossal Adventure (The Sims sem edição ZX81) · Rubik Cube (Halo: Combat Evolved sem edição ZX81) · Tower of Brahma (Grand Theft Auto III sem edição ZX81) · Orbit (World of Warcraft sem edição ZX81)
- **67** — Great Britain Ltd (Minecraft sem edição ZX81) · Stock Market (Fortnite sem edição ZX81) · Awari (The Witcher 3 sem edição ZX81) · Meteors (Red Dead Redemption 2 sem edição ZX81)
- **68** — Privateer (Elden Ring sem edição ZX81) · The Nowotnik Puzzle (Cyberpunk 2077 sem edição ZX81) · Simon (God of War sem edição ZX81) · Monopoly (The Last of Us sem edição ZX81)
- **69** — Blitz (Portal 2 sem edição ZX81) · Space Rescue (Skyrim sem edição ZX81) · Sniper (Mass Effect 2 sem edição ZX81) · Climber (BioShock sem edição ZX81)
- **70** — Froggy (Dishonored sem edição ZX81) · Robbers of the Lost Tomb (Dark Souls sem edição ZX81) · Bowling (Bloodborne sem edição ZX81) · Warlord (Sekiro sem edição ZX81)

### Sequências 71–80

- **71** — Kasino Kraps (Persona 5 sem edição ZX81) · Double Breakout (NieR: Automata sem edição ZX81) · Nim (Yakuza 0 sem edição ZX81) · Sea Wolf (Dragon Quest XI sem edição ZX81)
- **72** — Kludo (Hades sem edição ZX81) · Life (Celeste sem edição ZX81) · Skittles (Hollow Knight sem edição ZX81) · Gold (Stardew Valley sem edição ZX81)
- **73** — Golden Apple (Undertale sem edição ZX81) · Black Holes (Cuphead sem edição ZX81) · The Tomb of Dracula (Dead Cells sem edição ZX81) · Zac-Man (Slay the Spire sem edição ZX81)
- **74** — Planet Raider (Terraria sem edição ZX81) · Ghost Hunt (RimWorld sem edição ZX81) · Midway Campaign (Factorio sem edição ZX81) · CroZXy Road (Kerbal Space Program sem edição ZX81)
- **75** — Walk the Plank (Cities: Skylines sem edição ZX81) · Baron (Crusader Kings III sem edição ZX81) · Racehorse Trainer (Europa Universalis IV sem edição ZX81) · Glooper (Sid Meier's Civilization VI sem edição ZX81)
- **76** — Murgatroyds Revenge (Animal Crossing: New Horizons sem edição ZX81) · Rigel (The Legend of Zelda: Breath of the Wild sem edição ZX81) · Muncher! (Super Smash Bros. Ultimate sem edição ZX81) · Train Race (Mario Kart 8 Deluxe sem edição ZX81)
- **77** — Escape from Shazzar (Hogwarts Legacy sem edição ZX81; vaga refeita após duplicata de Gobbleman descartada) · Trader Jack (Starfield sem edição ZX81; vaga refeita após duplicata de Sniper descartada) · Condition Red (Diablo IV sem edição ZX81) · Keys to Gondrun (Baldur's Gate 3 sem edição ZX81)
- **78** — Spider-Dan (Marvel's Spider-Man 2 sem edição ZX81) · The Knight's Quest (Alan Wake 2 sem edição ZX81) · Valkirie (Final Fantasy XVI sem edição ZX81) · UFO (Street Fighter 6 sem edição ZX81)
- **79** — War of the Worlds (Tekken 8 sem edição ZX81) · Galaxy Conflict (Like a Dragon: Infinite Wealth sem edição ZX81; vaga refeita após duplicata de War of the Worlds) · Polaris (Persona 3 Reload sem edição ZX81) · Klingons (Dragon's Dogma 2 sem edição ZX81; vaga refeita após duplicata de Mothership)
- **80** — Cyborg Wars (Helldivers 2 sem edição ZX81) · Treasure Island (Palworld sem edição ZX81) · Lost Island (Enshrouded sem edição ZX81) · Frogs (Granblue Fantasy: Relink sem edição ZX81)

### Sequências 81–90

- **81** — House of Gnomes (Final Fantasy VII Rebirth sem edição ZX81) · Master of the Rings (Rise of the Ronin sem edição ZX81) · Peloponnesian War (Stellar Blade sem edição ZX81) · Very Nasty Mountain (Unicorn Overlord sem edição ZX81)
- **82** — Princess of Kraal (Black Myth: Wukong sem edição ZX81) · Starship Trojan (Warhammer 40,000: Space Marine 2 sem edição ZX81) · Argolath (Astro Bot sem edição ZX81) · Le Château Hanté (Silent Hill 2 sem edição ZX81)
- **83** — 3D Warrior (Dragon Age: The Veilguard sem edição ZX81) · Adventure in Time (Indiana Jones and the Great Circle sem edição ZX81) · Star Warrior (S.T.A.L.K.E.R. 2 sem edição ZX81) · Trojan Dragon (Metaphor: ReFantazio sem edição ZX81)
- **84** — Cave Crusade · Scorpirus · Combat · Inheritance
- **85** — Death Trap · Broodslayer · Racetrack · Starbuster
- **86** — Road Race · Stormforce · Around Europe in Eighty Hours · Pyramid
- **87** — Maze of Death · Phoenix Adventure · Krypton Ordeal · Casca a Cobra
- **88** — Banquise · Fun Fair Adventure · Chevalier Arthur · Star Soccer
- **89** — Martian Knock Out · Kingdom of Nam · Contos de Grimm · Labyrinth
- **90** — Big Race · Gulp 2 · X-Men · Rally

### Sequências 91–100

- **91** — Aeroporto 83 · Cobra · Tai · Kampvogn
- **92** — Daylight Robbery · Arcade Action · Dan's Revenge · Flipper
- **93** — Football · Love and Death · Champions! · Gun Command
- **94** — Super Invaders · Vault of the Centaurs · Mind vs. Machine · Supermaze
- **95** — Hammurabi · Escape from Mars · Adventure · Bumper 7
- **96** — Quest · Planet Defender · 3D Highway Race · Noughts and Crosses
- **97** — Sword of Peace · Avalanche · Martian Cricket · Sitting Target
- **98** — The Wizard of Akyrz · Twenty-One · Crocky · Winged Avenger
- **99** — Labirinto Tridimensional · Ruine · Phantom Aliens · London Bridge
- **100** — Bridgehead · Space Invaders · Air Strike · Shogun

### Sequências 101–110

- **101** — Kamikaze · The Gambler · Torpedo · Columbia
- **102** — Tank Attack · MazezaM · ZX Galaxia · Moneygrabber
- **103** — Mines of Saturn · Run a Railroad · Monkey Kong · Laser Bases
- **104** — Crystal 5 · 4472 Flying Scotsman · Lynchmob · Haunted House
- **105** — Deflexx II · Mayday · Zedman · Hole in One
- **106** — Quack! · Squash · Super Wumpus · Cave War
- **107** — Blockade Runner · Breakout 3 · Lap Record · Baby Maths
- **108** — Virus · Impact! · Crash · Alien Rain
- **109** — Panique · Space Mission · Chopper Drop 3000 · Em Busca dos Tesouros
- **110** — Casse-Briques · One Little Ghost · Invaders · Superlabirinto

### Sequências 111–120

- **111** — Pendu · Sea Mines · RocPilot · Eliza
- **112** — Avoider · Bike Ride · Deathrider · Dog Race
- **113** — Menace · Chopper · Dot Grid · Horse Race
- **114** — Memory Game · Haydn · Kaleidoscope · Days Of Our Lives
- **115** — Blackjack · Slot Machine · Tower of Hanoi · Wordsearch
- **116** — Crossword · Anagram · Mancala · Serra Pelada
- **117** — Scrabble · Boggle · Tables Countdown · Checkers
- **118** — Word Mastermind · Educational Quiz · ZX Galaxians · Earthquake
- **119** — Volcano Dancing · Trek Adventure · The Crown · Death Worm
- **120** — Reaction · Alien Treasure · Treasure Chase · Sets

### Sequências 121–130

- **121** — Whist · Bridge · Gomoku · Craps
- **122** — Gin Rummy · 3 Card Brag · Hazard · Kalabrasz
- **123** — Napoleon at Austerlitz · ZX Chess II · Family Quiz · Jeopardy
- **124** — Penny Shoot · Baccarat · Mensch Ärgere Dich Nicht · Parcheesi
- **125** — Acey Deucey · Bar-Dice · The Royal Game of Ur · Shut the Box
- **126** — Dice Game · Another Dice Game · Barricade · Do Not Pass Go
- **127** — Mind That Meteor · Mouse Trap · Rectangles · Number Master
- **128** — Depth Charge · Timeblasters · Twister · Guess That Animal
- **129** — Leap Frog · Super Nine · Sleuth · Knight's Tour
- **130** — Bug Splat · Party Game · Keno · Tiddlywinks

### Sequências 131–140

- **131** — Sticks and Stones · Mugwumps · Marbles · Balloon Buster
- **132** — Hang Glider · Duck Duck Goose · The Puzzler · Hide and Seek
- **133** — Strategy Football · Catch Me If You Can · Paint-Maze · Pin the Tail
- **134** — Dodge-it · Mega Mind · 23 Bricks · Jaws
- **135** — Constellation · Docking the Spaceship · Base Ball Game · Basketball
- **136** — Chase · Ball and Bucket · Space Man Apollo · Ski Run
- **137** — Zap · Detective · Spelling · Etch-a-Sketch
- **138** — Fruit Collector · Archery · Wordsquare · Letter Chaser
- **139** — Bat-and-Ball · Duck Shoot · Camel · Centropoid
- **140** — Print Shop · Cat and Mouse · HR Invaders · Submarine

### Sequências 141–150

- **141** — Racer 2 · Chicken · Wagoner's Walk · Beethoven
- **142** — Humpty Dumpty · Brick Catcher · Toad in the Hole · Bouncing-Bombs
- **143** — Pharaoh's Revenge · Zoomer · Night Rally · Sea Raider
- **144** — Surge · Thunderbolt · Space Docker · Dropper
- **145** — Galactic Invasion · War Web · Galaxy Patrol · Ground to Air Missile
- **146** — Squeezer IV · Jet Fighter · Fastermind · Alley Driver
- **147** — Checkers Seven · Moles · Between the Stars · Avoid
- **148** — Hit It · Dragon's Gold · I Love the Sound of Breaking Glass · Wallpaper
- **149** — Pussy-Get · Poetry · Alphasort · Tile Crazy
- **150** — Battle · Codes · Mandala Checkers · Tenby

### Sequências 151–160

- **151** — Spectral Hangman · Music (?) · 2114 Bug · Typing Test
- **152** — Morse Trainer · Calculator Emulator · Combinations and Permutations · Graph Plotter
- **153** — Advertising Display · Chopper Checkers · Calendar · Flip
- **154** — Checkbook Balance · Histogram · Label Printer · Regular Polygons
- **155** — Maze Dash · Plotting Sine Curves · Cubic Equations · Graphics Toolkit
- **156** — Mad Martha · Boxing · Banana Game · Angling
- **157** — Alien Landing · Block Stop · Ski Slope · Balloon Burst
- **158** — Pro-Am Golf Putting · Alphabet Invaders · MiniPede · Barrage Balloons
- **159** — Supa Snail · Race Track · Sheep Roundup · Slug Slither
- **160** — Scales · Alien Shootout · Biroman · Bouncing Letters

### Sequências 161–170

- **161** — Badger · Killer Cornflake · Aqua-Attack · Egg Hunt
- **162** — Ravenous Reptile · Pearl Diver · Apple Jack · Rocket Attack
- **163** — Bullfight · 16K Evasion · Cake Bake · ZX Maze
- **164** — Happy Letters · Ape Hunt · City Lander · Duck Pond
- **165** — Cedric the Clown · Hook-Up · Dam Builder · Alien Egg Drop
- **166** — Tasty Toads · Gun-Sight · Star Shooter · Inca Gold
- **167** — Feed the Fish · Scrollvaders · Conveyor Belt · Zapman
- **168** — Aztec Tomb · Air-Sea Rescue · Cosmic Dustman · Coconuts
- **169** — Dodger · Star Swerver · 16 Pin Bowling · Parachute Drop
- **170** — Bomb Disposal · Stampede · Answer the Phone · Bug Baiter

### Sequências 171–180

- **171** — Caterpillar · Rear Gunner · Sheepdog · Alphabet Game
- **172** — Snuffles · Take Off · Kill the Chopper · Tarantula
- **173** — Obstacle Course · Periscope · Donkey Diamond · Piranha
- **174** — Picman · Octopus · Tardis Lander · Slithery Jim
- **175** — Fall Through · Atlantic Lander · Air-Sea Lander · Birdman
- **176** — Dracula's Castle · Caveman · Creepy Creatures · Beachcomber
- **177** — Blob Muncher · Milk Round · The Abandoned House · Fisher
- **178** — Plague · Dotty · Armida · Damsels in Distress
- **179** — Brake Now · Hot Pursuit · Cave Adventure · Castles
- **180** — Hold-Up · Jungle of Death · The Crossing · Caverns

### Sequências 181–190

- **181** — Air-Raid · Emergency · Chaser · Argon Lander
- **182** — Bat 'n' Ball · Attacked In Space · 3D Train Trax · Big Track
- **183** — Button · Air Attack · David's Run · Blast from the Past
- **184** — Gurko · Black Max · Devil Cards · Championship Golf
- **185** — Flood Barrier · Computer Car · Delete the Dots · Catcher
- **186** — Break the Wall · Foxhunt · Cave Flight · Catacomb
- **187** — Scoffer · Emergency Stop · Free Range · Swag
- **188** — Ghost Chase · Gunsight · Pin the Donkey · Silly Moo
- **189** — Klong · Scrambler · Rat Invasion · Valley of Death
- **190** — Rubbish · Diagono · Gravedigger · Honey Man

### Sequências 191–200

- **191** — Matches · Silverstone · Doors · Cavern of Time
- **192** — Barrel Jump · Iceberg · Beat the Bug Eyes · Alien Lander
- **193** — Business Man · Asteroid Belt · Robot Missile · Gunfight
- **194** — Olympics · Log Jump · Locust Attack · Exam Room
- **195** — Hunt the Thimble · Code Breaker · Darts · Dragon Crunch
- **196** — Web Attack · Guess What · Explosions · Find the Elephant
- **197** — Fisherman · Mabel's Revenge · Speed Trap · Customs Officer
- **198** — Lemonade Stand · Cash Accumulator · Jet Boat · The Fireman
- **199** — Nightfall · Semaphore · Loadstone · Checka Puzzle
- **200** — Sow Sow · Mole · Join the Dots · Arena

### Sequências 201–210

- **201** — It's Snowing Again · Hurdle Hopper · Secret Weapon · Apple Catcher
- **202** — Troopship · Smaug · Flying Scotsman · Reactor
- **203** — Shooting Gallery · Enterprise · Ape Hunter · Kong Leap
- **204** — Government Generator · Quicksand · Take Note · Garbage Man
- **205** — Exchange Rate · 3-In-A-Row · High Noon · Ping Pong
- **206** — Clown · Hoppit · Channel Crossing · Grub Race
- **207** — Pasta Blasta · Reflex · Hopping Stones · Rolling Stones
- **208** — Symmetry · Fruit Guard · Nine Stop · Kaitei Attack
- **209** — Maze Escape · High Powers · Periodic Table · Teacher's Pet
- **210** — Road Runner · Risky Business · Le Mans · Number Tumbler

### Sequências 211–220

- **211** — Sky Diver · Space Craze · Tiddlywink · Gobble Trap
- **212** — Formulae · Plutonium · Spider Attack · Laser Blast
- **213** — Mini Adventure II · Slow Boat · 81 Invaders · Tombola
- **214** — Curve Fit · Postman · Number Blast · Megatron Run
- **215** — ZX81 Micro Bowls · Star Dodge · Jailbreak · Set Ragged
- **216** — Harriet Dodges the Spiders · Snail Trail · Sequence · Tower of Destruction
- **217** — Sharp Shooter · Werewolf Lair · Fort Knox · Chord Master
- **218** — General Doom · Lingo · Dress Designer · Weather Predictor
- **219** — Fleet Brigadier · Windfall · Sniper-Fire · Phoenix Attack
- **220** — Find the Letter · Sheepdog Trial · Link 4 · Electricity Bill

### Sequências 221–230

- **221** — Test Pilot · Conversation · Vultures · Reckless Russian Roulette
- **222** — Future War · Planet Destroyer · Runway · Swimming Gala
- **223** — The Mail Train · Vanhelsing and the Vampires · Tiger · Star Smash
- **224** — Stunt Rider · Duel · Sea King 2 · Sewer Rat
- **225** — Fast Display · Mini Artist · Four-Way Split · Satellite Collector
- **226** — Grovey Bug · Equations of Motion · Power Crystal · Danger UXB
- **227** — Meteors II · Heat Loss Calculation · Number Flash · Rat Race
- **228** — Constellations · Twiggy · Batsman Game · Quick Draw
- **229** — Squirm · Miner · Panic · Petrol Consumption
- **230** — Junior Jackpot · Banner · Haunted Dungeon · Mince Pounce

### Sequências 231–240

- **231** — Enigma · Save Freddie · Gunner · Reversal
- **232** — River Rescue · Alien Lure · Vortex · Pigeon Race
- **233** — Spaceys · Suicidal Fighter · Fire · Clock
- **234** — Sub Hunt · Oil Rig · Time Switch · Bill Calculator
- **235** — Alphabet Chart · Park Avenue · Decision Maker · Zap Zap
- **236** — Sea Rescue · Squashed · Chasvaders · Paranoid
- **237** — On Target · Martian Dome · Oxygen Alert · Gibson's Revenge
- **238** — Pirate Dogfight · Space Supplies · Dambusters · Understanding Angles
- **239** — Desert Tank Battle · Knights Four · Supersonic Bomber · Defence Force
- **240** — The Vital Message · Security Devices · Wormy · Robot Invaders

### Sequências 241–250

- **241** — Shootout · Heavens Above · Battle at Traitor's Castle · Evil Alien
- **242** — Escape! · Hydrocarbons · Starship Takeoff · Monsters of Galacticon
- **243** — Death Valley · Spot Swat · Alien Snipers · Moonlander
- **244** — Bomb Run · Ghost Trekker · Intergalactic Games · The Unicorn
- **245** — Trip into the Future · Space Mines · Touchdown · Deployment Strategy
- **246** — Planets · The Wall · Mole Search · City Bomber
- **247** — Map of Great Britain · Defenders · Planks · Alien Descender
- **248** — Wipe Out · Dunkirk · Computer Nightmare · Missile!
- **249** — Flycatcher · Matrix · Mad House · Fire Escape
- **250** — Window Cleaner · Santa's Helper · Animation · Catch a Star

### Sequências 251–260

- **251** — Picslide · Rifle Range · Wall of Fungus · Pulse
- **252** — Evasion · Space Adventure · Danger in the Flower Bed · Space Trawler
- **253** — Cothello · Hunchback · 3 into 1K · Gotcha
- **254** — Ghost Guzzler · Scissors Paper Rock · 1K Invaders · Homeward Bound
- **255** — Skier · Solomon's Mines · Twos Up · The Number Wizard
- **256** — Trap · Hellhole · Widgets · Battle16
- **257** — Chemistry · Munch · Space Maze · Picture Maker
- **258** — Gravity · Clef · Rhino · Starship
- **259** — Outlaw · Giant Worms · Venuzian Invasion · Pick Puzzle
- **260** — Knockout Fred · Crocodile Menace · Number Cruncher · Alphabet Timer

### Sequências 261–270

- **261** — Death Race · Jumble · Space Capsule · Tee for One
- **262** — Hazardous Crossing · Mathspeed · Letter Krazy · Laser Cannon
- **263** — Spyplane · Cassette File · Shooting Range · Tunnel Run
- **264** — Lace Maker · Quest · Inferno · Tug
- **265** — Mine Maze · Treasure Hunt · Seance · Nessie
- **266** — River of Death · Snake Bytes · Sewer · Master Code
- **267** — Junior Maths · Cypher · Caverns of Marz · General Knowledge
- **268** — Star Battle · Sequences · Pattern I · Domestic Accounts Program
- **269** — Hyperdrive · Pattern II · VAT · Line Four
- **270** — Alien · Pig Latin Generator · Mazer · Builder

### Sequências 271–280

- **271** — Surround · Xylenium Search · Binomial Distribution · Space Run
- **272** — Space Taxi · Lucky Four Digits · Puzzled · Pick a Beetle
- **273** — Sub Chase · Guess the Number · Brick Buster · Munchy-Man
- **274** — Lose Your Shirt! · Sink the Bismarck · The ZX Stock Exchange · Gobang
- **275** — Quozimodo's Revenge · Phoenix Tower · Monster Pit · Spider Domain
- **276** — The Wolf, the Goat and the Cabbage · Weather Report · Starblasters · Numerology
- **277** — Asteroid Adventure · Voyager · Arithmetic Series Quiz · Washing Line
- **278** — Taipan · Horror House · Bombsmash · Spelling Bee
- **279** — Dogfight · 3D Bowling · Timeslide · Checkmate
- **280** — Elimination · Oilrig · 3D Hunt · Golems

### Sequências 281–290

- **281** — Read and Restore · Draw · Romnum · Wordfit
- **282** — Chopper Squad · Grand Prix Driver · Motor Test · Physics
- **283** — The Sky at Night · True or False · Ants · Unvader
- **284** — Space Pirate Attack · Space Shootdown · Salvage · Eyeball Characters
- **285** — How Many Blocks · Tunnels & Trolls Character Generator · Biorhythms · Dodgem Chomp
- **286** — Dice Simulation · Mini Adventure II · Force Field · Numeric Conversion
- **287** — Searching for Strings · Multiplication Train · Standard Deviation · Mouthful
- **288** — Digital Clock · Cave Master · Spot the Odd One Out · City of Alzan
- **289** — Turning the Tables · Become an Artist! · Hurkle · Nine Lives
- **290** — Extra-Sensory Perception · Hot Sauce · Forest Treasure · 52 Bluff

### Sequências 291–300

- **291** — Owzat · Lost in Space · French Vocabulary · Hunting on a Grid
- **292** — Life Expectancy · A Degree of Conversion · Flipping a Coin · Beat the Dealer
- **293** — Toying with the Muse · Maze · Space Boy · Echo Chamber
- **294** — Alien Imploders · Designs on your VDU · First Steps Towards the Stars · A Ching in his Armour
- **295** — Roller-Ball · Pogo · Pattern Makers · Jumping Jackrabbit
- **296** — Happy Face · Powerboat · Geiger · Death Maze
- **297** — Dice-Jack · Chemin de Fer · Chuck-a-Luck · Swarm
- **298** — Graffiti · Arithmetic with a Smile · Micro-Mouse · Birds
- **299** — The Ashes · Blockout · Back-Stabber · Bun Fight
- **300** — Dodge City · Star-Burst · Mirror, Mirror · Seventh Heaven

### Sequências 301–305

- **301** — Doing It in Your Head · Memory · Salvador · Bandit
- **302** — Alphabetical Disorder · Hiding in 3-D · Swarm-Storm · Baker's Dozen
- **303** — Blaster-Mind · Fair Shares · Death Duel · Star Gates
- **304** — Capriccio · Rugby Final · Cat-swap · Stringing the Ton
- **305** — The Magic Forest · Elephants Graveyard · Wander · Queens Dominant

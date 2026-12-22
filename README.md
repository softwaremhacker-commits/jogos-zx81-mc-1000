# Jogos ZX81 - MC 1000

Os clássicos do Sinclair ZX81, refeitos para o CCE MC-1000. Cada jogo foi
recriado do zero a partir das descrições públicas do original — as regras,
o ritmo e o espírito são os do clássico, mas o código é novo, escrito para
rodar no modo de jogo do MC-1000 e caber nos 16 KB da máquina de fábrica
(as poucas exceções estão declaradas no catálogo).

O trabalho anda em sequências de quatro jogos. São as sequências 01 a 856:
3.424 conversões, em 3.422 pastas de jogos (Pyramid e Sword of Peace foram
reconvertidos e ocupam uma pasta cada). Onde o título procurado não tem edição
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
sequências 01 a 17 nas v1.0 e v1.1, um pacote ZIP por sequência, da 18
à 305, na v2.0, e um pacote ZIP por sequência, da 306 à 856, na
Release v3.0.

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

### Sequências 301–310

- **301** — Doing It in Your Head · Memory · Salvador · Bandit
- **302** — Alphabetical Disorder · Hiding in 3-D · Swarm-Storm · Baker's Dozen
- **303** — Blaster-Mind · Fair Shares · Death Duel · Star Gates
- **304** — Capriccio · Rugby Final · Cat-swap · Stringing the Ton
- **305** — The Magic Forest · Elephants Graveyard · Wander · Queens Dominant
- **306** — Odds and Evens · O-Reg · Bishops Blatant · Monkey Puzzle
- **307** — Rooks Rampant · Shy Ladies · Beasts on the Steps · Ecological Chain
- **308** — Timbo Nimbo · Several Times Knightly · Bazooka · Aster-Dive
- **309** — Hidden Words · Cryptograms · Air-Sea Attack · Dice and Train
- **310** — Limerick Writer · Battleship Solitaire · Barbudi · Stopping Distances

### Sequências 311–320

- **311** — Interest Calculation · Bomb · Death Run · Anagrams Against the Clock
- **312** — Computer Combat · Docking · ZX-Man · Towns
- **313** — One-Arm Bandit · Cubemaster · Alphabetical Sorting · BOLEX
- **314** — Shuttle · Helicopter Landing · Trident · Ammeter & Voltmeter Conversion
- **315** — Bounce-a-Pic · ZX-Iatrist · Luca · Ferry
- **316** — League Tables · Arithmetic Race · Degrees, Grads, and Radians · Keyboard
- **317** — Knight's Move · Math Maze · A Lander · Entrapment
- **318** — U.K. Map · Ghost Maze · Swappo · Smash and Grab
- **319** — Catch 25 · Sketcher · Screenwriter · Chords
- **320** — Doodle · Universal Patterner · Gas Bill · Prime Numbers

### Sequências 321–330

- **321** — Music Machine · Monster Maths · Train Block · Lineal Regression
- **322** — Bank Statement · Memory Test · Bombing Mission · Alphabet
- **323** — Sums and Fun for Infants · Word Processor · Horrorville · Discounting
- **324** — Quadratic Equations · THE 0-sen · Renumber · Subject Index
- **325** — Compound Interest · Ohm's Law · Decimal Justification · Character Enlarger
- **326** — Cricket Averages · Star Map · Morse Code · Screen Invert
- **327** — Did He Who Made the Lamb Make the UFO? · The Fourier Series · Line Drawer · Demonstration Plots
- **328** — Queue · ZX Banners · Progsave and Progretrieve · Adding Machine
- **329** — Cribboard · Wizard Wiz · Cramp · Word Puzzler
- **330** — Eliminator · Ed, the Head · Money Grabba · Rounding Off

### Sequências 331–340

- **331** — Simple Sums · Mini Map · Bombs Away! · Ships
- **332** — Shooter · Think of a Number · Factors · Star Eater
- **333** — Galactic Intruders · Deducto · Hoppy · Nicomachus
- **334** — Mark Up · Number Nine · Calculating the Days · Keygame
- **335** — Higher-Lower · Wind Chimes · Spearman's Rank · Highway Robbery
- **336** — Three-Dimensional Cubes · Zitz · Boule · An Assortment of Sorts
- **337** — Hypno · Blaster · Helmet · House Names
- **338** — Dot-Dash-Dot · Currency Converter · The Circle Game · Magical Mischief
- **339** — Auto-Lissajous · Squareology · This Old House · Owl Swoop
- **340** — Diary · Lightning · Area Calculator · Thirty

### Sequências 341–350

- **341** — Burglars · Ground Strike · B-52 Bomb-Run · All at Sea
- **342** — Alphanumerics · Matchsticks · Chart Topper · Rising Numbers
- **343** — Along the Wire · Capitals of the World · File Card · Tower Attack
- **344** — Arithmetic Point Duty · Breaking Out · Proctim · Goalkeeper
- **345** — Blackboard · Bumper · Fox and Chicken · Painters
- **346** — Spiderwoman · Probe · Flatman · Daredevil
- **347** — Intelligent Animal · Back to Base · Caterpillar 2 · Bar Chart
- **348** — Car Costs · Stocks and Shares · Find the Bomb · Comet Crusher
- **349** — Electronic Fence · Approximate Definite Integral · A Loan Amortization Program · Word Juggler
- **350** — Chess Clock · Purchase/Sales Ledger · Corner Checkers · Death Caves

### Sequências 351–360

- **351** — The Unprintable Characters · Indexer · Compac · Connections
- **352** — Subcharge · Find the Mate · Sports Day · Fizz Buzz
- **353** — Demolition Squad · Letter Frequency · Scrabbleboard · Formula 1
- **354** — Snake Trap · Fox and Hounds · Dicey-Dicey · Escape from Omicron
- **355** — Snap · Mission · 3D Mover · Crasher
- **356** — Doodle-Bug · Drop-Out · Accounts · Computer Golf
- **357** — Tax Shelter Time Bomb · Block Move · Magic Dollar Seeds · Grass Snake
- **358** — Execution · Frustration · Scroll · Digger
- **359** — Potaball · Pedestrian · Laser Defence · On the Density of Prime Integers
- **360** — Smugglers Bold · Draw and Store · Day of the Week · Voyage of Peril

### Sequências 361–370

- **361** — Greyhound Races · Multiplication Quiz · Ganeymede II · Motor Madness
- **362** — Trapped · Castle Doors · Space Attack · Happy Landings
- **363** — Turtle Graphics · Coding Graphics · Catch · Maze Creator
- **364** — Customer File · Equation Solver · Guillotine · Joules
- **365** — Large Characters · The House · 1K Disassembler · Counting
- **366** — User Character Set · Judgment Day · High Security · Directory
- **367** — Cover · Guitar Chord Finder · Ladder Landings · Train Robber
- **368** — Scrolling That Screen Window · Jumper · Eform · Lucky Dice
- **369** — Knots · Home Run · Cows and Bulls · Address File
- **370** — Reconnaissance Alert · Black Box · Signalman · Resistor

### Sequências 371–380

- **371** — Letter Puzzle · Square Spiral · Talking Turkey · The Martian Affair
- **372** — Wages · Personal Money Management · Random Walks · The Ings of Threek
- **373** — Stacks & Queues · Instalment Payments · Triangles · Soccboss
- **374** — Manoeuvres · Horror Hall · Fire Brigade · Star Destruction
- **375** — Spy Time · Oodunnit? · Hangperson · Monster Division
- **376** — Coney Island · Home Management Graphics · Electronic Dice · Sketch Pad
- **377** — Multiples · Proportional Spacing · Spanish Checkers · Invincible
- **378** — Getting Primed · Lost! · Moving Average · Sales Chart
- **379** — Number Base Conversion · Peeper · No Man's Land · Drawing Pictures
- **380** — Random Rectangles · Neutrino Bomb · Steam Power · Netherwallop Golf Course

### Sequências 381–390

- **381** — Lining Up Numbers · Isosceles Triangle · Finding Factors of Numbers · The Jungle
- **382** — Bugbite · List Option · Met. Plot · Reaction Timer
- **383** — Printman · Telephone List · Machine Code Tutor · Magic Square
- **384** — Heavy Oval Plot · Enemy Satellites · Jupiter Lander · Moving Graphics
- **385** — Metric Conversions · Tower · Minivaders · Squares
- **386** — Cascading Sine Curves · Pattern Master · Arithmetic Mean · Random Bar Chart
- **387** — Dice Rolls · Data Sort · Overlapping Spirals · Road Up
- **388** — Double Sine Wave · Table and Graph · Incredible Disappearing RAM · Butterfly
- **389** — Racer · Spiral Plot/Unplot · Sine/Cos · High-Flyer
- **390** — Sine Curves · Pesky Piksy · Space Age Graphics · Outer Space

### Sequências 391–400

- **391** — Machine Code Plotter · Number Juggle · Shuffler · Maths Demonstration
- **392** — Sines · Variance · Indy the Skater · Useful Subroutines
- **393** — For/Next · Random Numbers · Russian Roulette · Building a Library
- **394** — Magic Roundabout · Arrays · Simple Decision Makers · High Noon at the Old Intergalactic
- **395** — A Chancy Business · Strings and Ladders · Peek and Poke · Change Speed, Stop and Pause
- **396** — Strictly Functional · Gone Out, Bizzy, Back Soon · Number Crunching · Pot Shot
- **397** — Son of Graphics · What a Memory! · Very Logical · Vital Variables
- **398** — Debugging Your Programs · Graphics Ride Again! · Playing with Strings · Decision Maker - Mark II
- **399** — In Glorious Array · Loops Within Loops · Flowcharts · Speeding up the Input
- **400** — A Little Punctuation Works Wonders · Arrays of Strings · What a Friendly Machine! · Anyone Can Make a Mistake!

### Sequências 401–410

- **401** — Saving Programs and Data · Sums? No Problem! · Tidy Up Your Programs! · Putting in Data
- **402** — Round and Round - Just Ten Times · Your First Program · Talking to Computers · The Hardware
- **403** — What Do Computers Do? · Glossary of Terms · The 16K RAM Pack · Programming in BASIC
- **404** — ZX81 Basic in 8K ROM · Programs for the ZX81 · Equations · Sample Answers to Exercises
- **405** — ZX81 Graphics and Symbols · Poisson Distribution · The ZX81 as Teacher · Delving Numerically Deeper
- **406** — Series AC Circuit · Let the Games Begin · Writing a Program · A Few Facts About the ZX81
- **407** — Introduction · Review · Let the Longer Games Begin · Adding to the Programs
- **408** — Conversion Chart · Summary of BASIC · Puzzle Answers · Writing your own programs
- **409** — About this Book · Typing in the programs · Playing the Games · Slot/Fruit Machines
- **410** — Arrows Game · Lunar Landing · Fitting the New ROM · Character Set

### Sequências 411–420

- **411** — Specifications · Unequal Probabilities · Converting Programs · Electronic Games
- **412** — How a Computer Plays Games · How Arcade Games Work · TV Games · Making Sound Effects
- **413** — How a Computer Works · Lighting up the Display · Talking Games · Spot the Video Creatures
- **414** — Future Games · How the Computer Knows What to Do · Chess Computers · Computers on the Move
- **415** — Game Variations · Robbery · Putting the Game on the Screen · Insulter
- **416** — How a Game Is Made · Why Computers Are Good at Games · Useful Games · Micro Games
- **417** — Computer Words · How Computers Play Chess · Tay Bridge Disaster · Story of Computer Games
- **418** — Cover the Box · Index · Books About Computers · Computer and Video Games
- **419** — Playing Games with a Microcomputer · Using Machine Code · Hiding the Treasures · Efficient Programming
- **420** — Drawing a Grid · Error Code Summary · Debugging Your Adventure · Hints 'n' Tips

### Sequências 421–430

- **421** — ZX81 Adventure - Create Your Own · Storing Information in Strings · Useful Objects · The Master Plan
- **422** — ZX81 Basic Command Summary · Answers to Puzzles · Where to Start · Getting into the Program
- **423** — Putting the Data into the Computer · The Program Structure · Extra Tips and Hints · What is an adventure game?
- **424** — ...and what can be done with them · Changing and Adding to the Program · Profitability Measures · Hex Numbers
- **425** — Jumping and Branching · Screen Flash Program · Inside the CPU · The Carry Flag
- **426** — Translating a Program into Hex · Adding Bytes from Memory · Finding Free RAM · Target Practice
- **427** — Peeking and Poking · Spider · Working with Big Numbers · Snaker
- **428** — Giving the CPU Instructions · What is Machine Code? · Displaying a Message on the Screen · U-Boat
- **429** — Big Number Programs · Loading and Running a Program · The Computer's Memory · Muncher 2
- **430** — Decimal/hex conversion charts · Z80 Mnemonics and Hex Codes · Getting to Know Your Computer · Machine Code Words

### Sequências 431–440

- **431** — Solutions to Problems · ZX81 Module Selector · 6502 Mnemonics and Hex Codes · Circle
- **432** — Going Further · Roll Dem Bones · Number Guess · ZX80 (4K) to ZX81 Conversion
- **433** — Kitchen Sync · What Can You Do With It? · Drawing Pictures and Storing Them in an Array · Serious Applications
- **434** — Mandalas · Extensions to Basic · Writing Programs · First Steps
- **435** — Merging With Randomness · Stock Control · As Easy as 2+2 · Sweeper
- **436** — Stairs · Four Quadrants · INTERP - The Kernel of Interactive Nuts · Word and Letter Games
- **437** — Maze Maker · Brain Games · Least Squares Data Analysis with the ZX80/81 · Cheque Book Balancer
- **438** — Solving Implicit Functions on the ZX81 · Building Heat Load · Driving Games · Educational Programs
- **439** — Card Games · Moving Graphic Games · Board Games and Simulations · If Betsy Ross Had Had a ZX81...
- **440** — Utilities · Faster Random Numbers · Stocking Fillers · The Array Advantage

### Sequências 441–450

- **441** — Keeping Time in the Home Office · The Print Statement · ZX/TS ROM and RAM Addressing · Staff: Teacher and Tester
- **442** — The Use of TAB · Parcle · Search and Replace Routines · Stringing along with the ZX81
- **443** — Print At · Byte Watching · AUDISY · The Anatomy of a Program Line
- **444** — Goto · Variables · Curve-plotting Graphics · Conditional Statements
- **445** — Gosub and Return · Business Uses · Print Formatting and Tab · Loops
- **446** — Setting up the ZX81 · Displays · Improving Your Programs · DIM and Arrays
- **447** — Converting Other Basics · List of Programs · Telling the computer what to do · String Variables
- **448** — Crickets · A History Lesson · Counting on Your Fingers · Introduction to Arithmetic on the Computer
- **449** — Substrings · When the Computer Gets Full · The ZX81 Printer · Garbage Gobbler
- **450** — Looping · DEFMAG · Functions · The Sinclair ZX81 as a Calculator

### Sequências 451–460

- **451** — Tape Storage · More Computer Programming · Printing with frills · Making your programs work
- **452** — Time & motion · SLOW & FAST · Organization of memory · Subroutines
- **453** — Alphabetizing · Graphics · How the computer works · Computer Programming
- **454** — Strings · Space Amaze · System Variables · If
- **455** — Van Helsing and the Vampires · Using the Timer · The ZX81 for those that understand BASIC · Report Codes
- **456** — Tea for One · What Does This Mean? · Appendix A - The Character Set · Great System Crashes
- **457** — ? (Question Mark) · Foreword · Saving Programs · Postscript
- **458** — Stacking and Jumping · The character set · Defuse · Looking Into the Future
- **459** — Printing Things to the Screen · REM Statements · How to Disassemble the ROM · Contents
- **460** — Scanning the Keyboard · A Dictionary of Machine Code · A Touch of Culture · Preface

### Sequências 461–470

- **461** — Simple Arithmetic · More Places to Store Machine Code · Missile Launcher · A Program to Help You Debug
- **462** — Graphics Games · An Introduction · The Arithmetic Subroutines · Introduction to Hexadecimal and Machine Code
- **463** — Draughts Part One · Appendices · Peeking and Pokeing and More About Loading · Conversion
- **464** — Draughts Part Three · The Structure of this Book · The Sinclair ZX81 as a Pocket Calculator · Draughts Part Two
- **465** — The Z80 Microprocessor · Scroll Backwards · The Simple Mathematics · Input
- **466** — Demonstration Machine Code Programs · Using Machine Code Routines in BASIC Programs · Decimal-Hexadecimal Conversion Table · The Z80 Machine Code Instruction Set
- **467** — Extracts from the 8K Monitor Program · Tables of Z80 Machine Code Language Instructions · An Examination of the 8K Monitor Program · Table of Key Values
- **468** — Arcade Games · Plotting and Printing · The SAVE Command Routine · The 'Print a Character' Restart
- **469** — The Keyboard Decode Routine · The Keyboard Scanning Routine · 1K Extra Games · The LOAD Command Routine
- **470** — The 'FP-Calculator' Restart · The 'NMI' Routine · The 'Error' Restart · The 'Collect Character' Restart

### Sequências 471–480

- **471** — The 'Collect Next Character' Restart · The 'Make BC Spaces' Restart · The 'End-Calc' Subroutine · The 'Load/Save Update' Subroutine
- **472** — The 'Test-Room' Subroutine · The 'Error-2' Routine · The 'Set Fast Mode' Subroutine · The 'Interrupt' Restart
- **473** — The 'Unstack-Z' Subroutine · The 'Program Name' Subroutine · The 'Increment CH-ADD' Subroutine · The 'Debounce' Subroutine
- **474** — The 'One-Space' Subroutine · The Key Tables · The 'Add-Char' Subroutine · The 'Break-1' Subroutine
- **475** — The 'Left-Edge' Subroutine · The 'Clear-One' Subroutine · The RAM-Check Routine · The Rubout Routine
- **476** — The Cursor Left Routine · The 'CLS' Command Routine · The 'Expand Tokens' Subroutine · The Clear Printer Buffer Subroutine
- **477** — The 'Loc.-Addr' Subroutine · The 'E-Line Number' Subroutine · The Cursor Up Routine · The 'Make-Room' Subroutine
- **478** — The 'Change All Pointers' Subroutine · The 'Collect Line Number' Subroutine · The Cursor Right Routine · The Function Key Routine
- **479** — The 'Line Ends' Subroutine · Waiting for a Key · The 'Line-Addr' Subroutine · The Edit Key Routine
- **480** — Mode Sorting · The 'Stk-To-BC' Subroutine · The 'Compare Line Numbers' Subroutine · The Newline Key Routine

### Sequências 481–490

- **481** — The 'Print a BASIC Line' Subroutine · The 'Find-Int.' Subroutine · The 'No-To-Stk' Subroutine · Sorting the Cursor Keys
- **482** — The 'Reserve' Subroutine · The 'Look-Vars' Subroutine · The 'Stk-To-A' Subroutine · The Cursor Keytable
- **483** — The 'Reclaiming' Subroutines · The 'Floating-Point to BC' Subroutine · The 'Syntax-Z' Subroutine · The 'Number' Subroutine
- **484** — The 'Print At' Subroutine · The 'Printing' Subroutine · The 'Lprint-Ch' Subroutine · The 'Stk-Fetch' Subroutine
- **485** — The 'Next Line or Variable' Subroutine · The 'Check-End' Subroutine · The 'Next-Loop' Subroutine · The 'Difference' Subroutine
- **486** — The 'Scroll' Command Routine · The 'Unary Minus' Operation · The 'Stk-Store' Subroutine · The 'Command Class 6' Routine
- **487** — Choosing K v. L Mode · The Initialisation Routine · The 'Pause' Command Routine · The 'Command Class 0' Routine
- **488** — The 'Command Class 1' Routine · The Command Class Table · The 'Copy' Command Routine · The Prepare for 'Slow' Display Routine
- **489** — The 'Fast' Command Routine · The 'Stk-Var' Subroutine · The 'Command Class 2' Routine · The 'Print' Command Routine
- **490** — Minotaur · The 'List' Command Routine · The 'Command Class 3' Routine · The Syntax Tables

### Sequências 491–500

- **491** — The 'Goto' Command Routine · The 'Command Class 4' Routine · The 'Dim' Command Routine · The 'Command Class 5' Routine
- **492** — The 'Poke' Command Routine · The 'Plot & Unplot' Command Routines · The 'Next' Command Routine · The 'For' Command Routine
- **493** — The 'Gosub' Command Routine · The 'Let' Command Routine · The 'Cont' Command Routine · The 'Rand' Command Routine
- **494** — The 'Lprint' Command Routine · The 'Return' Command Routine · The 'Stop' Command Routine · The 'Line Scanning' Routine
- **495** — The 'Slow' Command Routine · Copy the Edit-Line · The 'Input' Command Routine · Report-8 - Input as Direct Command
- **496** — The 'If' Command Routine · Report-4 - Out of RAM · The 'New' Command Routine · The 'Run' Command Routine
- **497** — The 'Clear' Command Routine · Report-1 — 'Next' without 'For' error · The 'X-Temp' Subroutine · Produce the BASIC Listing
- **498** — Report-7 - Return Without Gosub · Report-B — Integer Out of Range · The 'Start' · The 'Print a Floating-Point Number' Subroutine
- **499** — The RST 0028 Literals · The Display Routines · The 'Report & Line Number' Printing Subroutines · The 'Forward References'
- **500** — The 'Flow Diagram' for Part A · Notes on the System Variables · The REM Command Routine · The 'Scanning' Subroutine

### Sequências 501–510

- **501** — The 'Alpha' Subroutine · The 'Flow Diagram' for Part B · Utility Subroutines · BASIC Programs for the Main Series
- **502** — Authors' Comments · The Calculator · Table of Addresses · The 'Stack Literals' Subroutine
- **503** — The 'Test 5-Spaces' Subroutine · The 'Delete' Subroutine · Machines Controlling Machines · The 'Alphanum' Subroutine
- **504** — The 'Stack-BC' Subroutine · The 'S-RND' Section · The 'Series Generator' Subroutine · The 'Jump on True' Subroutine
- **505** — The 'Stack-A' Subroutine · The 'Store in Memory Area' Subroutine · The 'Decrease the Counter' Subroutine · The 'Exchange' Subroutine
- **506** — The 'Get from Memory Area' Subroutine · The 'Subtraction' Operation · The 'Reduce Argument' Subroutine · The 'Multiplication' Operation
- **507** — The 'Integer Truncation Towards Zero' Subroutine · The 'Absolute Magnitude' Function · The 'Addition' Operation · The 'Division' Operation
- **508** — The 'Signum' Function · The 'Zero or One' Subroutine · The 'Cosine' Function · The 'Exponentiation' Operation
- **509** — The 'Tan' Function · The 'Arccos' Function · The 'Sine' Function · The 'Natural Logarithm' Function
- **510** — The 'Peek' Function · The 'Arctan' Function · The 'Arcsin' Function · The 'Square Root' Function

### Sequências 511–520

- **511** — The 'Chr$' Function · An Alternative Subroutine for EXP X · The 'Code' Function · Sin X
- **512** — The 'Len' Function · The 'Int' Function · Exp X · Ln X
- **513** — The 'Greater Than Zero' Operation · The 'Val' Function · Atn X · The 'Str$' Function
- **514** — The 'Usr' Function · The 'Modulus' Subroutine · An Alternative Subroutine for Sin X · The 'Not' Function
- **515** — The 'String Concatenation' Operation · The 'Set-Mem' Subroutine · The 'Move a Floating-Point Number' Subroutine · The 'Less Than Zero' Operation
- **516** — The 'Single Operation' Subroutine · The 'Cursor-In' Subroutine · The 'String and Number' Operation · The 'Or' Operation
- **517** — The 'Jump' Subroutine · The 'Number and Number' Operation · The 'Stk-Pntrs' Subroutine · The 'Comparison' Operations
- **518** — The 'S-Pi' Section · The 'Skip Constants' Subroutine · The 'Memory Location' Subroutine · The 'Shift Addend' Subroutine
- **519** — The 'Add-Back' Subroutine · The 'S-Alphnum' Section · The 'S-Inkey$' Section · The 'Prepare to Multiply or Divide' Subroutine
- **520** — The 'S-Decimal' Section · The 'S-Let-Num' Section · The 'S-Quote' Section · The 'S-String' Section

### Sequências 521–530

- **521** — The 'S-Funct' Section · The 'S-Tighter' Section · The 'S-Opertr' Section · The 'S-Not-And' Section
- **522** — The 'S-Syntest' Section · The 'V-Char' Section · The 'S-Loop' Section · The 'S-Next' Section
- **523** — The 'V-Run/Syn' Section · The 'SV-Arrays' Section · The 'V-Each' Section · The 'V-Spaces' Section
- **524** — The 'V-Next' Section · The 'SV-Mult' Section · The 'SV-Close' Section · The 'SV-Count' Section
- **525** — The 'Slicing' Subroutine · The 'SV-Rpt-C' Section · The 'SV-Number' Section · The 'SV-Dim' Section
- **526** — The 'SL-Define' Section · The 'SV-Elems' Section · The 'L-Exists' Section · The 'SL-Over' Section
- **527** — The 'L-Each-Ch' Section · The 'SL-Store' Section · The 'SL-Second' Section · The 'L-Length' Section
- **528** — The 'L-In-W-S' Section · The 'L-New$' Section · The 'L-Char' Section · The 'L-Add$' Section
- **529** — The 'L-Clear' Section · The 'L-Enter' Section · The 'L-String' Section · The 'DIM-Sizes' Section
- **530** — The 'E-Format' Section · The 'Dec-To-FP' Subroutine · The 'Set-Stk-B' Subroutine · The 'D-No-Loop' Section

### Sequências 531–540

- **531** — The 'Nxt-Dgt-2' Section · The 'Integer to Floating-Point' Subroutine · The 'Stk-Digit' Subroutine · The 'E Format To Floating-Point' Subroutine
- **532** — The 'End-E' Section · The 'Shift-Bc' Section · The 'P-Neg' Section · The 'Floating-Point to A' Subroutine
- **533** — The 'Test-Sp' Section · The 'Markers' Section · The 'Get-Fst-2' Section · The 'Out-Next' Subroutine
- **534** — The 'Exp-Minus' Section · The 'Fetch Two Numbers' Subroutine · The 'Prepare to Add' Subroutine · The 'Test-Done' Subroutine
- **535** — Meditations on a Hypotrochoid · The 'E-Needed' Section · The 'Test-Int' Subroutine · The 'One-Shift' Section
- **536** — The 'Neg-Byte' Section · The 'Near-Zero' Section · The 'Addend-0' Section · The 'Fp-Zero' Section
- **537** — The 'Byte-Comp' Section · 6 Shooter · The 'Zeros-4/5' Section · The 'Exponential' Function
- **538** — Adding Feet and Inches · Union Jack · The 'Stack a Constant' Subroutine · The 'Out-Zeros' Section
- **539** — The 'Zplus' Section · The 'End-Compl' Section · Teletext · Understanding Number Systems
- **540** — The 'S-Numeric' Section · The 'Test-Norm' Section · Warp 81 · Line Print Utility

### Sequências 541–550

- **541** — The 'Str-Test' Section · The Linear Search · Mad Miner · Checkbook Management
- **542** — Screen Store · The 'Round-Up' Section · The 'Get-First' Section · Using the Byte-Back BB-1 and the ZX81 as a Control Device
- **543** — Knowing Your Strengths · The 'Not-Zero' Section · The 'Plus-Sign' Section · A Cheap and Simple EPROM Programmer
- **544** — Deleting Blocks of Basic Statements · Robotics on a Budget · Tycoon · Multisave
- **545** — The 'Byte-Two' Section · The 'Out-Sign' Section · Worms · Sorting It Out
- **546** — Block Transfers · Polar Lines · The 'Enter-Ch' Section · Copter Patrol
- **547** — Tidying Up Your Display · The 'Test-Low' Section · Killer Whale · The 'Ten-More' Section
- **548** — The 'Token' Tables · The 'Print-Sp' Section · The 'Wait-Int' Section · Tricky Calculations
- **549** — Memory Scrunching · Primes · Driver · The 'Out-Digit' Section
- **550** — Horizontal Bar Graph · The 'Scan-Line' Section · Horse Racing · The 'Out-Ch' Section

### Sequências 551–560

- **551** — String Sort · Biorhythm Calculator · ZX Destroyer · Maths Maze
- **552** — Machine Code and Your TV Screen · Read/Data Routine · Platform Jack · The Stock Market Calculator
- **553** — The Great RAM Rescue · Mini Bingo · Astrowalk · Artillery with Motion
- **554** — Alien Zapper · The 'Error-3' Section · List Learning with the Sinclair · Adding a Joystick
- **555** — The 'Stk-Zero' Section · The 'Other-Str' Section · The 'Digit-Inc' Section · Macro Photo
- **556** — Rats · Flash · Ticking Bomb · Name Program
- **557** — The 'Temp-Ptr' Section · The 'Print-Ch' Section · ZX Mission · Memory Program
- **558** — Monster Masher · The 'Cursor-So' Section · Say What? · The 'Lead-Sp' Section
- **559** — Star Blaster · Demon Driver · The 'Out-Code' Section · The ZX Data-Finder
- **560** — Grimm's Fairy Trails · Monster Munch · Large Letters · Dragon Slayer

### Sequências 561–570

- **561** — Bolt · Bowls · RUNning with Reduced RAM · Grid Race
- **562** — Silly Quiz Game · Build Your Own Spreadsheet · Spider Sam · Expression Evaluation
- **563** — Treasure Hunter · Galactic Scout · Maps and the ZX80/81 · Arrow Fire
- **564** — Making Backups for Machine Language Tapes · Rocket Command · Defenda · Rabid France
- **565** — Alien Gunner · Postman Pat · Invasion from Jupiter · The 'S-Push-Po' Section
- **566** — Risk · Pantry Inventory · Patience · Races
- **567** — Quick Tape · The 'Write-Ch' Section · On X Goto/Gosub · The 'S-Rnd-End' Section
- **568** — Alphabet Soup · Programming the Load Command · The 'S-Stk-Dec' Section · Kong
- **569** — Helicopter · Parachute Dive · SPRF · Naval Manoeuvres
- **570** — Hello, Z80 Calling... · Smugglers · Blastoff · Missile Strike

### Sequências 571–580

- **571** — Math Support from Your ZX81 · Robot Control · The 'Out-Byte' Section · Quadratic Formulae
- **572** — Smaug's Lair · Shark Attack · The 'All-Added' Section · Using RAM Packs
- **573** — Mind Reader · Telephone Directory · The 'FIND-ADDR' Section · Quote Unquote
- **574** — Spiralling into Graphics · Star Catch · Ricochet · Tower Blocks
- **575** — Loadstones · Repetition · The 'Each-Line' Section · The Calculator Tables
- **576** — House of Horror · The 'Gen-Ent' Section · Plotting a Projectile · The 'Display-1' Section
- **577** — Desert Tank · The 'Nmi-Ret' Section · The 'Display-3' Section · The 'Display-2' Section
- **578** — Black Hole Destroyer · Jolly Roger · Sinclair Snooker · The First Aid Program
- **579** — The 'Display-5' Section · The 'Display-4' Section · Flash Counting · ZX81 Fast Load
- **580** — The 'No-Key' Section · The Priority Table · Pigeon Shoot · The 'Nmi-Cont' Section

### Sequências 581–590

- **581** — Bricks · Stranded · A Mystery Program · REMloader
- **582** — On Final · The 'Over-Nc' Section · Bank Shot · The 'Print-End' Section
- **583** — Psymon · A Machine Code Graphics Line-Drawing Subroutine · Cheops Tomb · Number Muncher
- **584** — The 'S-Cont' Section · Animals · The Logical Operators · The 'Another' Section
- **585** — The 'Loop-11' Section · Archaeological Research Using the ZX81 · Anti-Aircraft Gunner · Cannon Master
- **586** — Crossing the Asteroid Belt · The 'STOP-LINE' Section · Secret Messages · The 'Edit-Room' Section
- **587** — Planet Lander · Random Squares · The 'Display-P' Section · ZX-Scramble
- **588** — On Your Marks · The 'Not Used' Bytes · The 'PRINT-STK' Section · Fox at Dusk
- **589** — Opcode 7E: LD A,(HL) · Wise Moves · Pelmanism · The 'S-HIGH-OP' Section
- **590** — Island Kingdom · Opcode 66: LD H,(HL) · The 'Loop-B' Section · The 'PR-STR-1' Section

### Sequências 591–600

- **591** — The 'PRINT-EXX' Section · Opcode 68: LD L,B · Opcode 67: LD H,A · Cosmax
- **592** — A Small Business Payroll Program · Opcode 69: LD L,C · The 'Key-Line' Section · Cosmos Landing
- **593** — Opcode 6D: LD L,L · Opcode 6C: LD L,H · Opcode 6B: LD L,E · Repeat
- **594** — Asteroid Field · Opcode 6A: LD L,D · The 'SV-Ptr' Section · Perceptions: Syncsums
- **595** — The 'Scan-Loop' Section · The 'SV-Smples' Section · Opcode 6E: LD L,(HL) · Opcode 76: HALT
- **596** — Opcode 71: LD (HL),C · Opcode 6F: LD L,A · Opcode 7F: LD A,A · Opcode 70: LD (HL),B
- **597** — The 'Nxt-Dgt-3' Section · The 'Separator' Section · Opcode 73: LD (HL),E · Opcode 72: LD (HL),D
- **598** — Opcode 87: ADD A,A · Opcode 80: ADD A,B · Opcode 74: LD (HL),H · The 'S-Runtest' Section
- **599** — Opcode 81: ADD A,C · Try This · Landing · Opcode 75: LD (HL),L
- **600** — Opcode 8E: ADC A,(HL) · Avoid the Projectile · Opcode 77: LD (HL),A · Opcode 86: ADD A,(HL)

### Sequências 601–610

- **601** — Doodle Pad · Looping the Loop · Opcode 8B: ADC A,E · Bank Vault
- **602** — Opcode 82: ADD A,D · Opcode 78: LD A,B · Space Blockade · Opcode 8D: ADC A,L
- **603** — Chaining Programs · Catch-a-Bag-of-Swag · Earth Vs The Flying Saucers · Opcode 83: ADD A,E
- **604** — Demon's Domain · Opcode 90: SUB B · Opcode 84: ADD A,H · Opcode 8F: ADC A,A
- **605** — Ecological Modelling · Handles · Opcode 91: SUB C · Bet
- **606** — Opcode 94: SUB H · Opcode 93: SUB E · Opcode 92: SUB D · Conjecture
- **607** — Hexer · Opcode 96: SUB (HL) · Short-Route · Opcode 85: ADD A,L
- **608** — Opcode 97: SUB A · Split Marquee · Opcode 95: SUB L · Photon
- **609** — Opcode 9B: SBC A,E · Opcode 9A: SBC A,D · Opcode 98: SBC A,B · Jump Sort
- **610** — Opcode 99: SBC A,C · Ghastly Gonzo · Binary Teacher · Opcode 9D: SBC A,L

### Sequências 611–620

- **611** — Opcode 9F: SBC A,A · Opcode 9C: SBC A,H · Opcode 79: LD A,C · Opcode 9E: SBC A,(HL)
- **612** — Managing with the ZX81 · Opcode A0: AND B · Rorschach · Ascot
- **613** — Opcode D9: EXX · Opcode A1: AND C · Android Attack · Opcode EB: EX DE,HL
- **614** — Opcode 7A: LD A,D · Opcode C9: RET · Simple Breakout · Opcode E3: EX (SP),HL
- **615** — Opcode B8: CP B · Instring · Opcode A6: AND (HL) · Opcode A2: AND D
- **616** — Opcode B7: OR A · Opcode FE: CP n · Opcode 7B: LD A,E · Opcode BF: CP A
- **617** — Opcode C3: JP nn · Opcode A7: AND A · Opcode A3: AND E · Opcode 7C: LD A,H
- **618** — Opcode 7D: LD A,L · Opcode A4: AND H · Opcode F3: DI · Opcode BD: CP L
- **619** — Opcode C6: ADD A,n · Opcode B9: CP C · Opcode 89: ADC A,C · Opcode 88: ADC A,B
- **620** — The Sinclair Grade Book · Opcode A5: AND L · Making Music with the ZON X-81 · Opcode D6: SUB n

### Sequências 621–630

- **621** — Opcode 8C: ADC A,H · Calculating VAT · Opcode CE: ADC A,n · Machine Language Storage in REM
- **622** — Opcode E6: AND n · Opcode 8A: ADC A,D · Opcode E9: JP (HL) · Opcode DE: SBC A,n
- **623** — Opcode AF: XOR A · Opcode D3: OUT (n),A · Opcode A9: XOR C · Opcode B4: OR H
- **624** — Opcode FB: EI · Opcode DB: IN A,(n) · Opcode DC: CALL C,nn · Opcode A8: XOR B
- **625** — Opcode AA: XOR D · Opcode AB: XOR E · Opcode BE: CP (HL) · Opcode F9: LD SP,HL
- **626** — Opcode B6: OR (HL) · Opcode EE: XOR n · Opcode EA: JP PE,nn · Saving Space
- **627** — Opcode AE: XOR (HL) · Opcode AC: XOR H · Four-a-Side Soccer · Opcode B0: OR B
- **628** — Opcode F1: POP AF · Opcode AD: XOR L · Opcode BA: CP D · Understanding the Display File
- **629** — Opcode BB: CP E · Opcode B1: OR C · Teaching with the ZX81 · Opcode D2: JP NC,nn
- **630** — Opcode BC: CP H · Opcode FF: RST 38H · Opcode D7: RST 10H · Opcode C5: PUSH BC

### Sequências 631–640

- **631** — Opcode CD: CALL nn · Opcode B5: OR L · Opcode CF: RST 08H · Opcode F8: RET M
- **632** — Opcode B3: OR E · Opcode B2: OR D · Currency Conversion · Opcode C1: POP BC
- **633** — Opcode C4: CALL NZ,nn · Opcode D0: RET NC · Opcode D1: POP DE · Opcode C2: JP NZ,nn
- **634** — Opcode F0: RET P · Opcode C0: RET NZ · Opcode F6: OR n · Opcode C7: RST 00H
- **635** — Opcode CA: JP Z,nn · Opcode D5: PUSH DE · Opcode CC: CALL Z,nn · Opcode EF: RST 28H
- **636** — Opcode D8: RET C · Opcode E5: PUSH HL · Opcode E7: RST 20H · Opcode C8: RET Z
- **637** — Opcode E4: CALL PO,nn · Opcode E0: RET PO · Opcode D4: CALL NC,nn · Opcode E1: POP HL
- **638** — Opcode E8: RET PE · Opcode FC: CALL M,nn · Opcode FA: JP M,nn · Opcode EC: CALL PE,nn
- **639** — Opcode F7: RST 30H · Opcode DF: RST 18H · Opcode CB: Prefixo CB · Opcode F5: PUSH AF
- **640** — Opcode E2: JP PO,nn · Opcode F4: CALL P,nn · Opcode F2: JP P,nn · Opcode DA: JP C,nn

### Sequências 641–650

- **641** — Opcode ED: Prefixo ED · Opcode CB FF: SET 7,A · Converting ZX80 Programs · Character Code 7
- **642** — Opcode CB 00: RLC B · Opcode FD: Prefixo IY · Machine Code (Hewson) · Opcode DD: Prefixo DD
- **643** — Opcode CB 04: RLC H · Character Code 9 · Opcode CB 07: RLC A · Opcode CB 01: RLC C
- **644** — Opcode CB 03: RLC E · Character Code 8 · Opcode CB 02: RLC D · Opcode CB 05: RLC L
- **645** — Opcode CB 10: RL B · Opcode CB 0B: RRC E · Opcode CB 0A: RRC D · Character Code 10
- **646** — Opcode CB 09: RRC C · Opcode CB 0C: RRC H · Opcode CB 08: RRC B · Opcode CB 06: RLC (HL)
- **647** — Opcode CB 15: RL L · Opcode CB 13: RL E · Opcode CB 0F: RRC A · Opcode CB 0E: RRC (HL)
- **648** — Opcode CB 12: RL D · Opcode CB 14: RL H · Opcode CB 11: RL C · Opcode CB 0D: RRC L
- **649** — Opcode CB 1B: RR E · Opcode CB 17: RL A · Opcode CB 1C: RR H · Opcode CB 16: RL (HL)
- **650** — Opcode CB 19: RR C · Opcode CB 1A: RR D · Opcode CB 18: RR B · Opcode CB 1D: RR L

### Sequências 651–660

- **651** — Opcode CB 24: SLA H · Opcode CB 1E: RR (HL) · Opcode CB 20: SLA B · Opcode CB 25: SLA L
- **652** — Opcode CB 23: SLA E · Opcode CB 21: SLA C · Opcode CB 22: SLA D · Opcode CB 1F: RR A
- **653** — Opcode CB 2A: SRA D · Opcode CB 2C: SRA H · Opcode CB 28: SRA B · Opcode CB 26: SLA (HL)
- **654** — Opcode CB 2B: SRA E · Opcode CB 2D: SRA L · Opcode CB 29: SRA C · Opcode CB 27: SLA A
- **655** — Opcode CB 31: SLL C · Opcode CB 2F: SRA A · Opcode CB 33: SLL E · Opcode CB 2E: SRA (HL)
- **656** — Opcode CB 30: SLL B · Opcode CB 35: SLL L · Opcode CB 32: SLL D · Opcode CB 34: SLL H
- **657** — The 'ERR-NR' Variable · The 'FLAGS' Variable · The 'ERR-SP' Variable · The 'RAMTOP' Variable
- **658** — The 'MODE' Variable · The 'PPC' Variable · The 'VERSN' Variable · The 'E-PPC' Variable
- **659** — The 'D-FILE' Variable · The 'DF-CC' Variable · The 'VARS' Variable · The 'DEST' Variable
- **660** — The 'E-LINE' Variable · The 'CH-ADD' Variable · The 'X-PTR' Variable · The 'STKBOT' Variable

### Sequências 661–670

- **661** — The 'STKEND' Variable · The 'BREG' Variable · The 'MEM' Variable · The 'DF-SZ' Variable
- **662** — The 'S-TOP' Variable · The 'LAST-K' Variable · The 'DEBOUNCE' Variable · The 'MARGIN' Variable
- **663** — The 'NXTLIN' Variable · The 'OLDPPC' Variable · The 'FLAGX' Variable · The 'STRLEN' Variable
- **664** — The 'T-ADDR' Variable · The 'SEED' Variable · The 'FRAMES' Variable · The 'COORDS' Variable
- **665** — The 'PR-CC' Variable · The 'S-POSN' Variable · The 'CDFLAG' Variable · The 'PRBUFF' Variable
- **666** — The 'MEMBOT' Variable · The 'RND' Token · The 'INKEY$' Token · The 'PI' Token
- **667** — The 'AT' Token · The 'TAB' Token · The 'CODE' Token · The 'VAL' Token
- **668** — The 'LEN' Token · The 'SIN' Token · The 'COS' Token · The 'TAN' Token
- **669** — The 'ASN' Token · The 'ACS' Token · The 'ATN' Token · The 'LN' Token
- **670** — The 'EXP' Token · The 'INT' Token · The 'SQR' Token · The 'SGN' Token

### Sequências 671–680

- **671** — The 'ABS' Token · The 'PEEK' Token · The 'USR' Token · The 'STR$' Token
- **672** — The 'CHR$' Token · The 'NOT' Token · The 'OR' Token · The 'AND' Token
- **673** — The 'THEN' Token · The 'TO' Token · The 'STEP' Token · The 'LPRINT' Token
- **674** — The 'LLIST' Token · The 'STOP' Token · The 'SLOW' Token · The 'FAST' Token
- **675** — The 'NEW' Token · The 'SCROLL' Token · The 'CONT' Token · The 'DIM' Token
- **676** — The 'REM' Token · The 'FOR' Token · The 'GOTO' Token · The 'GOSUB' Token
- **677** — The 'INPUT' Token · The 'LOAD' Token · The 'LIST' Token · The 'LET' Token
- **678** — The 'PAUSE' Token · The 'NEXT' Token · The 'POKE' Token · The 'PRINT' Token
- **679** — The 'PLOT' Token · The 'RUN' Token · The 'SAVE' Token · The 'RAND' Token
- **680** — The 'IF' Token · The 'CLS' Token · The 'UNPLOT' Token · The 'CLEAR' Token

### Sequências 681–690

- **681** — The 'RETURN' Token · The 'COPY' Token · Character Code 0 · Character Code 11
- **682** — Character Code 12 · Character Code 13 · Character Code 14 · Character Code 15
- **683** — Character Code 16 · Character Code 17 · Character Code 18 · Character Code 19
- **684** — Character Code 20 · Character Code 21 · Character Code 22 · Character Code 23
- **685** — Character Code 24 · Character Code 25 · Character Code 26 · Character Code 27
- **686** — Character Code 28 · Character Code 29 · Character Code 30 · Character Code 31
- **687** — Character Code 32 · Character Code 33 · Character Code 34 · Character Code 35
- **688** — Character Code 36 · Character Code 37 · Character Code 38 · Character Code 39
- **689** — Character Code 40 · Character Code 41 · Character Code 42 · Character Code 43
- **690** — Character Code 44 · Character Code 45 · Character Code 46 · Character Code 47

### Sequências 691–700

- **691** — Character Code 48 · Character Code 49 · Character Code 50 · Character Code 51
- **692** — Character Code 52 · Character Code 53 · Character Code 54 · Character Code 55
- **693** — Character Code 56 · Character Code 57 · Character Code 58 · Character Code 59
- **694** — Character Code 60 · Character Code 61 · Character Code 62 · Character Code 63
- **695** — Inverse Code 139 · Inverse Code 140 · Inverse Code 141 · Inverse Code 142
- **696** — Inverse Code 143 · Inverse Code 144 · Inverse Code 145 · Inverse Code 146
- **697** — Inverse Code 147 · Inverse Code 148 · Inverse Code 149 · Inverse Code 150
- **698** — Inverse Code 151 · Inverse Code 152 · Inverse Code 153 · Inverse Code 154
- **699** — Inverse Code 155 · Inverse Code 156 · Inverse Code 157 · Inverse Code 158
- **700** — Inverse Code 159 · Inverse Code 160 · Inverse Code 161 · Inverse Code 162

### Sequências 701–710

- **701** — Inverse Code 163 · Inverse Code 164 · Inverse Code 165 · Inverse Code 166
- **702** — Inverse Code 167 · Inverse Code 168 · Inverse Code 169 · Inverse Code 170
- **703** — Inverse Code 171 · Inverse Code 172 · Inverse Code 173 · Inverse Code 174
- **704** — Inverse Code 175 · Inverse Code 176 · Inverse Code 177 · Inverse Code 178
- **705** — Inverse Code 179 · Inverse Code 180 · Inverse Code 181 · Inverse Code 182
- **706** — Inverse Code 183 · Inverse Code 184 · Inverse Code 185 · Inverse Code 186
- **707** — Inverse Code 187 · Inverse Code 188 · Inverse Code 189 · Inverse Code 190
- **708** — Inverse Code 191 · Report 0 Section · Report 1 Section · Report 2 Section
- **709** — Report 3 Section · Report 4 Section · Report 5 Section · Report 6 Section
- **710** — Report 7 Section · Report 8 Section · Report 9 Section · Report A Section

### Sequências 711–720

- **711** — Report B Section · Report C Section · Report D Section · Report F Section
- **712** — Control Code 112 · Control Code 113 · Control Code 114 · Control Code 115
- **713** — Control Code 116 · Control Code 117 · Control Code 118 · Control Code 119
- **714** — Control Code 120 · Control Code 121 · Control Code 126 · Control Code 127
- **715** — Graphic Code 1 · Inverse Graphic 129 · Graphic Code 2 · Inverse Graphic 130
- **716** — Graphic Code 3 · Inverse Graphic 131 · Graphic Code 4 · Inverse Graphic 132
- **717** — Graphic Code 5 · Inverse Graphic 133 · Graphic Code 6 · Inverse Graphic 134
- **718** — Graphic Code 7 · Inverse Graphic 135 · Graphic Code 8 · Inverse Graphic 136
- **719** — Graphic Code 9 · Inverse Graphic 137 · Graphic Code 10 · Inverse Graphic 138
- **720** — The '1' Key · The '2' Key · The '3' Key · The '4' Key

### Sequências 721–730

- **721** — The '5' Key · The '6' Key · The '7' Key · The '8' Key
- **722** — The '9' Key · The '0' Key · The 'Q' Key · The 'W' Key
- **723** — The 'E' Key · The 'R' Key · The 'T' Key · The 'Y' Key
- **724** — The 'U' Key · The 'I' Key · The 'O' Key · The 'P' Key
- **725** — The 'A' Key · The 'S' Key · The 'D' Key · The 'F' Key
- **726** — The 'G' Key · The 'H' Key · The 'J' Key · The 'K' Key
- **727** — The 'L' Key · The 'ENTER' Key · The 'Z' Key · The 'X' Key
- **728** — The 'C' Key · The 'V' Key · The 'B' Key · The 'N' Key
- **729** — The 'M' Key · The 'PONTO' Key · Cone Out, Bizzy, Back Soon · Appendix 1: ZX81 Basic in 8K ROM
- **730** — Appendix 2: Glossary of Terms · Appendix 3: Programs for the ZX81 · Appendix 4: Sample Answers to Exercises · Appendix 5: The 16K RAM Pack

### Sequências 731–740

- **731** — The 'Keyboard Scanning' Subroutine · The 'Keyboard Decode' Subroutine · Opcode 00: NOP · Opcode 01: LD BC,NN
- **732** — Opcode 02: LD (BC),A · Opcode 03: INC BC · Opcode 04: INC B · Opcode 05: DEC B
- **733** — Opcode 06: LD B,N · Opcode 07: RLCA · Opcode 08: EX AF,AF · Opcode 09: ADD HL,BC
- **734** — Opcode 0A: LD A,(BC) · Opcode 0B: DEC BC · Opcode 0C: INC C · Opcode 0D: DEC C
- **735** — Opcode 0E: LD C,N · Opcode 0F: RRCA · Opcode 10: DJNZ · Opcode 11: LD DE,NN
- **736** — Opcode 12: LD (DE),A · Opcode 13: INC DE · Opcode 14: INC D · Opcode 15: DEC D
- **737** — Opcode 16: LD D,N · Opcode 17: RLA · Opcode 18: JR · Opcode 19: ADD HL,DE
- **738** — Opcode 1A: LD A,(DE) · Opcode 1B: DEC DE · Opcode 1C: INC E · Opcode 1D: DEC E
- **739** — Opcode 1E: LD E,N · Opcode 1F: RRA · Opcode 20: JR NZ · Opcode 21: LD HL,NN
- **740** — Opcode 22: LD (NN),HL · Opcode 23: INC HL · Opcode 24: INC H · Opcode 25: DEC H

### Sequências 741–750

- **741** — Opcode 26: LD H,N · Opcode 27: DAA · Opcode 28: JR Z · Opcode 29: ADD HL,HL
- **742** — Opcode 2A: LD HL,(NN) · Opcode 2B: DEC HL · Opcode 2C: INC L · Opcode 2D: DEC L
- **743** — Opcode 2E: LD L,N · Opcode 2F: CPL · Opcode 30: JR NC · Opcode 31: LD SP,NN
- **744** — Opcode 32: LD (NN),A · Opcode 33: INC SP · Opcode 34: INC (HL) · Opcode 35: DEC (HL)
- **745** — Opcode 36: LD (HL),N · Opcode 37: SCF · Opcode 38: JR C · Opcode 39: ADD HL,SP
- **746** — Opcode 3A: LD A,(NN) · Opcode 3B: DEC SP · Opcode 3C: INC A · Opcode 3D: DEC A
- **747** — Opcode 3E: LD A,N · Opcode 3F: CCF · Opcode 40: LD B,B · Opcode 41: LD B,C
- **748** — Opcode 42: LD B,D · Opcode 43: LD B,E · Opcode 44: LD B,H · Opcode 45: LD B,L
- **749** — Opcode 46: LD B,(HL) · Opcode 47: LD B,A · Opcode 48: LD C,B · Opcode 49: LD C,C
- **750** — Opcode 4A: LD C,D · Opcode 4B: LD C,E · Opcode 4C: LD C,H · Opcode 4D: LD C,L

### Sequências 751–760

- **751** — Opcode 4E: LD C,(HL) · Opcode 4F: LD C,A · Opcode 50: LD D,B · Opcode 51: LD D,C
- **752** — Opcode 52: LD D,D · Opcode 53: LD D,E · Opcode 54: LD D,H · Opcode 55: LD D,L
- **753** — Opcode 56: LD D,(HL) · Opcode 57: LD D,A · Opcode 58: LD E,B · Opcode 59: LD E,C
- **754** — Opcode 5A: LD E,D · Opcode 5B: LD E,E · Opcode 5C: LD E,H · Opcode 5D: LD E,L
- **755** — Opcode 5E: LD E,(HL) · Opcode 5F: LD E,A · Opcode 60: LD H,B · Opcode 61: LD H,C
- **756** — Opcode 62: LD H,D · Opcode 63: LD H,E · Opcode 64: LD H,H · Opcode 65: LD H,L
- **757** — The 'Err-Nr' Section · The 'Flags' Section · The 'Err-Sp' Section · The 'Ramtop' Section
- **758** — The 'Mode' Section · The 'Ppc' Section · The 'Versn' Section · The 'E-Ppc' Section
- **759** — The 'D-File' Section · The 'Df-Cc' Section · The 'Vars' Section · The 'Dest' Section
- **760** — The 'E-Line' Section · The 'Ch-Add' Section · The 'X-Ptr' Section · The 'Stkbot' Section

### Sequências 761–770

- **761** — The 'Stkend' Section · The 'Berg' Section · The 'Mem' Section · The 'Df-Sz' Section
- **762** — The 'S-Top' Section · The 'Last-K' Section · The 'Debounce' Section · The 'Margin' Section
- **763** — The 'Nxtlin' Section · The 'Oldppc' Section · The 'Flagx' Section · The 'Strlen' Section
- **764** — The 'T-Addr' Section · The 'Seed' Section · The 'Frames' Section · The 'Coords' Section
- **765** — The 'Pr-Cc' Section · The 'S-Posn' Section · The 'Cdflag' Section · The 'Prbuff' Section
- **766** — The 'Membot' Section · The 'Rnd Token' Section · The 'INKEY$ Token' Section · The 'Pi Token' Section
- **767** — The 'At Token' Section · The 'Tab Token' Section · The 'Code Token' Section · The 'Val Token' Section
- **768** — The 'Len Token' Section · The 'Sin Token' Section · The 'Cos Token' Section · The 'Tan Token' Section
- **769** — The 'Asn Token' Section · The 'Acs Token' Section · The 'Atn Token' Section · The 'Ln Token' Section
- **770** — The 'Exp Token' Section · The 'Int Token' Section · The 'Sqr Token' Section · The 'Sgn Token' Section

### Sequências 771–780

- **771** — The 'Abs Token' Section · The 'Peek Token' Section · The 'Usr Token' Section · The 'STR$ Token' Section
- **772** — The 'CHR$ Token' Section · The 'Not Token' Section · The 'Or Token' Section · The 'And Token' Section
- **773** — The 'Then Token' Section · The 'To Token' Section · The 'Step Token' Section · The 'Lprint Token' Section
- **774** — The 'Llist Token' Section · The 'Stop Token' Section · The 'Slow Token' Section · The 'Fast Token' Section
- **775** — The 'New Token' Section · The 'Scroll Token' Section · The 'Cont Token' Section · The 'Dim Token' Section
- **776** — The 'Rem Token' Section · The 'For Token' Section · The 'Goto Token' Section · The 'Gosub Token' Section
- **777** — The 'Input Token' Section · The 'Load Token' Section · The 'List Token' Section · The 'Let Token' Section
- **778** — The 'Pause Token' Section · The 'Next Token' Section · The 'Poke Token' Section · The 'Print Token' Section
- **779** — The 'Plot Token' Section · The 'Run Token' Section · The 'Save Token' Section · The 'Rand Token' Section
- **780** — The 'If Token' Section · The 'Cls Token' Section · The 'Unplot Token' Section · The 'Clear Token' Section

### Sequências 781–790

- **781** — The 'Return Token' Section · The 'Copy Token' Section · The 'Report 0' Section · The 'Report 1' Section
- **782** — The 'Report 2' Section · The 'Report 3' Section · The 'Report 4' Section · The 'Report 5' Section
- **783** — The 'Report 6' Section · The 'Report 7' Section · The 'Report 8' Section · The 'Report 9' Section
- **784** — The 'Report A' Section · The 'Report B' Section · The 'Report C' Section · The 'Report D' Section
- **785** — The 'Letter A Code' Section · The 'Letter B Code' Section · The 'Letter C Code' Section · The 'Letter D Code' Section
- **786** — The 'Letter E Code' Section · The 'Letter F Code' Section · The 'Letter G Code' Section · The 'Letter H Code' Section
- **787** — The 'Letter I Code' Section · The 'Letter J Code' Section · The 'Letter K Code' Section · The 'Letter L Code' Section
- **788** — The 'Letter M Code' Section · The 'Letter N Code' Section · The 'Letter O Code' Section · The 'Letter P Code' Section
- **789** — The 'Letter Q Code' Section · The 'Letter R Code' Section · The 'Letter S Code' Section · The 'Letter T Code' Section
- **790** — The 'Letter U Code' Section · The 'Letter V Code' Section · The 'Letter W Code' Section · The 'Letter X Code' Section

### Sequências 791–800

- **791** — The 'Letter Y Code' Section · The 'Letter Z Code' Section · The 'Digit 0 Code' Section · The 'Digit 1 Code' Section
- **792** — The 'Digit 2 Code' Section · The 'Digit 3 Code' Section · The 'Digit 4 Code' Section · The 'Digit 5 Code' Section
- **793** — The 'Digit 6 Code' Section · The 'Digit 7 Code' Section · The 'Digit 8 Code' Section · The 'Digit 9 Code' Section
- **794** — The 'Space Code' Section · The 'Quote Code' Section · The 'Pound Code' Section · The 'Dollar Code' Section
- **795** — The 'Colon Code' Section · The 'Question Code' Section · The 'Left Bracket Code' Section · The 'Right Bracket Code' Section
- **796** — The 'Greater Code' Section · The 'Less Code' Section · The 'Equals Code' Section · The 'Plus Code' Section
- **797** — The 'Minus Code' Section · The 'Star Code' Section · The 'Slash Code' Section · The 'Semicolon Code' Section
- **798** — The 'Comma Code' Section · The 'Period Code' Section · The 'Setting up the ZX81 Chapter' Section · The 'Telling the Computer Chapter' Section
- **799** — The 'A History Lesson Chapter' Section · The 'Pocket Calculator Chapter' Section · The 'Functions Chapter' Section · The 'Variables Chapter' Section
- **800** — The 'Strings Chapter' Section · The 'Computer Programming Chapter' Section · The 'More Programming Chapter' Section · The 'If Chapter' Section

### Sequências 801–810

- **801** — The 'The Character Set Chapter' Section · The 'Looping Chapter' Section · The 'Slow and Fast Chapter' Section · The 'Subroutines Chapter' Section
- **802** — The 'Making Programs Work Chapter' Section · The 'Tape Storage Chapter' Section · The 'Printing with Frills Chapter' Section · The 'Graphics Chapter' Section
- **803** — The 'Time and Motion Chapter' Section · The 'The ZX81 Printer Chapter' Section · The 'Substrings Chapter' Section · The 'Arrays Chapter' Section
- **804** — The 'Computer Gets Full Chapter' Section · The 'Counting on Fingers Chapter' Section · The 'How Computer Works Chapter' Section · The 'Using Machine Code Chapter' Section
- **805** — The 'Organization of Memory Chapter' Section · The 'System Variables Chapter' Section · The 'Start' Section · The 'Error Restart' Section
- **806** — The 'Print a Character Restart' Section · The 'Collect Character Restart' Section · The 'Collect Next Character' Section · The 'Fp-Calculator Restart' Section
- **807** — The 'End-Calc Subroutine' Section · The 'Make Bc Spaces Restart' Section · The 'Interrupt Restart' Section · The 'Increment Ch-Add' Section
- **808** — The 'Error-2 Routine' Section · The 'Nmi Routine' Section · The 'Prepare for Slow Display' Section · The 'Key Tables' Section
- **809** — The 'Load Save Update' Section · The 'Display Routines' Section · The 'Keyboard Scanning' Section · The 'Set Fast Mode' Section
- **810** — The 'Save Command' Section · The 'Load Command' Section · The 'Program Name' Section · The 'New Command' Section

### Sequências 811–820

- **811** — The 'Ram-Check Routine' Section · The 'Initialisation Routine' Section · The 'Produce the Basic Listing' Section · The 'Copy the Edit-Line' Section
- **812** — The 'Waiting for a Key' Section · The 'Mode Sorting' Section · The 'Add-Char Subroutine' Section · The 'Sorting the Cursor Keys' Section
- **813** — The 'Choosing K v L Mode' Section · The 'Clear-One Subroutine' Section · The 'Cursor Keytable' Section · The 'Cursor Left Routine' Section
- **814** — The 'Cursor Right Routine' Section · The 'Rubout Routine' Section · The 'Left-Edge Subroutine' Section · The 'Cursor Up Routine' Section
- **815** — The 'Function Key Routine' Section · The 'Collect Line Number' Section · The 'Edit Key Routine' Section · The 'Newline Key Routine' Section
- **816** — The 'List Command Routine' Section · The 'Print a Basic Line' Section · The 'Number Subroutine' Section · The 'Keyboard Decode' Section
- **817** — The 'Printing Subroutine' Section · The 'Lprint-Ch Subroutine' Section · The 'Copy Command Routine' Section · The 'Clear Printer Buffer' Section
- **818** — The 'Print At Subroutine' Section · The 'Loc-Addr Subroutine' Section · The 'Expand Tokens' Section · The 'One-Space Subroutine' Section
- **819** — The 'Make-Room Subroutine' Section · The 'Change All Pointers' Section · The 'Line-Addr Subroutine' Section · The 'Compare Line Numbers' Section
- **820** — The 'Next Line or Variable' Section · The 'Difference Subroutine' Section · The 'Line Ends Subroutine' Section · The 'Cls Command Routine' Section

### Sequências 821–830

- **821** — The 'Reclaiming Subroutines' Section · The 'E-Line Number' Section · The 'Report and Line Number' Section · The 'Unstack-Z Subroutine' Section
- **822** — The 'Lprint Command Routine' Section · The 'Print Command Routine' Section · The 'Plot and Unplot' Section · The 'Stk-To-Bc Subroutine' Section
- **823** — The 'Stk-To-A Subroutine' Section · The 'Scroll Command Routine' Section · The 'Syntax Tables' Section · The 'Line Scanning Routine' Section
- **824** — The 'Stop Command Routine' Section · The 'Command Class Table' Section · The 'Check-End Subroutine' Section · The 'Command Class 3' Section
- **825** — The 'Command Class 0' Section · The 'Command Class 5' Section · The 'Command Class 1' Section · The 'Command Class 2' Section
- **826** — The 'Command Class 4' Section · The 'Command Class 6' Section · The 'No-To-Stk Subroutine' Section · The 'Syntax-Z Subroutine' Section
- **827** — The 'If Command Routine' Section · The 'For Command Routine' Section · The 'Next Command Routine' Section · The 'Next-Loop Subroutine' Section
- **828** — The 'Rand Command Routine' Section · The 'Cont Command Routine' Section · The 'Goto Command Routine' Section · The 'Poke Command Routine' Section
- **829** — The 'Find-Int Subroutine' Section · The 'Run Command Routine' Section · The 'Gosub Command Routine' Section · The 'Test-Room Subroutine' Section
- **830** — The 'Return Command Routine' Section · The 'Input Command Routine' Section · The 'Fast Command Routine' Section · The 'Slow Command Routine' Section

### Sequências 831–840

- **831** — The 'Pause Command Routine' Section · The 'Break-1 Subroutine' Section · The 'Debounce Subroutine' Section · The 'Forward References' Section
- **832** — The 'Rst 0028 Literals' Section · The 'Power Operator' Section · The 'Less Equal Operator' Section · The 'Greater Equal Operator' Section
- **833** — The 'Not Equal Operator' Section · The 'Empty String Token' Section · The 'Cursor Up Code' Section · The 'Cursor Down Code' Section
- **834** — The 'Cursor Left Code' Section · The 'Cursor Right Code' Section · The 'Graphics Mode Code' Section · The 'Edit Code' Section
- **835** — The 'Newline Code' Section · The 'Rubout Code' Section · The 'K L Mode Code' Section · The 'Function Mode Code' Section
- **836** — The 'Number Marker Code' Section · The 'Cursor Marker Code' Section · The 'Block Graphic 1' Section · The 'Block Graphic 2' Section
- **837** — The 'Block Graphic 3' Section · The 'Block Graphic 4' Section · The 'Block Graphic 5' Section · The 'Block Graphic 6' Section
- **838** — The 'Block Graphic 7' Section · The 'Block Graphic 8' Section · The 'Block Graphic 9' Section · The 'Block Graphic 10' Section
- **839** — The 'Q Key' Section · The 'W Key' Section · The 'E Key' Section · The 'R Key' Section
- **840** — The 'T Key' Section · The 'Y Key' Section · The 'U Key' Section · The 'I Key' Section

### Sequências 841–850

- **841** — The 'O Key' Section · The 'P Key' Section · The 'A Key' Section · The 'S Key' Section
- **842** — The 'D Key' Section · The 'F Key' Section · The 'G Key' Section · The 'H Key' Section
- **843** — The 'J Key' Section · The 'K Key' Section · The 'L Key' Section · The 'Z Key' Section
- **844** — The 'X Key' Section · The 'C Key' Section · The 'V Key' Section · The 'B Key' Section
- **845** — The 'N Key' Section · The 'M Key' Section · The 'Scanning' Section · The 'Look-Vars' Section
- **846** — The 'Stk-Var' Section · The 'Let Routine' Section · The 'Stk-Fetch' Section · The 'Reserve' Section
- **847** — The 'Clear Routine' Section · The 'X-Temp' Section · The 'Set-Stk-B' Section · The 'Cursor-In' Section
- **848** — The 'Set-Mem' Section · The 'Int-To-Fp' Section · The 'Fp-To-Bc' Section · The 'Fp-To-A' Section
- **849** — The 'Print-Fp' Section · The 'Calculate' Section · The 'Calculator Section' Section · The 'Utility Subroutines' Section
- **850** — The 'Flow Diagram Part B' Section · The 'Z80 Clock' Section · The 'Onboard Ram' Section · The 'Basic Rom' Section

### Sequências 851–856

- **851** — The 'Four Chips' Section · The 'Membrane Keyboard' Section · The 'Text Screen' Section · The 'Plot Graphics' Section
- **852** — The 'Power Supply' Section · The 'Cassette Speed' Section · The 'Ram Expansion' Section · The 'Cpu Maker' Section
- **853** — The 'Launch Year' Section · The 'Kit Price' Section · The 'Assembled Price' Section · The 'Keyboard Matrix' Section
- **854** — The 'Inverse Characters' Section · The 'Graphic Characters' Section · The 'Max Usable Ram' Section · The 'Diodes Keyboard' Section
- **855** — The 'Sockets Left Side' Section · The 'Rom Area' Section · The 'Shadow Rom Area' Section · The 'System Variables Area' Section
- **856** — The 'Program Area' Section · The 'Display File Area' Section · The 'Variables Area' Section · The 'Edit Line Area' Section

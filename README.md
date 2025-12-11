# Catgirl Waterpark

A Sega Genesis/Mega Drive homebrew game demo featuring Lora Lanyard in an action-packed waterpark adventure!

![Title Screen](res/catgirl-title.png)

## 🎮 About

**Catgirl Waterpark** is a spin-off game set in the year 2112 AD in the Twintail peninsula. In this futuristic world, genetic splicing of animal traits into humans is commonplace, resulting in characters with animal ears and tails. The game features action-platforming gameplay inspired by shows like "Takeshi's Castle" and "Wipeout", as well as classic games like "Panic on Funkotron".

## 📖 Story

The game follows **Lora Lanyard**, a catgirl who must navigate through various pool parties and waterpark challenges to reach an exclusive pool party being held on a cruise ship. Along the way, she encounters pool parties in many different areas, each with unique obstacles and challenges.

### Setting
- **Year**: 2112 AD
- **Location**: Twintail Peninsula
- **World**: A future where animal-human genetic splicing is common, creating characters with animal features

## 👥 Characters

### Main Character
- **Lora Lanyard** - The protagonist, a catgirl with cat ears and tail

![Catgirl Sprite](res/catgirl-sprite.png)
![Catgirl Animations](res/Catgirl-sprites-anim.png)

### Supporting Characters
- **Deborah "Debbie" Harding** - Lora's best friend, a bunny girl with white hair, bunny ears and tail
  - Has two sisters:
    - **Hidris** (older sister) - Blueish-greenish hair
    - Younger sister (unnamed) - Purple hair

![Bunnygirl Sprite](res/bunnygirlb-sprite.png)

- **Kaynine** - Lora's main rival, a dog girl with red hair

### Other Characters
- **Wolf Girl** - A character with white hair (graphics and name TBD)
- Additional dog girl characters for the Dog Temple theme area

## 🗺️ Game Areas

The game features at least 5 distinct themed areas:

1. **The Beach** - The starting area
2. **Inlet City** - An old town area that characters consider historic
3. **Jungle Dog Temple** - A temple-themed area with dog-themed challenges
4. **The Waterpark Proper** - The main waterpark area
5. **Hot Springs** (Optional) - A hot spring-like area that may or may not be included
6. **The Cruise Ship** - The final destination, featuring elements from all other areas (pools, waterslides, etc.)

Each area is segmented into multiple parts that players can navigate between, similar to the structure of "Panic on Funkotron".

## 🎯 Gameplay

### Mechanics
- **Squirt Gun Combat** - Limited shots with cooldown mechanics (improved from the Godot version's continuous water stream)
- **Platforming** - Jump and navigate through obstacles
- **Aiming System** - Aim in 8 directions (up, down, left, right, and diagonals)
- **Physics-Based Movement** - Realistic jumping, gravity, and movement

![Aim Sprite](res/aim.png)
![Shoot Sprite](res/shoot.png)
![Jump Sprite](res/jump.png)
![Squirt Gun](res/squirt.png)

### Controls
- **D-Pad** - Move character
- **Button A** - Aim
- **Button B** - Shoot (squirt gun)
- **Button C** - Jump

### Game Structure
The game follows a segmented level structure where:
- Each level has multiple parts players can navigate between
- Players interact with various characters throughout the game
- The goal is to reach the exclusive cruise ship pool party

## 🛠️ Building & Running

### Prerequisites
- Genesis Development Kit (GDK)
- Make utility
- Sega Genesis/Mega Drive emulator (for testing)

### Building
```bash
make -f %GDK%/makefile.gen
```

The compiled ROM will be generated in the `out/` directory as `rom.bin`.

### Running
1. Use a Sega Genesis emulator (Kega Fusion, BlastEm, RetroArch, etc.)
2. Load `out/rom.bin` in your emulator
3. If using RetroArch, select the "Genesis Plus GX" core

## 📁 Project Structure

```
Catgirl/
├── src/           # Source code files
│   └── boot/      # ROM header and boot code
├── res/           # Graphics and sprite resources
├── out/           # Compiled output (ROM and object files)
├── main.c         # Main game loop
├── catgirl1.c     # Player character logic
├── npc.c          # NPC character logic
├── input.c        # Input handling
├── commons.c      # Common game functions
└── intro.c        # Intro screens
```

## 🎨 Graphics

The game features custom pixel art sprites and animations:

![Game Tiles](res/tileset1.png)
![Background Tiles](res/bgtile.png)
![Foreground Tiles](res/fgtile.png)

### Sprite Sheets
- Catgirl character with walking, jumping, aiming, and shooting animations
- Bunnygirl (Debbie) with walking animations
- Various water effects and projectiles
- Environmental tiles and backgrounds

## 🎮 Inspiration

- **Panic on Funkotron** - Main structural inspiration for level segmentation and character interaction
- **Takeshi's Castle** (TV Show) - Obstacle course and challenge inspiration
- **Wipeout** (US TV Show) - Similar obstacle course gameplay elements

## 🚀 Development Status

This is a demo/early build of the game. The full version is planned to include:
- All 5-6 themed areas
- Complete character roster
- Full story progression
- Enhanced gameplay mechanics

A Godot version exists that provides an idea of the intended direction, but this Genesis version features improved squirt gun mechanics with limited shots and cooldowns.

## 📝 Credits

- **Founder**: H.I.K
- **Developer**: Aleriado
- **Engine**: SGDK (Sega Genesis Development Kit)
- **Year**: 2026

![Developer Image](res/hik-dev-image.png)

## 📄 License

This is a homebrew game project. See the repository for license details.

---

**Note**: This is a homebrew game for the Sega Genesis/Mega Drive. Play on original hardware or emulators.


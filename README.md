# ♟️ Chess Game

A two-player chess game written in C with a graphical interface built on [raylib](https://www.raylib.com/). Click a piece, see its legal moves, and play a complete game with the standard rules of chess.

<p align="center">
  <img src="docs/menu.png" alt="Main menu" width="32%">
  <img src="docs/game.png" alt="Game board" width="32%">
  <img src="docs/pause.png" alt="Pause menu" width="32%">
</p>

## Features

- Legal move validation for every piece
- Check detection, with the threatened king highlighted
- Castling, *en passant* and pawn promotion
- Checkmate, stalemate and insufficient-material detection
- Move hints for the selected piece and a live score for each side
- Main menu, pause menu (Resume / Restart / Main Menu / Quit)

## Project structure

```
.
├── FPC.C            # Entry point and raylib interface (menus, rendering, mouse input)
├── Chess_Fcts.c     # Game logic (move rules, check, mate, castling, promotion)
├── Chess__Fcts.h    # Shared structures, constants and prototypes
├── Chess.exe        # Pre-built Windows executable
├── Assets/png/      # Piece images
└── docs/            # Screenshots
```

The game logic (`Chess_Fcts.c`) is independent from the interface (`FPC.C`), which only handles display and mouse input.

## Getting started

### Run (Windows)

Keep the `Assets/` folder next to `Chess.exe`, then launch `Chess.exe`.

### Build from source

Requires a C compiler and [raylib](https://github.com/raysan5/raylib/releases).

```bash
# Windows (MinGW)
gcc FPC.C Chess_Fcts.c -o Chess.exe -lraylib -lopengl32 -lgdi32 -lwinmm -lm

# Linux
gcc FPC.C Chess_Fcts.c -o Chess -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
```

Run the executable from the project root so the `Assets/` folder is found.

### Assets

The game expects these images in `Assets/png/`:
`white_` and `black_` followed by `king`, `queen`, `rook`, `bishop`, `knight`, `pawn` (`.png`), for example `white_king.png`.

## How to play

1. Click **PLAY**.
2. Click a piece to select it; its legal moves are shown on the board.
3. Click a destination square to move. White starts.
4. When a pawn reaches the last rank, click the piece to promote to.
5. Use the pause button (top-right) to resume, restart or quit.

## Author

**Mohamed Adam El Kortil**
[LinkedIn](https://linkedin.com/in/mohamed-adam-el-kortil)

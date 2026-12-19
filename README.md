# Pixel Art Gallery Card

A static Pixel Art Gallery Card built in C++ for the Programming Fundamentals GUI assignment.

## Artwork
**Title:** Sunny Sunflower
**Grid size:** 24 x 24
**Colors used:** 10 (including the background)

## GUI Library
**Raylib** (C++)

## Student Details
- **Name:** Momina Aamir
- **Registration No:** 260201090
- **Section:** CS07A

## Files
- `main.cpp`: source code
- `PixelCard`: compiled executable
- `sunflower.jpeg`: screenshot of the output window
- `README.md`: this file

## Build and Run (macOS)
```
brew install raylib pkg-config
g++ main.cpp -o PixelCard $(pkg-config --cflags --libs raylib)
./PixelCard
```

## Build and Run (Windows)
```
g++ main.cpp -o PixelCard.exe -lraylib -lopengl32 -lgdi32 -lwinmm
PixelCard.exe
```

## How It Works
- The artwork is stored in a 2D integer array, where each number is a color code.
- A switch-based function maps each code to a color.
- Nested loops draw the grid cell by cell with visible cell borders.
- The pixel count for every color is calculated by scanning the 2D array (nothing is hardcoded).
- The window has five bordered boxes: outer frame, header, pixel art canvas, color legend and stats, and footer.

## Concepts Used
Variables, strings, 1D and 2D arrays, loops, if/else, switch and simple functions.

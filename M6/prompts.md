# Pixel Forge — Crossroads at Dusk

## Design card
- **Path:** A — Sprite
- **One sentence:** A quiet tropical crossroads at sunset, with subtle visual hints of guidance, choice, and protection.
- **Colors (name + RGB):**
  - Midnight black: (8, 7, 13)
  - Leaf green: (76, 155, 34)
  - Hibiscus red: (220, 24, 43)
  - Twilight purple: (111, 24, 111)
  - Stone gray: (91, 76, 83)
  - Key gold: (255, 184, 35)
  - Sunset yellow: (255, 211, 55)
  - Sunset orange: (255, 105, 24)
  - Lantern gold: (255, 193, 55)
  - Straw tan: (190, 128, 70)
  - Dice cream: (239, 224, 202)
- **Numbers that matter:** 16 columns × 16 rows; each grid cell becomes 20 × 20 pixels; final image is 320 × 320; PPM maximum color value is 255.
- **Grid key:** `.` background, `G` leaves, `R` red accents, `P` sky, `S` stone path, `K` key, `Y` sunset, `O` orange glow, `L` lantern, `H` hat, `D` dice.

## Prompt 1 — Build the pixel image
**Prompt:** Create a C++17 program named `ppm_generator.cpp`. Use an array of 16 strings for a 16-by-16 pixel-art design. Each grid character represents one color. Make each grid cell 20 by 20 pixels so the final P3 PPM image is 320 by 320. Use `ofstream`, two nested `for` loops in `main`, and a `pixelColor(int x, int y, int &r, int &g, int &b)` function. Keep color decisions inside `pixelColor`. Include the design grid and RGB color mapping. Compile cleanly with `g++ -std=c++17 -Wall -Wextra`.
**Result:** The program compiled and created `output.ppm` with a 320 × 320 P3 header.
**Next change:** Test a deliberate channel-order error and compare the result.

## Stage 3 — Break it on purpose
- **Break selected:** Channel shuffle — write the channels in the order `b r g` instead of `r g b`.
- **Prediction:** The picture's colors will change because each pixel's blue value will be written as red, red as green, and green as blue. The shapes should remain in the same places.
- **What happened:** The image kept the same layout, but the colors looked different because the RGB channels were placed in the wrong order.
- **Repair:** Restore the output order to `r g b`. The final `ppm_generator.cpp` is repaired, and `output.ppm` is the good image. `glitch.ppm` preserves the channel-shuffle result.

## Reflection
- **What did you make?** I made a pixel-art crossroads at dusk, using a sunset, stone path, lantern, key, hat, dice, and tropical details to suggest guidance and choices without showing a literal religious figure.
- **What did the AI get wrong?** The first draft of the grid included rows with the wrong number of characters. I checked the grid and corrected it so every row contains exactly 16 characters.
- **Which line did you study the longest?** I studied the line that converts the pixel coordinates into a grid position: `int row = y / CELL_SIZE;` and `int col = x / CELL_SIZE;`. Those calculations let each group of 20 × 20 output pixels use one character from the 16 × 16 design.

| **Mode**         | **What it does**                                                   |
| ---------------- | ------------------------------------------------------------------ |
| DIRECT_RENDERING | Draws straight to the window (the standard way of drawing)         |
| FIT_ASPECT_RATIO | Keeps the shape, but adds black bars                               |
| STRETCH_TO_FILL  | Fills the window, but can distort the frame                        |
| FILL_AND_CROP    | Fills the window and keeps the picture's shape, but cuts off edges |
| INTEGER_SCALING  | Whole-number scale, keeps pixels sharp (good for pixel art games)  |

Use `tdgm::display::GetScaledMousePosition()` instead of `GetMousePosition()` for anything inside the scaled game.

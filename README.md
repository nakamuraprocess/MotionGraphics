# MotionGraphics

A Patatap-style motion graphics app made with [openFrameworks](https://openframeworks.cc/) and [ofxMotion](https://github.com/nakamuraprocess/ofxMotion).

Click anywhere or press a key, and one of 26 animations plays. Every animation is built with the motions of ofxMotion, combining movement, rotation, physics and color changes.

## Prerequisites

* openFrameworks v0.12.1 (`of_v0.12.1_vs_64_release`)
* Visual Studio 2022 (Platform Toolset v143)
* Windows 64-bit

## Dependencies

* [ofxMotion](https://github.com/nakamuraprocess/ofxMotion)
* [ofxEasing](https://github.com/arturoc/ofxEasing)

## Installation

1. Clone ofxMotion and ofxEasing into the `addons` folder of openFrameworks.

   ```bash
   cd of_v0.12.1_vs_64_release/addons
   git clone https://github.com/nakamuraprocess/ofxMotion.git
   git clone https://github.com/arturoc/ofxEasing.git
   ```

2. Clone this repository into `apps/myApps`.

   ```bash
   cd of_v0.12.1_vs_64_release/apps/myApps
   git clone https://github.com/nakamuraprocess/MotionGraphics.git
   ```

3. Open `MotionGraphics.sln` in Visual Studio and build. If the project does not build, regenerate it with the Project Generator (`addons.make` lists the addons).

## Controls

| Input | Action |
| --- | --- |
| Click | Plays a random animation at the clicked position |
| `Q` - `P`, `A` - `L`, `Z` - `M` (see below) | Plays the animation assigned to the key at a random position |
| `Space` | Changes the background color |

The background color also changes now and then when an animation plays.

## Animations

### 2D

| Key | Name | Motions | Description |
| --- | --- | --- | --- |
| `Q` | burst | MoveRadial, FadeInFadeOut | Circles flying out in all directions |
| `W` | pop | Scale, FadeInFadeOut | A circle that pops up and fades away |
| `E` | orbit | MoveCircle, FadeInFadeOut | Triangles orbiting around the position |
| `R` | train | MoveLinear | A row of squares running across the screen |
| `T` | propeller | Rotate, FadeInFadeOut | Bars spinning like a propeller |
| `Y` | bounceRow | Bounce, FadeInFadeOut | A row of bouncing circles |
| `U` | confetti | Parallel (MoveLinear + Rotate + Scale), FadeInFadeOut | Small rectangles scattering while spinning and shrinking |
| `I` | curves | MoveCurve, FadeInFadeOut | Circles flying to random points along curves |
| `O` | curtain | MoveLinear | A full-screen color panel sweeping across the screen |
| `P` | spiral | MoveRadial, FadeInFadeOut | Circles appearing one after another along a spiral |
| `A` | rain | MoveLinear | Thin lines falling from the top |
| `S` | fireflies | SineWaveNoise, FadeInFadeOut | Small circles wandering around like fireflies |

### 3D

| Key | Name | Motions | Description |
| --- | --- | --- | --- |
| `D` | tunnel | Parallel (MoveLinear + Spin), FadeInFadeOut | Boxes flying out of the depth toward the viewer |
| `F` | explode3d | Parallel (MoveLinear + Spin), FadeInFadeOut | Boxes, spheres and cones exploding in all 3D directions |
| `G` | ring3d | Parallel (MoveLinear), FadeInFadeOut | Spheres gathering from the depth into a ring |
| `H` | sink | Parallel (MoveLinear + Spin), FadeInFadeOut | A grid of cubes sinking into the depth |
| `M` | tornado | Parallel (Helix + Spin + Scale), FadeInFadeOut | Boxes rising in a widening spiral like a tornado |

### Physics, deformation and color

| Key | Name | Motions | Description |
| --- | --- | --- | --- |
| `J` | fountain | Projectile, FadeInFadeOut | Circles shooting up and falling down with gravity |
| `K` | pendulums | Oscillate, FadeInFadeOut | A row of bars swinging like pendulums |
| `L` | springs | Spring, FadeInFadeOut | Circles jumping out and settling with a spring |
| `Z` | jelly | Shake, Flash | A big square that wobbles and flashes white |
| `X` | snake | Path, MultiGradation | A chain of rectangles following a smooth path, changing color |
| `C` | cards | Flip, Blink | Cards flipping over one after another, then blinking out |
| `V` | satellites | Orbit, Pulse | Circles revolving around the position, pulsing in white |
| `B` | rainbowRing | MoveRadial, HueCycle | A ring of circles spreading out in rainbow colors |
| `N` | neon | Skew, Flicker | Bars slanting and flickering like a broken neon sign |

## How it works

* One click or key press creates an `Effect`, a group of `ofxMotion2D` / `ofxMotion3D` instances.
* Each motion is created with `setup(now, ...)` and started right away with `start*()`.
* The app keeps its own clock (`now += 1 / fps`), so the animations play at the same speed in every run.
* When `isAlive()` of a motion becomes `false`, the motion is removed. An effect is removed when it has no motions left.
* 3D shapes are drawn by `ofxMotion3D::draw()` with a draw mode (`BOX`, `SPHERE`, `CONE`). Spinning is added with `Parallel` (for example `MoveLinear` + `Spin`).

## License

MIT License. See [LICENSE](LICENSE).

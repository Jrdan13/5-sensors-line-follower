# 5-Sensor Line Follower

**Contributors:** Fiyinfoluwa Ajepe and Jordan Tcheutchoua Fogang.

Arduino Uno + L298N differential-drive line follower. Firmware variants:
- `firmware/line_follower_left_priority.ino`
- `firmware/line_follower_right_priority.ino`

| Function | Arduino pin |
|---|---|
| Left motor ENA / IN1 / IN2 | 5 / 7 / 8 |
| Right motor ENB / IN3 / IN4 | 6 / 9 / 10 |
| S1 far-left, S2 left, S3 centre, S4 right, S5 far-right | A4, A3, A2, A1, A0 |

## Sensor-interface warning
The archived sketches use `analogRead()` and thresholds 570/500, so they assume analog-output sensors. If the installed modules expose only D0, GND and VCC, their output is digital (black=HIGH/1, white=LOW/0) and these exact sketches are not directly compatible; use `digitalRead()` or analog-output modules.

## Controller
The code estimates lateral position from a weighted centroid, applies a fork-selection heuristic (leftmost or rightmost separated black-sensor group), then selects straight/curve/sharp-turn PID gains and speed. Fork selection is local pattern recognition, not route planning; wide or continuous black regions can remain ambiguous.

## Presentation
French Beamer source: `docs/presentation.tex`. Put the original logos, photos and demonstration video in `media/`. Those original assets were not available during this initial upload.

Compile: `cd docs && pdflatex presentation.tex && pdflatex presentation.tex`.

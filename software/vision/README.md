<div align="center">

# Vision: Ball Tracking

**Ball Balancing Robot · C++ · OpenCV**

[← Back to the software](../README.md) · [← Back to the project](../../README.md)

</div>

---

## Role

The vision program measures the position of the ball on the top plate. That position is the input of the PID loop, which tilts the plate to bring the ball back to the centre (see the [control architecture](../README.md#architecture)).

It runs on a computer, not on the Arduino Uno: the Uno has 2 KB of RAM and cannot process camera images.

---

## Current Status

| Step | State |
|---|---|
| Camera capture and live display | Done |
| Ball detection | Not started |
| Pixel to plate coordinates | Not started |
| Sending the position to the Arduino | Not started |

For now, the program opens the default camera and shows the live feed in a window.

---

## Requirements

- A C++17 compiler (Clang on macOS)
- [CMake](https://cmake.org) 3.20 or later
- [OpenCV](https://opencv.org): on macOS, `brew install opencv`
- A camera (the built-in webcam works for testing)

---

## Build and Run

From `software/vision/`:

```bash
cmake -S . -B build      # configure (once, or after editing CMakeLists.txt)
cmake --build build      # compile
./build/vision           # run
```

Press any key in the video window to quit. On the first run, macOS asks for permission to use the camera.

---

## Structure

```
vision/
├── CMakeLists.txt   # build configuration, links OpenCV
└── main.cpp         # camera capture loop
```

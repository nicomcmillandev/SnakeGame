# Terminal-Based Snake Game 🐍

A real-time, classic arcade Snake game built entirely in C++ that runs directly in the Linux/macOS terminal. 

Unlike standard console applications that require the user to press `Enter` for every input, this project utilizes POSIX system calls to hijack standard terminal buffering, allowing for raw, zero-latency keyboard input and a smooth, continuous game loop.

## ✨ Features
* **Non-Blocking I/O:** Custom `kbhit()` implementation utilizing `<termios.h>` and `ioctl` to process asynchronous keystrokes without halting program execution.
* **Precise Frame Timing:** Managed game loops and consistent refresh rates using `<thread>` and `<chrono>`.
* **Hardware-Seeded RNG:** Unpredictable apple spawning generated via a hardware-seeded Mersenne Twister (`std::mt19937`).
* **Dynamic Grid Rendering:** Real-time 2D vector grid updates and collision detection handled directly in the console.

## 🚀 How to Build and Run
*Note: Because this project uses `<termios.h>` and POSIX commands, it is designed for Linux/Unix environments (including macOS).*

1. Clone the repository:
   ```bash
   git clone [https://github.com/nicomcmillandev/Terminal-Snake.git](https://github.com/nicomcmillandev/Terminal-Snake.git)
   cd Terminal-Snake
2. Compile the code using g++ (or your preferred C++ compiler):
   ```bash
   g++ main.cpp -o snake
3. Run the executable:
  ```bash 
  ./snake
```
Controls: W (Up), A (Left), S (Down), D (Right).

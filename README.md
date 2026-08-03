# CHIP-8 Emulator

A CHIP-8 emulator and interpreter built from scratch in modern C++. It utilizes the SDL2 multimedia library to handle hardware windowing, 60 Hz display rendering, keyboard input polling, and square wave audio tone synthesis.

### Features
- **Complete Instruction Set:** Full implementation of all 35 CHIP-8 opcodes, including arithmetic, logical shifts, jumps, subroutine calls, random number generation, and sprite rendering.
- **Hardware Timers:** 60 Hz decrement logic for both delay and sound timers.
- **Audio Synthesis:** Real-time 441 Hz square wave audio generation triggered by the sound timer.
- **Graphics Rendering:** Scaled 64x32 monochrome display buffer rendering via hardware-accelerated SDL2 streaming textures.
- **Input Mapping:** 16-key hexadecimal keypad mapped directly to a standard QWERTY keyboard layout.
- **Test Suite Verification:** Passes standard community test suites, especially the Timendus test suite.

## Setup and Running

### Option 1: Quick Start by Downloading the Emulator (For Users)
If you want to run the emulator without installing C++ compilers or CMake:
1. Download the latest release from the **Releases** tab on GitHub.
2. Extract the ZIP archive to a folder on your computer.
3. Open terminal (PowerShell or Command Prompt) inside the extracted directory and run:
   ```powershell
   .\chip-8-emulator.exe programs/2-ibm-logo.ch8
   ```

### Option 2: Building the Emulator from Code

#### Prerequisites
- [MinGW-w64 C++17 Compiler (via MSYS2)](https://www.msys2.org/)
- [CMake (v3.16 or higher)](https://cmake.org/download/)
- [SDL2 Development Library](https://github.com/libsdl-org/SDL/releases)

#### Cloning and Building the Project
1. Clone the repository to your local machine:
   ```bash
   git clone https://github.com/OwaisAhmedKhan64/chip-8-emulator.git
   cd chip-8-emulator
   ```
2. Generate the build configuration files:
   ```bash
   cmake -B build -G "MinGW Makefiles"
   ```
3. Compile the executable binary:
   ```bash
   cmake --build build
   ```

#### Running the Compiled Binary
Run the generated executable from your terminal by passing a programs file path (an example is given below):
```powershell
.\build\chip-8-emulator.exe programs/2-ibm-logo.ch8
```

## Key Mappings

The 16-key hexadecimal CHIP-8 keypad is mapped to the left side of a standard QWERTY keyboard:

| CHIP-8 Keypad | QWERTY Keyboard |
| :---: | :---: |
| **1** **2** **3** **C** | **1** **2** **3** **4** |
| **4** **5** **6** **D** | **Q** **W** **E** **R** |
| **7** **8** **9** **E** | **A** **S** **D** **F** |
| **A** **0** **B** **F** | **Z** **X** **C** **V** |

Press **ESC** at any time to exit the emulator.

## Test Screenshots

### CHIP-8 Logo Test
![CHIP-8 Logo Test](<docs/test_result_[1-chip8-logo.ch8].png>)

### IBM Logo Test
![IBM Logo Test](<docs/test_result_[2-ibm-logo.ch8].png>)

### Corax+ Opcode Test
![Corax+ Opcode Test](<docs/test_result_[3-corax+.ch8].png>)

### Timendus Flags Test
![Timendus Flags Test](<docs/test_result_[4-flags.ch8].png>)

### Timendus Quirks Test
![Timendus Quirks Test](<docs/test_result_[5-quirks.ch8].png>)

### Timendus Keypad Test
![Timendus Keypad Test](<docs/test_result_[6-keypad.ch8].png>)

### Timendus Beep Sound Test
![Timendus Beep Sound Test](<docs/test_result_[7-beep.ch8].png>)

## References
- [Timendus CHIP-8 Test Suite](https://github.com/Timendus/chip8-test-suite) - Diagnostic test programs for verifying opcode execution, flags, and hardware quirks. You can download the test programs from this repository.
- [Tobias V. Langhoff's CHIP-8 Guide](https://tobiasvl.github.io/blog/write-a-chip-8-emulator) - Comprehensive technical guide on CHIP-8 instructions and hardware specifications.
- [Austin Morlan's CHIP-8 Article](https://austinmorlan.com/posts/chip8_emulator) - Detailed article on building a C++ CHIP-8 emulator architecture.
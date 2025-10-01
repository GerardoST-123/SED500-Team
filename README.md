# ANASIM - Analog Circuit Simulator (Assignment 1)

## Build

### macOS (Clang)
```
clang++ -std=c++17 \
  AnalogCircuitMain.cpp AnalogCircuit.cpp \
  -framework OpenGL -framework GLUT \
  -o anasim
```

### Linux (GCC)
```
g++ -std=c++17 \
  AnalogCircuitMain.cpp AnalogCircuit.cpp \
  -lGL -lGLU -lglut \
  -o anasim
```

### Windows (MSVC)
- Install freeglut via NuGet (nupengl.core) per assignment notes.
- Add `opengl32.lib`, `glu32.lib`, and GLUT/freeglut libs to the linker.
- Build the Visual Studio solution/project accordingly.

## Run
```
./anasim
```
Enter window width, height, and scaling factor at prompts. Output data is saved to `RLC.dat`.

## Notes
- Includes are guarded to support Windows, macOS, and Linux.
- Data columns: I, then voltages for C1, L1, R1.
- Timestep, tolerance, and plotting scale are defined in `AnalogCircuit.h`.

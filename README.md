# ANASIM - Analog Circuit Simulator (Assignment 1)

## Build


### Windows (MSVC)
- Install freeglut via NuGet (nupengl.core) per assignment notes.
- Add `opengl32.lib`, `glu32.lib`, and GLUT/freeglut libs to the linker.
- Build the Visual Studio solution/project accordingly.

## Run
```
Use Build -> Build Solution
Then, Debug -> Start without Debugging / Start with Debugging
Enter window width, height, and scaling factor at prompts. Output data is saved to `RLC.dat`.
```

## Notes
- Includes are guarded to support Windows.
- Scaling factor less that 1.2 may not fully display the values as the lines go out of visible frame
- Data columns: I, then voltages for C1, L1, R1.
- Timestep, tolerance, and plotting scale are defined in `AnalogCircuit.h`.

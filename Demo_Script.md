# ANASIM Prototype Demo Script - October 9th

## Pre-Demo Setup (2 minutes)
1. **Open Terminal** and navigate to project folder
2. **Open GitHub repository** in browser
3. **Have Prototype_Presentation.md ready** on screen
4. **Ensure anasim binary is built** and ready

---

## Demo Flow (8-10 minutes)

### 1. Introduction (1 minute)
> "Good morning! We're presenting ANASIM, our Analog Circuit Simulator prototype. We've completed all requirements ahead of schedule and are ready to demonstrate our working RLC circuit simulation."

### 2. Project Overview (2 minutes)
**Show Prototype_Presentation.md**
- **Timeline**: "We completed the prototype 2 weeks early"
- **Cost**: "$3,000 total at $50/hour - 60 hours of development"
- **Architecture**: "Heuristic cost function with Euler method components"

### 3. Live Code Demo (4 minutes)
```bash
# Show build process
clang++ -std=c++17 AnalogCircuitMain.cpp AnalogCircuit.cpp \
  -framework OpenGL -framework GLUT -o anasim -DGL_SILENCE_DEPRECATION

# Run simulation
./anasim 1000 500 1.2
```

**Point out in the window:**
- "Black axes and tick marks"
- "Black source voltage trace - sine wave then zero"
- "Green capacitor trace, blue inductor, red resistor"
- "Damped oscillations showing RLC circuit behavior"

### 4. Data Validation (2 minutes)
```bash
# Show output file
ls -la RLC.dat
head -10 RLC.dat
```

**Explain:**
- "100,000+ simulation points"
- "Current and voltage data for each component"
- "KVL verification - sum equals source voltage"

### 5. Code Walkthrough (2 minutes)
**Show key files:**
- `AnalogCircuit.cpp` - "Cost function implementation"
- `Component.h` - "Abstract base class"
- `Resistor.h`, `Inductor.h`, `Capacitor.h` - "Euler method equations"

### 6. Cross-Platform Demo (1 minute)
**Show README.md:**
- "Works on macOS, Linux, Windows"
- "Simple build commands for each platform"
- "Team can clone and build immediately"

---

## Backup Plan (if demo fails)

### Screenshots Ready
- ANASIM window with simulation traces
- Terminal output showing successful build
- RLC.dat file contents
- GitHub repository page

### Key Talking Points
1. "All components implemented and tested"
2. "OpenGL visualization working"
3. "Cost function converging properly"
4. "Data export functional"
5. "Ready for final submission October 26th"

---

## Q&A Preparation

### Expected Questions & Answers

**Q: How does the cost function work?**
A: "It iteratively guesses current until KVL is satisfied - sum of component voltages equals applied voltage within tolerance."

**Q: Why use Euler method?**
A: "Simple first-order integration suitable for real-time simulation. Can be upgraded to RK4 in future versions."

**Q: What about numerical stability?**
A: "Configurable timestep and tolerance. We validate KVL and check for convergence."

**Q: How do you handle different platforms?**
A: "Conditional includes for OpenGL/GLUT. Tested builds on macOS, Linux, and Windows."

**Q: What's next for version 2.0?**
A: "Newton-Raphson solver, adaptive timestep, more components, better graphics library."

---

## Demo Checklist

### Before Demo
- [ ] anasim binary built and tested
- [ ] GitHub repository accessible
- [ ] Prototype_Presentation.md ready
- [ ] Terminal window prepared
- [ ] Screenshots as backup

### During Demo
- [ ] Show timeline and cost estimate
- [ ] Build and run simulation
- [ ] Point out visual elements
- [ ] Show data file output
- [ ] Walk through key code sections
- [ ] Demonstrate cross-platform support

### After Demo
- [ ] Answer questions confidently
- [ ] Mention team collaboration via GitHub
- [ ] Confirm October 26th final submission ready
- [ ] Offer to share repository access

---

## Success Metrics
✅ **Working simulation** - RLC circuit with damped oscillations  
✅ **Visual output** - OpenGL window with colored traces  
✅ **Data export** - RLC.dat with simulation results  
✅ **Code quality** - Documented, modular, cross-platform  
✅ **Project management** - Timeline, cost, QA plan complete  

**Result**: **PROTOTYPE READY FOR OCTOBER 9TH DEADLINE** 🎉

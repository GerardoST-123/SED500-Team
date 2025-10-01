## Answers to Assignment Questions

### 1) Faster/more efficient methods than Euler in this context
- Midpoint (RK2) or Heun's method: better accuracy for similar cost.
- Classical Runge–Kutta (RK4): larger stable step for smooth dynamics.
- Semi-implicit (Symplectic) Euler for RLC: improved energy behavior in oscillatory systems.
- Adaptive step size (e.g., RK45): reduce steps during slow transients.
- Newton–Raphson within each timestep for implicit updates (especially with nonlinearity).

### 2) Adding intelligence (learning) to the cost function
- Learn a current predictor g(I_prev, V_prev, V_now) -> I_guess using linear regression or a small MLP from recent history; use this as the initial guess for the iterative loop.
- Online adaptation: update model parameters after each step using the observed correction (I_true - I_guess).
- Momentum/line-search: carry forward step direction/size (alpha) from prior timesteps; Nesterov-like acceleration.
- Curvature estimate: approximate dVsum/dI via finite difference to take a Newton step I := I - (J / dJdI).

### 3) Completely different cost function approach
- Direct discrete-time update (component forms):
  - L: v_L = L (i_n - i_{n-1})/dt
  - C: v_C[n] = v_C[n-1] + (i_n dt)/C
  - R: v_R = i_n R
  Sum to source v_s[n] -> solve linear equation for i_n:
  i_n (R + L/dt + dt/C) + (v_C[n-1] - (L/dt) i_{n-1}) = v_s[n]
  => i_n = (v_s[n] - v_C[n-1] + (L/dt) i_{n-1}) / (R + L/dt + dt/C)
  Then update v_C[n]. This avoids iterative search entirely for linear RLC.

### 4) Suggested design/implementation improvements
- Decouple rendering from simulation; push samples into a ring buffer and render at vsync.
- Remove globals (windowWidth, etc.) into a config/state object; avoid hidden coupling.
- Abstract plotting (axes, ticks, traces) into a small renderer class; enable off-screen PNG export.
- Replace GLUT with GLFW + modern OpenGL or a lightweight plotting lib (e.g., ImPlot/SDL) for portability.
- Add unit tests for components and step responses; CI with cross-platform builds.
- Parameterizable timestep, tolerance, and component values via CLI/config file.

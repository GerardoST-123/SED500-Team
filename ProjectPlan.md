## ANASIM Project Plan (Assignment 1)

### Team
- Names: <fill team member 1>, <fill team member 2> (<fill member 3>)
- Roles: Development, Graphics/Integration, QA/Documentation (rotate as needed)

### Scope
- Implement RLC analog circuit simulator with plotting of source and component voltages.
- Provide component classes (R, L, C), cost-function simulation loop, on-screen plotting, and data export.
- Deliver project plan, prototype, final build, and answers to questions.

### Assumptions
- Desktop app using C++ and OpenGL/GLUT.
- Single series RLC with sinusoidal then zero input as provided.
- Rate: $50 per person-hour.

### Milestones & Schedule
- 09/25–09/28: Environment setup, compile baseline, complete component classes, run loop skeleton.
- 09/29–10/02: Graphics (axes, scaling, legend, plotting), file output, cleanup.
- 10/03–10/06: QA pass, performance checks, cross-platform fixes, draft docs.
- 10/07–10/09: Prototype ready; submit project plan and prototype.
- 10/10–10/20: Refinements, code comments, finalize answers.
- 10/21–10/24: Buffer, integration, final QA, packaging.
- 10/26: Final submission.

### Effort & Cost Estimate
- Development: 20 hours
  - Components, cost function integration, simulation loop, output.
- Graphics: 12 hours
  - Axes, scaling, legends, plotting, polish.
- Cross-platform/build: 6 hours
  - Includes, build flags, small fixes.
- QA/Testing: 10 hours
  - Unit checks of voltages, step response sanity, numerical stability.
- Documentation: 6 hours
  - Plan, README, answers, code comments.
- Contingency: 6 hours

Total effort: ~60 hours (team). Cost: 60 × $50 = $3,000.

### Risks & Mitigations
- OpenGL/GLUT availability on macOS/Windows -> provide alt includes, simple build flags.
- Numerical instability with large dt -> configurable timestep, tolerance, sanity checks.
- Performance with dense plotting -> point drawing only; optional decimation if needed.
- Team availability -> early prototype by 10/09; buffer week.

### Quality Assurance Plan
- Coding standards: clear names, minimal globals, RAII for resources, header docs.
- Static checks: warnings enabled; compile on at least one Windows and one macOS host.
- Functional tests:
  - R only: V = I·R match within tolerance.
  - L only: voltage spikes at current changes consistent with L·di/dt.
  - C only: integrated voltage tracks i·dt/C; step response shape.
  - RLC: sinus input: phase/attenuation qualitative sanity; zero input decay.
- Numerical validation:
  - Compare Euler vs smaller dt results; expect convergence trend.
  - Clamp/reset alpha fallback in heuristic loop.
- Regression: save RLC.dat snapshots; quick visual compare.

### Deliverables
- Source code, `RLC.dat`, `ProjectPlan.md`, `Answers.md`, `README.md`.
- Prototype by Oct 9 with basic plotting and output.

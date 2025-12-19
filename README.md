\# Relativistic Ray Tracing Around a Black Hole (C / OpenGL)



A real-time 2D visualization of \*\*light bending around a Schwarzschild black hole\*\*, implemented in \*\*C using OpenGL (GLFW + GLAD)\*\*.  

The simulation numerically integrates \*\*null geodesics\*\* under general relativity and renders gravitational lensing effects interactively.



This project was developed  with a focus on physics-based modeling, numerical methods, and real-time rendering.



---



\## 📸 Preview



!\[Relativistic Black Hole Ray Tracing](screenshots/blackhole\_sim.png)





\## ✨ Features



\- \*\*Relativistic light propagation\*\*

&nbsp; - Numerical integration of null geodesics in a Schwarzschild spacetime

&nbsp; - Uses both \*\*explicit integration\*\* and \*\*adaptive Runge–Kutta (RK4)\*\* methods

\- \*\*Physically meaningful parameters\*\*

&nbsp; - Real Schwarzschild radius:  

&nbsp;   \\\[

&nbsp;   r\_s = \\frac{2GM}{c^2}

&nbsp;   \\]

&nbsp; - Adjustable black hole mass (in kg)

\- \*\*Interactive real-time visualization\*\*

&nbsp; - Dynamic ray emission and trajectory tracking

&nbsp; - Accretion disk glow and photon ring approximation

\- \*\*User controls\*\*

&nbsp; - Change black hole mass

&nbsp; - Adjust Schwarzschild scale

&nbsp; - Zoom in/out by modifying ray density

\- \*\*Performance-aware\*\*

&nbsp; - Adaptive timestep near the event horizon

&nbsp; - Path history buffering for smooth rendering



---



\## 🎮 Controls



| Key | Action |

|----|-------|

| ↑ / ↓ | Increase / Decrease black hole mass |

| ← / → | Decrease / Increase Schwarzschild scale |

| Z / S | Zoom in / out (ray density) |

| ESC | Exit |



The window title displays the current mass, scale, and zoom level in real time.



---



\## 🧠 Physics Model



\- Black hole modeled as a \*\*non-rotating Schwarzschild black hole\*\*

\- Light rays are treated as \*\*massless particles\*\*

\- Ray trajectories are computed in polar coordinates \\((r, \\phi)\\)

\- Governing equations:

&nbsp; - Radial and angular evolution derived from the Schwarzschild metric

&nbsp; - Integrated numerically using RK4 for stability near the event horizon

\- Rays crossing the Schwarzschild radius are terminated



> ⚠️ This is a \*\*visual and educational simulation\*\*, not a full GR ray tracer (no Kerr metric, no redshift, no 3D).



---



\## 🛠️ Tech Stack



\- \*\*Language:\*\* C

\- \*\*Graphics:\*\* OpenGL (compatibility profile)

\- \*\*Windowing:\*\* GLFW

\- \*\*Loading:\*\* GLAD

\- \*\*Math:\*\* Custom vector + numerical integration



---



\## 🚀 Build \& Run



\### Dependencies

\- GLFW

\- GLAD

\- OpenGL

\- C compiler (GCC / Clang)



\### Example (Linux / macOS)

```bash

gcc main.c -lglfw -lGL -lm -ldl -o blackhole\_sim

./blackhole\_sim


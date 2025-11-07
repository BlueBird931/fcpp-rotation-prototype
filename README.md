# FCPP Rotation Prototype

This repository contains a C++ simulation prototype for rigid body rotation, developed as part of a thesis project.

The objective of this work is to serve as an exploratory study and reference for a potential future integration of rotational dynamics within the [FCPP (FieldCalc++)](https://fcpp.github.io/) aggregate programming framework.

## Theoretical Background

The implementation is based on the fundamental concepts presented in the [course notes "An Introduction to Physically Based Modeling: Rigid Body Simulation"](https://www.cs.cmu.edu/~baraff/sigcourse/notesd1.pdf) by David Baraff (Carnegie Mellon University).

## Features and Implementation Details

* **Object-Oriented Design:** The simulation is built around a central `body` class, which encapsulates the rigid body's state (constants and variables) and dynamics.
* **Quaternion-Based Rotation:** Orientation is managed using **unit quaternions** to avoid "Gimbal Lock" (common with Euler angles) and to minimize numerical drift (a problem with rotation matrices).
* **Numerical Integration:** Uses a simple **Forward Euler** integrator to solve the equations of motion.
    * *(Note: As an exploratory prototype, this method highlights the problem of numerical drift, as discussed in the thesis, for a future implementation it is highly recommended to use a different integration method).*
* **Helper Functions:** Includes methods to calculate inertia tensors (`Ibody`) for simple shapes (spheres and boxes).

## How to Compile and Run

The project is written in C++ and uses CMake for building.

```bash
# Clone the repository
git clone [https://github.com/your-username/fcpp-rotation-prototype.git](https://github.com/your-username/fcpp-rotation-prototype.git)
cd fcpp-rotation-prototype

# Create the build directory
mkdir build
cd build

# Configure and build
cmake --build .

# Run the prototype executable
.\Debug\rotation_test.exe
```
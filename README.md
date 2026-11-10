# Marker-Based Grid Localization Robot

An autonomous robot that navigates a grid using infrared (IR) sensor-based markers for precise localization and correction. Built with Arduino Uno and controlled via an L298N motor driver.

## Working Principle

The working principle of the **Marker-Based Grid Localization Robot** is rooted in a hybrid of open-loop and closed-loop control strategies to enable precise navigation across a grid-like surface. The robot operates autonomously using a continuous **sense-correct-proceed** cycle to localize itself on the grid and reach a predefined destination without human intervention.

- **Initialization:**  
  At startup, the robot initializes its hardware — configuring I/O pins to control motors and read data from an infrared (IR) sensor. The destination is hard-coded as a pair of grid coordinates (`destX`, `destY`), representing the target cell on a discrete grid.

- **Grid Navigation:**  
  The robot divides its journey into discrete unit movements, each corresponding to a single grid cell. It moves step-by-step, guided by nested loops that control traversal along the X-axis first, and then along the Y-axis.

- **Marker Detection:**  
  For each unit movement:
  - The robot drives forward, continuously reading the IR sensor.
  - Upon detecting a grid marker (usually a black square or dot), it stops immediately — this acts as a localization checkpoint.
  - If no marker is detected within a pre-defined timeout (`CELL_TRAVERSE_TIME`), the robot halts as a safety mechanism to avoid deviating from the path.

- **Position Correction:**  
  After detecting a marker and stopping:
  - The robot briefly moves forward a fixed short distance.
  - This ensures the IR sensor clears the current marker and does not falsely detect the same one again.
  - This small adjustment resets the robot’s reference point for the next grid cell, ensuring precision and consistency in localization.

- **Turning Logic:**  
  When a direction change is needed (e.g., from X-axis to Y-axis movement), the robot executes a **time-based turn**:
  - The motors are activated for a fixed duration to rotate the robot (typically 90 degrees).
  - This part of the process is open-loop, as it relies solely on time rather than sensor input to complete the turn.

- **Cycle Repetition:**  
  The robot repeats this full cycle — **move → detect → stop → correct → turn (if needed)** — for each grid cell until it reaches its destination.  
  At the destination cell, the robot stops permanently, completing its task.

This method of **marker-based localization** ensures that the robot resets its position at every grid unit, effectively eliminating cumulative drift and improving reliability. By combining sensor feedback with timed movements, the robot achieves accurate, repeatable navigation in grid environments.

## Circuit Diagram

![Circuit Diagram](circuit-diagram.png)


## Mentored by

Dr Tawseef Ahmed Teli<br>
Assistant Professor<br>
Higher Education Department<br>
Govt. of Jammu and Kashmir, India

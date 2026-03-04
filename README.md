# 3D Train Simulator Project

I have implemented a **3D Train Game Simulator** that challenges the player's precision and logic. The project focuses on cargo management and efficient time delivery.

![Main Station Map](./SS_readme/Map.png)

## Gameplay Mechanics

### 1. Starting the Game
The action begins in the **Central Train Station**. 
* **Launch:** Press the **Spacebar** to start the simulation.
* **Controls:** The train is controlled using the **W, A, D** keys (Forward, Left, Right). 

![Start Menu Interface](./SS_readme/Start%20Menu.png)

### 2. Central Station Visuals (Shaders)
The Central Station features a dynamic visual effect where it **changes color over time**. 
* This effect was implemented using custom **Vertex and Fragment Shaders** to handle the color transitions directly on the GPU based on a time uniform.

### 3. Mission Orders & Scoring
Your objectives are displayed in the **bottom-right corner** of the screen. To maximize your points, you must load the cargo in the exact order specified.

![Gameplay Action](./SS_readme/Gameplay.png)

* **Perfect Delivery:** If the order is *Blue, Orange, Orange*, you must load them in that specific sequence.
* **Penalty System:** Loading cargo in any other order will result in a penalty, causing your score to decrease.

### 4. Time & Progression System
I implemented a dynamic time-based system to keep the gameplay engaging:
* **Time Bonus:** Successfully loading the correct cargo adds **10 seconds** to your remaining time.
* **Game Over:** The session ends when the time limit expires, leading to the final results screen.

![Game Over Screen](./SS_readme/GameOver.png)

## Technical Details
* **Graphics:** Custom GLSL Shaders (Vertex & Fragment) for time-based environment effects.
* **Physics:** 3D movement and dynamic cargo attachment mechanics.
* **HUD:** Real-time scoring, mission tracking, and countdown timer.
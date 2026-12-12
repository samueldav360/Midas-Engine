#Midas Engine
It's a game engine I created in C++ using OpenGL 3.3 + GLFW. I wanted to use as little AI as possible, so I initially only used it to explain how to organize and create the repository folders and the basic CMake configuration. I asked it for resources to learn about OpenGL and GLFW, as well as advice. That's how I started learning and creating it while simultaneously learning C++ (it's my first C++ project; I'm a Python kid). I created all the logic. I think the part that excited me the most was creating everything in math.h. Later, I had an error with the path, and I tried specifying from the root folder, but nothing worked. I got so frustrated that I messed up my project, and I used Copilot :(, but in the end, it didn't help at all. I realized I hadn't saved the GLFW files yet ;(.

As the first game for this engine, I created Jan Ken Blind, a rock-paper-scissors game. A different version inspired by the Korean version, in which:
1. An initial round is held to determine who is the attacker and defender. A normal round of rock-paper-scissors is played, and the attacker wins.
2. Once the roles are decided, the rounds begin. The attacker's objective is to roll the same number as the defender. If they roll the same number, they win.
3. If the attacker does not roll the same number as the defender, then another round is played in which the attacker is the one who would have won the previous round in a normal game of rock-paper-scissors.

Game example:
1. Me: Rock, opponent: Paper -> opponent is now the attacker.
2. Me: Paper, opponent: Rock -> now I am the attacker. Since we didn't roll the same number, we continue playing.
3. Me: Scissors, opponent: Scissors -> since I was the attacker and we rolled the same number, I win.

Within the game, the attacker has a rectangle at the top.

To compile and run, copy and paste this into the terminal from the project root on Linux or MacOS.
mkdir -p build
cd build
cmake ..
cmake --build .
./PiedraPapelTijera

<img width="776" height="582" alt="Captura de Pantalla 2026-12-08 a la(s) 1 01 21 a m" src="https://github.com/user-attachments/assets/ea0b6630-903a-4e23-a1a1-82dcdae74b6a" />



https://github.com/user-attachments/assets/1d3d5548-edee-418f-9816-185d3310296a



![Beta-v0.1-1](assets/checkpoints/beta-v0.1-1.png)
![Beta-v0.1-2](assets/checkpoints/beta-v0.1-2.png)
![Beta-v0.1-3](assets/checkpoints/beta-v0.1-3.png)

# LabX5 - Game Project
After the LabX4, here I will start a game, trying to practice the knowledge from LabX4. In this README.md, I will 
start to manage the scope, I have some plans now but it can change soon.

## Scope
A simple first person shooter, there are some basic elements that I wish to be in the game:
1. A weapon, starting with a simple cannon.
2. Some targets to shoot.
3. A small room or house to walk inside.
4. Life, armor and ammo.

And, if everything go well:
1. Some real weapon 3D model.
2. Some cool textures.
3. BOTS trying to kill you.

After all of this, I will create more stuff but for now is it.

## Instructions
Use WASD to walk, LEFT SHIFT to run, LEFT MOUSE to fire and RIGHT MOUSE to zoom, SPACE to jump. Enemies will try to kill you. 
If you enter in they FOV, they will chase you inside a radius and then try to kill you. You starts with 1000HP and if reaches 0HP 
you'll go back to 0 coordinates. You have 240 bullets and recharges delays 1.5s without automatic recharges, requiring to press R.

## Dependencies
Since I came back to Windows, I organized into packages with MSYS2:
```bash 
pacman -S mingw-w64-ucrt-x86_64-glm mingw-w64-ucrt-x86_64-assimp mingw-w64-ucrt-x86_64-glfw mingw-w64-ucrt-x86_64-ninja
```
The packages are:
* GLM
* Assimp
* GLFW
* Ninja

## About the code
This time this is much more a game than a study, and I didn't study game practices or architecture frequently, so PLEASE DON'T EXPECTS 
good organizations, this code is VERY MESSY and I know it, I will improve this skill while I study other things.

## About performance
Is not good, yes. It is using so much of the CPU and there are any other answer to it but short experience. I will try to improve it, since 
I like to read and see thing about critical performance and optimizations.

## About bugs
There are so many, collision, AI, player, bullet. 

## Artificial Intelligence Policy
I will not use any type of AI to develop it, but forums, books and references to create.

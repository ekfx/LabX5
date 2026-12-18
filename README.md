[![demonstration](https://raw.githubusercontent.com/ekfx/LabX5/workspace/assets/photo.png)](https://raw.githubusercontent.com/ekfx/LabX5/workspace/assets/video.mp4)
https://raw.githubusercontent.com/ekfx/LabX5/workspace/assets/video.mp4

# LabX5U is the name of this Workspace.
Workspaces are where I experiment things outside but related to the main branch. This time, I created a particle explosion and a improved data structure using and made to GPU buffers such as Uniform Buffers and Shader Storage Buffers (you can se more inside the code).

## How to compile
Using MSYS2 UCRT64
```bash
pacman -S mingw-w64-ucrt-x86_64-glm mingw-w64-ucrt-x86_64-assimp mingw-w64-ucrt-x86_64-glfw mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-toolchain base-devel
```

## Description
You can run with the default parameters, but if you want:
```
LabX5U.exe distance_camera particles_count particles_interval
```
Example: 
```
LabX5U.exe 500 1000000 5
```
Will result to: 
![demo](assets/photo.png)

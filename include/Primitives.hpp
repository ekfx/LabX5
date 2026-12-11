#pragma once
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <vector>

// I made this file just to not pollute the
// main file with cube data.

inline float FLAT[] = {
    // positions        // Normal         // uv
     0.5f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  1.0f, 1.0f, // top right
     0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  1.0f, 0.0f, // bottom right
    -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  0.0f, 0.0f, // bottom left
    -0.5f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  0.0f, 1.0f, // top left 
};
inline unsigned int e_FLAT[] = {  // note that we start from 0!
    0, 1, 3,   // first triangle
    1, 2, 3    // second triangle
};  

inline float CUBE[] = {
    // X    Y      Z      NmX    NmY    NmZ   U     V
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 0.0f,     
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 0.0f,     
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 1.0f,     
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 1.0f, 1.0f,     
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 1.0f,     
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f, 0.0f, 0.0f,     
                                                              
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,  0.0f, 0.0f,     
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,  1.0f, 0.0f,     
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,  1.0f, 1.0f,     
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,  1.0f, 1.0f,     
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,  0.0f, 1.0f,     
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,  0.0f, 0.0f,     
                                                              
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f,     
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 1.0f,     
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,     
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 1.0f,     
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 0.0f, 0.0f,     
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f, 1.0f, 0.0f,     
                                                              
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 0.0f,     
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 1.0f,     
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 1.0f,     
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 1.0f,     
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 0.0f, 0.0f,     
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f, 1.0f, 0.0f,     
                                                              
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 0.0f, 1.0f,     
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 1.0f, 1.0f,     
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 1.0f, 0.0f,     
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 1.0f, 0.0f,     
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f, 0.0f, 0.0f,     
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f, 0.0f, 1.0f,     
                                                              
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 0.0f, 1.0f,     
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 1.0f, 1.0f,     
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 1.0f, 0.0f,     
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 1.0f, 0.0f,     
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f, 0.0f, 0.0f,     
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f, 0.0f, 1.0f,     
};

inline std::vector<unsigned int> GenerateSphere(std::vector<glm::vec3>& vertices, int nSectors, int nStacks, glm::vec3 radius) {
  float deltaSectors = glm::radians(360.0f) / nSectors;
  float deltaStacks = glm::radians(180.0f) / nStacks;
  glm::vec3 vert;
 
  //int total_size = nStacks * nSectors * 6; // 6 vertices of two triangles
  std::vector<unsigned int> index;
  int stride = nSectors + 1; // because the zero is included
  
  for(int i = 0; i <= nStacks; i++) {
    float phi = i * deltaStacks;
    vert.y = (radius.y * cos(phi));
    
    for(int j = 0; j <= nSectors; j++) {
      // Vertices
      float theta = j * deltaSectors;
      vert.x = (radius.x * sin(phi)) * cos(theta);
      vert.z = (radius.z * sin(phi)) * sin(theta);
      vertices.push_back(vert);
      //vert = glm::normalize(vert);
      vertices.push_back(-vert);
      vertices.push_back(glm::vec3((1.0f / nSectors) * j * vert.x * 0.15f, (1.0f / nStacks) * i, 1.0f));

      // Indexes
      if (i < nStacks && j < nSectors) {  
        // to not include the below stack thats no exist
        index.push_back(j + 1 + ((i + 1) * stride));
        index.push_back(j + ((i + 1) * stride));
        index.push_back(j + (i * stride));
      
        index.push_back(j + 1 + ((i + 1) * stride));
        index.push_back(j + (i * stride));
        index.push_back(j + 1 + (i * stride));
      }
    }
  }
  
  return index;
}


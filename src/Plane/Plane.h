#pragma once 

struct Plane
{
    Plane();
    void render();
    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;
    
    float verts [30] =
    {
        -1.0f,1.0f,1.0f, -0.5f, 0.5f,
        -1.0f,-1.0f, 1.0f, -0.5f, -0.5f,
        1.0f, 1.0f, 1.0f, 0.5f, 0.5f,
        1.0f, -1.0f, 1.0f, 0.5f, -0.5f,
    };
    
    unsigned int index[6]
    {
        0, 1, 2,
        1, 2 ,3
    };
};


#include "triangle_mesh.h"
#include <vector>
#include <glad/glad.h>

TriangleMesh::TriangleMesh() {
    std::vector<float> data = {
        // A vertex is a collection of all the attributes
        // Attributes Format: attribute of pos: (x, y, z), attribute for color: (r, g ,b)
        -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, // Vertex 1
         0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // Vertex 2
         0.0f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  // Vertex 3
    };
    vertex_count = 6;

    glGenVertexArrays(1, &VAO); // VAO: Vertex array object (Generate 1 object ID and store it in VAO)
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO); // VBO: Vertex Buffer Object
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    size_t bufferSize = data.size() * sizeof(float); // setting buffer size
    glBufferData(GL_ARRAY_BUFFER, bufferSize, data.data(), 
            GL_STATIC_DRAW);

    //position (attribute index, number of attributes, attribute dtype, whether to normalize, 6 floats*4 bytes, offset of attribute )
    glVertexAttribPointer(0, 3, GL_FLOAT, 
            GL_FALSE, 24, (void*)0);
    glEnableVertexAttribArray(0);

    //color
    glVertexAttribPointer(1, 3, GL_FLOAT, 
            GL_FALSE, 24, (void*)12);
    glEnableVertexAttribArray(1);
}

void TriangleMesh::draw() {
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, vertex_count);
}

TriangleMesh::~TriangleMesh() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}
#include "3dModels.h"

using namespace std;

Mesh* CreateCube(const char* name, const glm::vec3& color)
{
    std::vector<VertexFormat> vertices =
    {
        VertexFormat(glm::vec3(0, 0, 1), color),
        VertexFormat(glm::vec3(1, 0, 1), color),
        VertexFormat(glm::vec3(0, 1, 1), color),
        VertexFormat(glm::vec3(1, 1, 1), color),
        VertexFormat(glm::vec3(0, 0, 0), color),
        VertexFormat(glm::vec3(1, 0, 0), color),
        VertexFormat(glm::vec3(0, 1, 0), color),
        VertexFormat(glm::vec3(1, 1, 0), color),
    };
    std::vector<unsigned int> indices =
    {
        0, 1, 2,    1, 3, 2,
        2, 3, 7,    2, 7, 6,
        1, 7, 3,    1, 5, 7,
        6, 7, 4,    7, 5, 4,
        0, 4, 1,    1, 4, 5,
        2, 6, 4,    0, 2, 4,
    };
    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}
Mesh* CreateBridge(const char* name, const glm::vec3& color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    glm::vec3 secondaryColor = glm::vec3(0.1f, 0.1f, 0.1f);
    for (int i = 0; i < 5; i++)
    {
        glm::vec3 currentColor = (i % 2 == 0) ? color : secondaryColor;
        float zStart = i * 0.20f;
        float zEnd = (i + 1) * 0.20f;
        unsigned int offset = i * 8;
        vertices.push_back(VertexFormat(glm::vec3(0, 0, zEnd), currentColor));   // 0
        vertices.push_back(VertexFormat(glm::vec3(1, 0, zEnd), currentColor));   // 1
        vertices.push_back(VertexFormat(glm::vec3(0, 1, zEnd), currentColor));   // 2
        vertices.push_back(VertexFormat(glm::vec3(1, 1, zEnd), currentColor));   // 3
        vertices.push_back(VertexFormat(glm::vec3(0, 0, zStart), currentColor)); // 4
        vertices.push_back(VertexFormat(glm::vec3(1, 0, zStart), currentColor)); // 5
        vertices.push_back(VertexFormat(glm::vec3(0, 1, zStart), currentColor)); // 6
        vertices.push_back(VertexFormat(glm::vec3(1, 1, zStart), currentColor)); // 7
        unsigned int stripIndices[] = {
            0, 1, 2,    1, 3, 2,
            2, 3, 7,    2, 7, 6,
            1, 7, 3,    1, 5, 7,
            6, 7, 4,    7, 5, 4,
            0, 4, 1,    1, 4, 5,
            2, 6, 4,    0, 2, 4
        };

        for (int j = 0; j < 36; j++) {
            indices.push_back(stripIndices[j] + offset);
        }
    }

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}


Mesh* CreateTunnel(const char* name, const glm::vec3& color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    glm::vec3 whiteColor = glm::vec3(1, 1, 1);
    float step = 1.0f / 3.0f;
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            glm::vec3 currentColor = color;
            if (row == 1 && col == 1) {
                currentColor = whiteColor;
            }
            float xStart = col * step;
            float xEnd = (col + 1) * step;
            float zStart = row * step;
            float zEnd = (row + 1) * step;
            float yStart = 0.0f;
            float yEnd = 1.0f;
            unsigned int startIndex = vertices.size();
            vertices.push_back(VertexFormat(glm::vec3(xStart, yStart, zEnd), currentColor));
            vertices.push_back(VertexFormat(glm::vec3(xEnd, yStart, zEnd), currentColor));
            vertices.push_back(VertexFormat(glm::vec3(xStart, yEnd, zEnd), currentColor));
            vertices.push_back(VertexFormat(glm::vec3(xEnd, yEnd, zEnd), currentColor));
            vertices.push_back(VertexFormat(glm::vec3(xStart, yStart, zStart), currentColor));
            vertices.push_back(VertexFormat(glm::vec3(xEnd, yStart, zStart), currentColor));
            vertices.push_back(VertexFormat(glm::vec3(xStart, yEnd, zStart), currentColor));
            vertices.push_back(VertexFormat(glm::vec3(xEnd, yEnd, zStart), currentColor));
            unsigned int cubeIndices[] = {
                0, 1, 2,    1, 3, 2, // fata frontala
				2, 3, 7,    2, 7, 6, // fata superioara
                1, 7, 3,    1, 5, 7, // fata laterala dreapta
                6, 7, 4,    7, 5, 4, // fata posterioara
                0, 4, 1,    1, 4, 5, // fata inferioara
				2, 6, 4,    0, 2, 4  // fata laterala stanga
            };
            for (int i = 0; i < 36; i++) {
                indices.push_back(cubeIndices[i] + startIndex);
            }
        }
    }

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* CreateCylinder(const char* name, const glm::vec3& color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    int segments = 32;
    float radius = 0.5f;
    float height = 1.0f;
    // Centru Jos
    vertices.push_back(VertexFormat(glm::vec3(0, 0, 0), color));          
    // Centru Sus
    vertices.push_back(VertexFormat(glm::vec3(0, height, 0), color));    

    // Generam cercurile
    for (int i = 0; i < segments; i++)
    {
        float angle = 2.0f * 3.14159f * i / segments;
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        // Cerc Jos (y = 0)
        vertices.push_back(VertexFormat(glm::vec3(x, 0, z), color));
        // Cerc Sus (y = height)
        vertices.push_back(VertexFormat(glm::vec3(x, height, z), color));
    }

    for (int i = 0; i < segments; i++)
    {
        // Indicii vertecsilor de pe cerc 
        int bottom1 = 2 + (i * 2);
        int top1 = 2 + (i * 2) + 1;
        int bottom2 = 2 + ((i + 1) % segments) * 2;
        int top2 = 2 + ((i + 1) % segments) * 2 + 1;
        // Corpul cilindrului (2 triunghiuri per segment)
        indices.push_back(bottom1); indices.push_back(top1); indices.push_back(bottom2);
        indices.push_back(bottom2); indices.push_back(top1); indices.push_back(top2);
        indices.push_back(0); indices.push_back(bottom2); indices.push_back(bottom1);
        indices.push_back(1); indices.push_back(top1); indices.push_back(top2);
    }

    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}

Mesh* CreateSphere(const char* name, float radius, int div, const glm::vec3& color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    for (int row = 0; row <= div; row++) {
        float phi = glm::pi<float>() * float(row) / float(div);
        float y = radius * cos(phi);
        float r = radius * sin(phi);
        for (int col = 0; col <= div; col++) {
            float theta = 2.0f * glm::pi<float>() * float(col) / float(div);
            float x = r * cos(theta);
            float z = r * sin(theta);
            vertices.push_back(VertexFormat(glm::vec3(x, y, z), color));
        }
    }
    for (int row = 0; row < div; row++) {
        for (int col = 0; col < div; col++) {
            int first = (row * (div + 1)) + col;
            int second = first + div + 1;
            indices.push_back(first); indices.push_back(second); indices.push_back(first + 1);
            indices.push_back(second); indices.push_back(second + 1); indices.push_back(first + 1);
        }
    }
    Mesh* mesh = new Mesh(name);
    mesh->InitFromData(vertices, indices);
    return mesh;
}
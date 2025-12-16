#pragma once
#include <vector>
#include <cmath>
#define M_PI 3.14159265358979323846264338327950288
//used to create 3 types of objects
struct Cone {
    int segment;
    float radius;
    float height;
    std::vector<float> vertices;
};

Cone createConeVertices(const int segments, const float radius, const float height)
{
    std::vector<float> vertices;

    // Add the apex of the cone
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);
    vertices.push_back(height);

    // Add the color for the apex
    vertices.push_back(1.0f);
    vertices.push_back(1.0f);
    vertices.push_back(0.0f);

    // Add the normal for the apex
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);
    vertices.push_back(1.0f);

    // Add the texture coordinate for the apex
    vertices.push_back(0.5f);
    vertices.push_back(1.0f);

    // Add the vertices, colors, normals, and texture coordinates for the base of the cone
    for (int i = 0; i <= segments; ++i)
    {
        float angle = static_cast<float>(i) / static_cast<float>(segments) * 2.0f * M_PI;
        float x = radius * cosf(angle);
        float z = radius * sinf(angle);

        // Add the vertex
        vertices.push_back(x);
        vertices.push_back(z);
        vertices.push_back(0.0f);

        // Add the color
        vertices.push_back(1.0f);
        vertices.push_back(1.0f);
        vertices.push_back(0.0f);

        // Add the normal
        vertices.push_back(x);
        vertices.push_back(z);
        vertices.push_back(0.0f);

        // Add the texture coordinate
        vertices.push_back(static_cast<float>(i) / static_cast<float>(segments));
        vertices.push_back(0.0f);
    }


    Cone cone{};
    cone.segment = segments;
    cone.radius = radius;
    cone.height = height;
    cone.vertices = std::move(vertices);
    return cone;
}

struct Torus {
    float ringRadius;
    float tubeRadius;
    int ringSegment;
    int tubeSegment;
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

Torus createTorusVertices(float ringRadius, float tubeRadius, int ringSegments, int tubeSegments)
{
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    for (int i = 0; i <= ringSegments; ++i)
    {
        for (int j = 0; j <= tubeSegments; ++j)
        {
            float u = i * 2.0f * M_PI / ringSegments;
            float v = j * 2.0f * M_PI / tubeSegments;

            // Calculate the point on the surface of the torus
            float x = (ringRadius + tubeRadius * cosf(v)) * cosf(u);
            float y = (ringRadius + tubeRadius * cosf(v)) * sinf(u);
            float z = tubeRadius * sinf(v);

            // Add the vertex
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            // Add the color (for simplicity, we'll make the torus white)
            vertices.push_back(1.0f);
            vertices.push_back(0.0f);
            vertices.push_back(0.0f);

            // Add the normal
            glm::vec3 normal = glm::normalize(glm::vec3(x, y, z) - glm::vec3(ringRadius * cosf(u), ringRadius * sinf(u), 0.0f));
            vertices.push_back(normal.x);
            vertices.push_back(normal.y);
            vertices.push_back(normal.z);

            // Add the texture coordinate
            vertices.push_back(static_cast<float>(i) / static_cast<float>(ringSegments));
            vertices.push_back(static_cast<float>(j) / static_cast<float>(tubeSegments));
        }
    }

    // Generate indices
    for (int i = 0; i < ringSegments; ++i)
    {
        for (int j = 0; j < tubeSegments; ++j)
        {
            int first = (i * (tubeSegments + 1)) + j;
            int second = first + tubeSegments + 1;

            indices.push_back(first);
            indices.push_back(second);
            indices.push_back(first + 1);

            indices.push_back(second);
            indices.push_back(second + 1);
            indices.push_back(first + 1);
        }
    }

    Torus torus;
    torus.vertices = std::move(vertices);
    torus.indices = std::move(indices);
    torus.ringRadius = ringRadius;
    torus.ringSegment = ringSegments;
    torus.tubeRadius = tubeRadius;
    torus.tubeSegment = tubeSegments;
    return torus;
}

struct Sphere {
    float radius;
    int sectorCount;  // longitudinal slices
    int stackCount;   // latitudinal slices
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
};

Sphere createSphereVertices(float radius, int sectorCount, int stackCount)
{
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    float x, y, z, xy; // vertex position
    float nx, ny, nz;  // vertex normal
    float lengthInv = 1.0f / radius; // normal length inverse

    float sectorStep = 2 * M_PI / sectorCount;
    float stackStep = M_PI / stackCount;
    float sectorAngle, stackAngle;

    for (int i = 0; i <= stackCount; ++i)
    {
        stackAngle = M_PI / 2 - i * stackStep; // starting from pi/2 to -pi/2
        xy = radius * cosf(stackAngle);       // r * cos(u)
        z = radius * sinf(stackAngle);        // r * sin(u)

        // add (sectorCount+1) vertices per stack
        // the first and last vertices have same position and normal, but different tex coords
        for (int j = 0; j <= sectorCount; ++j)
        {
            sectorAngle = j * sectorStep; // starting from 0 to 2pi

            // vertex position (x, y, z)
            x = xy * cosf(sectorAngle);   // r * cos(u) * cos(v)
            y = xy * sinf(sectorAngle);   // r * cos(u) * sin(v)
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            // normalized vertex normal (nx, ny, nz)
            nx = x * lengthInv;
            ny = y * lengthInv;
            nz = z * lengthInv;
            vertices.push_back(nx);
            vertices.push_back(ny);
            vertices.push_back(nz);

            // vertex color (r, g, b)
            vertices.push_back(1.0f);  // red
            vertices.push_back(0.0f);  // green
            vertices.push_back(0.0f);  // blue

            // vertex texture coordinate (s, t)
            vertices.push_back(static_cast<float>(j) / static_cast<float>(sectorCount));
            vertices.push_back(static_cast<float>(i) / static_cast<float>(stackCount));
        }
    }

    // generate indices
    int k1, k2;
    for (int i = 0; i < stackCount; ++i)
    {
        k1 = i * (sectorCount + 1);     // beginning of current stack
        k2 = k1 + sectorCount + 1;      // beginning of next stack

        for (int j = 0; j < sectorCount; ++j, ++k1, ++k2)
        {
            // 2 triangles per sector excluding first and last stacks
            // k1 => k2 => k1+1
            if (i != 0)
            {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            // k1+1 => k2 => k2+1
            if (i != (stackCount - 1))
            {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    Sphere sphere;
    sphere.vertices = std::move(vertices);
    sphere.indices = std::move(indices);
    sphere.radius = radius;
    sphere.sectorCount = sectorCount;
    sphere.stackCount = stackCount;
    return sphere;
}

#pragma once
#include <vector>
#include "glm/glm.hpp"
#include "collisionman.h"
#include "glfw3.h"
#include <string>

struct Object {
    std::string objtype;

    std::string name;

    bool selected = false;
    bool collision = true;
    bool animated = false;

    unsigned int VAO;
    unsigned int VBO;
    unsigned int colorBuffer;
    unsigned int normalBuffer;
    unsigned int tangentbuffer;
    unsigned int EBO;

    // Where the data is storeddddd :D
    std::vector<glm::vec3> vertices;
    std::vector<glm::vec2> uvs;
    std::vector<glm::vec3> normals;
    std::vector<unsigned int> indices;
    std::vector<glm::vec3> objtangents;
    glm::vec3 color = glm::vec3(1.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(1.0f);

    uint32_t diffuseMap;
    uint32_t normalMap;
    uint32_t armMap;

    char diffusepath[256] = "\0";
    char normalpath[256] = "\0";
    char armpath[256] = "\0";

    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);

    unsigned int vertexCount = 0;
    unsigned int id = 0;
    unsigned int materialid = 0;
    unsigned int animationid = 0;

    glm::vec3 colmincoords = glm::vec3(0.0f);
    glm::vec3 colmaxcoords = glm::vec3(0.0f);

    glm::vec3 animpos1 = glm::vec3(0.0f);
    glm::vec3 animpos2 = glm::vec3(0.0f);
    glm::vec3 animrot1 = glm::vec3(0.0f);
    glm::vec3 animrot2 = glm::vec3(0.0f);
    glm::vec3 animsca1 = glm::vec3(1.0f);
    glm::vec3 animsca2 = glm::vec3(1.0f);

    BVHNode* leafnode;
};

struct Material {
    std::string name;

    uint32_t diffuseMap;
    uint32_t normalMap;
    uint32_t armMap;

    char diffusepath[256] = "\0";
    char normalpath[256] = "\0";
    char armpath[256] = "\0";

    unsigned int id;
};

extern std::vector<glm::vec3> Playervertices;
extern float playerspeed;
extern float playerheight;
extern float playerwidth;
extern float playerdepth;

struct Light {
    std::string name;
    glm::vec3 position;
    glm::vec3 color;
    float brightness;
};

struct Keyframe {
    std::string name;
    bool linear = true;
    bool smooth = false;
    int tickid = 0;
    glm::vec3 pos;
    glm::vec3 rotation;
    glm::vec3 scale;
    unsigned int keyframerank; //uses the keyframe ID's as a reference to them and sorts the ID's based on lowest tick ID (refer to animan.cpp)
};

struct Animation {
    std::string name;
    std::vector<Keyframe> Content;
    int length;
    unsigned int id;
    unsigned int repetitions;
    bool repeating = false;
    bool ontrigger = false;
};

extern std::vector<Light> SceneLights;
extern std::vector<Object> Objects;
extern std::vector<Material> Materials;
extern std::vector<Animation> Animations;

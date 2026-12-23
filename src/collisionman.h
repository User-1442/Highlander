#pragma once
#include <vector>
#include "glm/glm.hpp"

struct Object; //makes sure it knows that Object is a struct without creating an include loop

struct BVHNode {
    glm::vec3 minbounds;
    glm::vec3 maxbounds;

    BVHNode* leftchild = nullptr;
    BVHNode* rightchild = nullptr;

    BVHNode* parent = nullptr;

    int nodeobjectid = -1;
};

int modifyBVH(BVHNode* node);
extern bool detectcollision(glm::vec3& position, BVHNode* node);
void AABB(Object& obj);
void playercolcalc();
BVHNode* BuildBVH(std::vector<Object>& Objectlist, bool dynamic);

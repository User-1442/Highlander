#include "glm/glm.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "objloader.h"
#include "Scene.h"
#include <unordered_map>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "renman.h"
#include "collisionman.h"
#include "GUI.h"

std::vector<glm::vec3> positions;
std::vector<unsigned int> indices;
std::vector<glm::vec2> uvs;
std::vector<glm::vec3> normals;

Assimp::Importer objimporter;
Assimp::Importer fbximporter;

struct Vertex {
    glm::vec3 position;
    glm::vec2 uv;
    glm::vec3 normal;
    glm::vec3 vtangents;

    bool operator==(const Vertex other) const {
        return position == other.position &&
            uv == other.uv &&
            normal == other.normal;
    };
};

struct VertexHasher {
    size_t operator()(const Vertex& v) const {
        size_t h = 0;

        auto hash_combine = [&](size_t& seed, size_t val) {
            seed ^= val + 0x9e37799b9 + (seed << 6);
        };

        hash_combine(h, std::hash<float>{}(v.position.x));
        hash_combine(h, std::hash<float>{}(v.position.y));
        hash_combine(h, std::hash<float>{}(v.position.z));
        hash_combine(h, std::hash<float>{}(v.uv.x));
        hash_combine(h, std::hash<float>{}(v.uv.y));
        hash_combine(h, std::hash<float>{}(v.normal.x));
        hash_combine(h, std::hash<float>{}(v.normal.y));
        hash_combine(h, std::hash<float>{}(v.normal.z));

        return h;
    }
};

void parceIndices(const std::string& indice, unsigned int& pos, unsigned int& uv_index, unsigned int& normal_index) { //what is the singular if indices??
    std::stringstream ss(indice);
    std::string numberletter; //stores the number as a letter
    int currentthingy = 0;

    while (std::getline(ss, numberletter, '/')) {
        if (!numberletter.empty()) {
            unsigned int currentnumber = std::stoul(numberletter);
            if (currentthingy == 0) {
                pos = currentnumber;
            }
            if (currentthingy == 1) {
                uv_index = currentnumber;
            }
            if (currentthingy == 2) {
                normal_index = currentnumber;
            }
        currentthingy++;
        }
    }
}

int objload(
    const char* filename,
    std::vector<glm::vec3>& out_positions,
    std::vector<unsigned int>& out_indices,
    std::vector<glm::vec2>& out_uvs,
    std::vector<glm::vec3>& out_normals,
    std::vector<glm::vec3>& out_tangents
) {

    const aiScene* scene = objimporter.ReadFile(filename,
    aiProcess_Triangulate |
    aiProcess_CalcTangentSpace |
    aiProcess_JoinIdenticalVertices |
    aiProcess_FlipUVs);//makes sure textures aren't spidey boi flipped upside down

    Vertex Mesh;

    unsigned int vertexOffset = 0;

    for (unsigned int m = 0; m < scene->mNumMeshes; m++) {
        aiMesh* mesh = scene->mMeshes[m];

        for (int i = 0; i < mesh->mNumVertices; i++) {
            //positions
            Mesh.position.x = mesh->mVertices[i].x;
            Mesh.position.y = mesh->mVertices[i].y;
            Mesh.position.z = mesh->mVertices[i].z;
            out_positions.push_back(Mesh.position);

            if (mesh->mTextureCoords[0]) {
                Mesh.uv.x = mesh->mTextureCoords[0][i].x;
                Mesh.uv.y = mesh->mTextureCoords[0][i].y;
                out_uvs.push_back(Mesh.uv);
            } else {
                out_uvs.push_back(glm::vec2(0.0f, 0.0f));
            }

            Mesh.normal.x = mesh->mNormals[i].x;
            Mesh.normal.y = mesh->mNormals[i].y;
            Mesh.normal.z = mesh->mNormals[i].z;
            out_normals.push_back(Mesh.normal);

            Mesh.vtangents.x = mesh->mTangents[i].x;
            Mesh.vtangents.y = mesh->mTangents[i].y;
            Mesh.vtangents.z = mesh->mTangents[i].z;
            out_tangents.push_back(Mesh.vtangents);
        }

        for (int i = 0; i < mesh->mNumFaces; i++) {
            aiFace& face = mesh->mFaces[i];
            for (int j = 0; j < 3; j++) {
                out_indices.push_back(face.mIndices[j] + vertexOffset);
            }
        }
        vertexOffset += mesh->mNumVertices;

    }

    return out_indices.size();
}

void ProcessNode(const aiScene* scene, aiNode* Node, std::string filename, unsigned int& vertexOffset, glm::mat4& parentransform, Object& obj) {
    std::cout << "Processing Node For FBX File\n";
    glm::mat4 transformationmatrix = glm::mat4(
        Node->mTransformation.a1, Node->mTransformation.b1, Node->mTransformation.c1, Node->mTransformation.d1,
        Node->mTransformation.a2, Node->mTransformation.b2, Node->mTransformation.c2, Node->mTransformation.d2,
        Node->mTransformation.a3, Node->mTransformation.b3, Node->mTransformation.c3, Node->mTransformation.d3,
        Node->mTransformation.a4, Node->mTransformation.b4, Node->mTransformation.c4, Node->mTransformation.d4
    );
    transformationmatrix = parentransform * transformationmatrix;
    for (int i = 0; i < Node->mNumMeshes; i++) {
        Vertex Mesh;
        unsigned int meshIndex = Node->mMeshes[i];
        aiMesh* mesh = scene->mMeshes[meshIndex];
        for (int j = 0; j < mesh->mNumVertices; j++) {
            Mesh.position.x = mesh->mVertices[j].x;
            Mesh.position.y = mesh->mVertices[j].y;
            Mesh.position.z = mesh->mVertices[j].z;
            //glm::vec4 finalposition = transformationmatrix * glm::vec4(Mesh.position, 1.0f); The reason the transformationmatrix isn't implemented is because it worked before and I'm scared to touch it again lol
            obj.vertices.push_back(glm::vec3(Mesh.position));
            Mesh.normal.x = mesh->mNormals[j].x;
            Mesh.normal.y = mesh->mNormals[j].y;
            Mesh.normal.z = mesh->mNormals[j].z;
            //glm::vec4 finalnormal = transformationmatrix * glm::vec4(Mesh.normal, 0.0f);
            obj.normals.push_back(glm::vec3(Mesh.normal));
            if (mesh->mTangents) {
                Mesh.vtangents.x = mesh->mTangents[j].x;
                Mesh.vtangents.y = mesh->mTangents[j].y;
                Mesh.vtangents.z = mesh->mTangents[j].z;
            } else {
                Mesh.vtangents = glm::vec3(0.0f);
            }
            //glm::vec4 finaltangent = transformationmatrix * glm::vec4(Mesh.vtangents, 0.0f);
            obj.objtangents.push_back(glm::vec3(Mesh.vtangents));
            if (mesh->mTextureCoords[0]) {
                Mesh.uv.x = mesh->mTextureCoords[0][j].x;
                Mesh.uv.y = mesh->mTextureCoords[0][j].y;
            } else {
                Mesh.uv = glm::vec2(0.0f);
            }
            obj.uvs.push_back(Mesh.uv);
        }
        for (int j = 0; j < mesh->mNumFaces; j++) {
            aiFace& face = mesh->mFaces[j];
            for (int k = 0; k < 3; k++) {
                obj.indices.push_back(face.mIndices[k] + vertexOffset);
            }
        }
        vertexOffset += mesh->mNumVertices;
        std::cout << "\033[32mFBX Vertex 1: " << std::to_string(obj.vertices[0].x) << std::string(" ") + std::to_string(obj.vertices[0].y) << std::string(" ") + std::to_string(obj.vertices[0].z) << std::string("\n") << std::endl;
        std::cout << "FBX Vertex 2: " << std::to_string(obj.vertices[1].x) << std::string(" ") + std::to_string(obj.vertices[1].y) << std::string(" ") + std::to_string(obj.vertices[1].z) << std::string("\n") << std::endl;
        std::cout << "FBX Vertex Count: " << std::to_string(obj.vertices.size()) << std::string("\n") << std::endl;
        unsigned int materialindex = mesh->mMaterialIndex;
        if (materialindex < scene->mNumMaterials) {
            aiMaterial* currentmat = scene->mMaterials[materialindex];
            aiString texpath;
            currentmat->Get(AI_MATKEY_TEXTURE(aiTextureType_DIFFUSE, 0), texpath);
            if (auto embedded = scene->GetEmbeddedTexture(texpath.C_Str())) { //this code checks if the texture in the FBX file is embedded.
                std::cout << "UNSUPPORTED RN SORRY IDK HOW TO ACCESS EMBEDDED TEXTURES YET\n";
            } else {
                std::cout << "NO INTERNAL TEXTURES. LOAD USING MATERIALS\n";
            }
        }

    }
    std::cout << std::string("Node Children: ") << std::to_string(Node->mNumChildren) << std::string("\n") << std::endl;
    for (int i = 0; i < Node->mNumChildren; i++) {
        ProcessNode(scene, Node->mChildren[i], filename, vertexOffset, transformationmatrix, obj);
    }
}

int fbxload(const char* filename) {
    Object obj;
    obj.name = std::string("Object[") + std::to_string(Objects.size()) + std::string("]");
    glm::mat4 identitymatrix = glm::mat4(1.0f);
    std::cout << filename << std::endl;
    const aiScene* scene = fbximporter.ReadFile(filename,
        aiProcess_CalcTangentSpace |
        aiProcess_Triangulate |
        //aiProcess_JoinIdenticalVertices |
        aiProcess_FlipUVs //|
        //aiProcess_MakeLeftHanded |
        /*aiProcess_FlipWindingOrder*/);
    if (scene == nullptr) {
        std::cout << "ERROR::COULDN'T::LOAD::FILE\n";
        return 0;
    }
    ProcessNode(scene, scene->mRootNode, std::string(filename), obj.vertexCount, identitymatrix, obj);
    obj.vertexCount = obj.vertices.size();
    CreateObjectWithOBJ(obj);
    obj.objtype = std::string("FBX");
    if (Materials.size() != 0) {
        obj.armMap = Materials[0].armMap;
        obj.normalMap = Materials[0].normalMap;
        obj.diffuseMap = Materials[0].diffuseMap;
        memcpy(obj.diffusepath, Materials[0].diffusepath, sizeof(Materials[0].diffusepath));
        memcpy(obj.normalpath, Materials[0].normalpath, sizeof(Materials[0].normalpath));
        memcpy(obj.armpath, Materials[0].armpath, sizeof(Materials[0].armpath));
        obj.materialid = 0;
    }
    obj.id = Objects.size();
    Objects.push_back(obj);
    filenames.push_back(std::string(filename));
    std::cout << "\033[0mDEBUG: Running UpdateBuffers\n";
    UpdateBuffers(Objects.back());

    std::cout << "DEBUG: RUNNING AABB\n";
    AABB(Objects.back());
    return 1;
}

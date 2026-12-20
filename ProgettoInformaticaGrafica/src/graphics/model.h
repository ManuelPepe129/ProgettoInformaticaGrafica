#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

#include "mesh.h"

#include "models/box.hpp"

#include "../physics/rigidbody.h"
#include "../algorithms/bounds.h"
#include "material.h"

// model switches (bits of Model::switches)
inline constexpr unsigned int DYNAMIC			= 0b001;
inline constexpr unsigned int CONST_INSTANCES	= 0b010;
inline constexpr unsigned int NO_TEX			= 0b100;
// NO_COLLISION is a per-instance state flag: see physics/rigidbody.h

class Scene; // forward declaration

class Model {
public:
	std::vector<Mesh> meshes;
	std::vector<BoundingRegion> boundingRegions;

	std::vector<RigidBody*> instances;

	//unsigned int maxNoInstances;

	unsigned int switches;

	Model(std::string id, BoundTypes boundType, unsigned int flags = 0);

	virtual ~Model();

	// initialize method
	virtual void init();

	RigidBody* generateInstance(glm::vec3 size, float mass, glm::vec3 pos, glm::vec3 rot);

	void initInstances();

	void loadModel(const std::string& path);

	void setMaterial(Material material);

	virtual void update(double dt);

	virtual void render(Shader shader, bool setModel = true);

	void cleanup();

	void removeInstance(unsigned int idx);

	void removeInstance(std::string instanceId);

	/*
	*	Getters
	*/

	const unsigned int getIdx(std::string id)const;
	const unsigned int getNoInstances()const;

	const std::string getId() const;

protected:
	//bool noTex;
	std::string id;
	BoundTypes boundType;
	unsigned int currentNoInstances;

	std::string directory;

	std::vector<Texture> textures_loaded;

	void processNode(aiNode* node, const aiScene* scene);
	Mesh processMesh(aiMesh* mesh, const aiScene* scene);
	std::vector<Texture> loadTextures(aiMaterial* mat, aiTextureType type);

	// VBOs for model matrices
	BufferObject modelVBO;
	BufferObject normalModelVBO;
};

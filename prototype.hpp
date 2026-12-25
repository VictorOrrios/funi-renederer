#include "SlotMap.hpp"
#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <string>
#include <vector>

using namespace glm;
using namespace std;

using UUID = uint64_t;

struct Mesh;
struct Material;
struct Image;
struct Node;

using MeshID = Handle<Mesh>;
using MaterialID = Handle<Material>;
using NodeID = Handle<Node>;
using ImageID = Handle<Image>;

enum NODE_TYPE : uint8_t {
    NODE_EMPTY = 0,
    NODE_OBJECT,
    NODE_LIGHT,
};

struct Transform {
  mat4 modelLocal = mat4(1);
  mat4 modelWorld = mat4(1);
};

struct MeshComponent {
  MeshID mesh;
  MaterialID mat;
};

struct Node {
  Transform transform;
  MeshComponent visual;
  NodeID parent;
  vector<NodeID> children;
  bool enabled = true;
};

class SceneGraph {
public:
  NodeID addNode(Node parent);
  void removeNode(NodeID node);
  void moveNode(NodeID node, NodeID newParent);

  Node &getNode(NodeID node);
  const Node &getNode(NodeID node) const;

  void renderGUI() const;

private:
  SlotMap<Node> m_scene;
  NodeID m_root;
  NodeID m_selected;
  bool m_dirty = true;
};

struct AABB {
  vec3 min;
  vec3 max;
};

struct Mesh {
  UUID id;
  string name;
  uint numVertex;
  uint numFaces;
  uint numVertexPerFace = 3;
  uint vertexOffset = 0;
  uint facesOffset = 0;
  uint vertexBuffer;
  uint facesBuffer;
};

struct Image {
  UUID id;
  string name;
  uint handle;
  bool isCubeMap = false;
};

enum BRDF_TYPE : uint8_t{
  BRDF_NONE = 0,
  BRDF_PHONG,
  BRDF_COOK_TORRANCE,
};

struct Material {
  UUID id;
  string name;
  BRDF_TYPE shading;
  vec4 albedo;
  float roughness;
  float metalness;
  float emission;
  ImageID albedoTx;
  ImageID normalTx;
  ImageID roughnessTx;
  ImageID metalnessTx;
  ImageID emissionTx;
};

class AssetManager {
public:
  MeshID addMesh(const string &path);
  MeshID addMesh(Mesh mesh);
  void removeMesh(MeshID id);
  Mesh &getMesh(MeshID id);
  const Mesh &getMesh(MeshID id) const;

  MaterialID addMaterial(Material mat);
  void removeMaterial(MaterialID id);
  Material &getMaterial(MaterialID id);
  const Material &getMaterial(MaterialID id) const;

  ImageID addImage(const string &path, bool isCubeMap = false);
  ImageID addImage(Image image);
  void removeImage(ImageID id);
  Image &getImage(ImageID id);
  const Image &getImage(ImageID id) const;

  void renderGUI() const;

private:
  SlotMap<Mesh> m_meshes;
  SlotMap<Material> m_mats;
  SlotMap<Image> m_images;

  bool m_dirty = true;
};

/*
GEOMETRY PASS
GLOBAL
    Binded VAO
    Binded FBO
    Uniform mat4 view;
    Uniform mat4 viewProj;
    Uniform mat4 normal;
VERTEX
    in vec3 inPos;
    in vec3 inNormal;
    in vec2 inTexCoord;
    in mat4 inModel;
    in uint inMatIdx;
    out vec3 vPos;
    out vec3 vNormal;
    out vec2 vTexCoord;
    out uint vMatIdx;
FRAGMENT
    in vec3 vPos;
    in vec3 vNormal;
    in vec2 vTexCoord;
    in uint vMatIdx;
    out vec3 outNormal;
    out vec4 outAlbedo;
    out vec3 outRME; // Roughness, metalness, emission

*/

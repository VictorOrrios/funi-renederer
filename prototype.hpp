#include "SlotMap.hpp"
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

struct Transform {
  mat4 modelLocal = mat4(1);
  mat4 modelWorld = mat4(1);
};

struct RenderVisual {
  MeshID mesh;
  MaterialID mat;
};

struct Node {
  UUID uuid;
  Transform transform;
  RenderVisual visual;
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

enum ShadingProgram {
  BRDF_NONE = 0,
  BRDF_PHONG,
  BRDF_COOK_TORRANCE,
};

struct Material {
  UUID id;
  string name;
  ShadingProgram shading;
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


struct RenderInstance {
    mat4 modelWorld;
    uint matIdx;
};

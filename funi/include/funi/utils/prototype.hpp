#include "Handle.hpp"
#include "SlotMap.hpp"
#include "UUID.hpp"
#include <cstdint>
#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>
#include <vector>

using namespace glm;
using namespace std;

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

enum LIGHT_TYPE : uint8_t {
  LIGHT_POINT = 0,
  LIGHT_DIRECTIONAL,
  LIGHT_SPOT,
};

struct AABB {
  vec3 min;
  vec3 max;
};

struct Transform {
  vec3 position{0.0f};
  quat rotation{1.0f, 0.0f, 0.0f, 0.0f};
  vec3 scale{1.0f};

  mat4 modelLocal{1.0f};
  mat4 modelWorld{1.0f};

  bool dirty = true;
};

struct ComponentHandle {
  uint32_t index;
  uint32_t generation;
};

struct MeshComponent {
  MeshID mesh;
  MaterialID material;
  AABB aabb;
};

struct LightComponent {
  LIGHT_TYPE type;
  vec3 color;
  float power;
  float attenuation;
};

struct Node {
  NODE_TYPE type;
  Transform transform;
  ComponentHandle data;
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
  SlotMap<MeshComponent> m_meshComponent;
  SlotMap<LightComponent> m_lightComponent;
  NodeID m_root;
  NodeID m_selected;
  bool m_dirty = true;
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
  AABB aabb;
};

struct Image {
  UUID id;
  string name;
  uint width;
  uint height;
  uint channels;
  uint texHandle;
  bool isCubeMap = false;
};

enum BRDF_TYPE : uint8_t {
  BRDF_NONE = 0,
  BRDF_PHONG,
  BRDF_COOK_TORRANCE,
};

struct Material {
  UUID id;
  string name;
  BRDF_TYPE shading;
  vec3 albedo;
  vec3 emission;
  float roughness;
  float metalness;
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

  MaterialID addMaterial(Material material);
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
  SlotMap<Material> m_materials;
  SlotMap<Image> m_images;

  bool m_dirty = true;
};

struct TexRef {
  uint32_t layer;
  uint32_t index;
};

struct alignas(16) GPUMaterial {
  vec4 albedo;
  vec4 emission;
  vec4 RMB;

  TexRef albedoTx;
  TexRef normalTx;
  TexRef roughnessTx;
  TexRef metalnessTx;
  TexRef emissionTx;
};

struct alignas(16) GPULight {
  vec4 position_type;
  vec4 direction_power;
  vec4 color_attenuation;
};

/*
FRUSTRUM CULLING PASS:
    Input: Global AABB list, camera
    Output: Global visibility bool vector

for mesh in active meshes{
    STREAM COMPACTION PASS:
        Input: Global visibility bool vector, Global transforms + MeshComponents vector
        Output: Compacted instances vector, num of visible instances

    GEOMETRY PASS (Indirect instanced draw):
    GLOBAL
        Binded VAO
        Binded FBO
        uniform mat4 view;
        uniform mat4 viewProj;
        uniform mat4 normal;
        buffer Materials {
            uint size;
            GPUMaterial[] data;
        };
        uniform sampler2DArray tex256;
        uniform sampler2DArray tex512;
        uniform sampler2DArray tex1024;
        uniform sampler2DArray tex2048;
    VERTEX
        in vec3 inPos;
        in vec3 inNormal;
        in vec2 inTexCoord;
        in mat4 inModelMat;
        in mat4 inNormalMat;
        in uint inMaterialIdx;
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
        out vec3 outEmission;
        out vec4 outRMB; // Roughness, metalness, BRDF
}

AO PASS (SSAO?):
    uniform Sampler2D DepthTex;
    uniform Image2D AOTex;

SHADING PASS:
    uniform Sampler2D albedoTex;
    uniform Sampler2D RMBTex;
    uniform Sampler2D NormalTex;
    uniform Sampler2D DepthTex;
    uniform Sampler2D EmissionTex;
    uniform Sampler2D AOTex;
    uniform samplerCube cubeMap;
    buffer Lights {
        uint size;
        GPULight[] data;
    };

    uniform Image2D shadedTex;

POSTPROCESSING:
    1. FXAA
    2. Bloom
    3. Tonemaping

*/

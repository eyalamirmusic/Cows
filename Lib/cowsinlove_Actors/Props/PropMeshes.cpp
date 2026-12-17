#include "Props/PropMeshes.h"

#include <BlenderSupport/Extraction/MeshExtraction.h>
#include <BlenderSupport/Import/GltfImporter.h>
#include <ResEmbed/ResEmbed.h>

#include <array>
#include <map>
#include <string_view>

namespace Cows
{
namespace
{
struct PropMesh final
{
    Shape shape;
    std::string_view file;
    std::string_view material;
};

constexpr std::array<PropMesh, 9> propMeshes {{
    {Shape::BarnWall, "barn.glb", "wall"},
    {Shape::BarnTrim, "barn.glb", "trim"},
    {Shape::BarnRoof, "barn.glb", "roof"},
    {Shape::BarnWood, "barn.glb", "wood"},
    {Shape::BarnHay, "barn.glb", "hay"},
    {Shape::BarnMetal, "barn.glb", "metal"},
    {Shape::BarnTwine, "barn.glb", "twine"},
    {Shape::BaleStraw, "bale.glb", "straw"},
    {Shape::BaleTwine, "bale.glb", "twine"},
}};

const PropMesh* findPropMesh(Shape shape)
{
    for (const auto& mesh: propMeshes)
        if (mesh.shape == shape)
            return &mesh;

    return nullptr;
}

Vector<BlenderSupport::ExtractedMesh>
    importEmbeddedMeshesByMaterial(std::string_view file)
{
    auto resource = ResEmbed::get(std::string(file), "Models");
    auto bytes = Span<const std::uint8_t> {resource.data(), resource.size()};

    auto processing = BlenderSupport::MeshProcessing {};
    processing.weldVertices = true;

    auto imported = BlenderSupport::importGltf(bytes, {}, processing);

    if (!imported.model)
        return {};

    return BlenderSupport::extractMeshes(*imported.model);
}

const Vector<BlenderSupport::ExtractedMesh>& getMeshesInFile(std::string_view file)
{
    static const auto files = []
    {
        auto imported =
            std::map<std::string_view, Vector<BlenderSupport::ExtractedMesh>> {};

        for (const auto& mesh: propMeshes)
            if (!imported.contains(mesh.file))
                imported.emplace(mesh.file,
                                 importEmbeddedMeshesByMaterial(mesh.file));

        return imported;
    }();

    return files.at(file);
}

MeshData convertToMeshData(const BlenderSupport::ExtractedMesh* extracted)
{
    auto mesh = MeshData {};

    if (extracted == nullptr)
        return mesh;

    for (auto index = 0; index < extracted->getNumVertices(); ++index)
        mesh.vertices.add({extracted->positions[index], extracted->normals[index]});

    mesh.indices = extracted->indices;
    return mesh;
}
} // namespace

bool isPropShape(Shape shape)
{
    return findPropMesh(shape) != nullptr;
}

MeshData makePropMesh(Shape shape)
{
    const auto* mesh = findPropMesh(shape);
    const auto& meshesInFile = getMeshesInFile(mesh->file);
    return convertToMeshData(
        BlenderSupport::findExtractedMesh(meshesInFile, mesh->material));
}
} // namespace Cows

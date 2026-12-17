#include <BlenderSupport/Extraction/MeshExtraction.h>
#include <BlenderSupport/Import/GltfImporter.h>
#include <ResEmbed/ResEmbed.h>

#include <NanoTest/NanoTest.h>

#include <algorithm>
#include <cstdint>
#include <string>

using namespace nano;

namespace
{
void checkEmbeddedGlbHoldsExactlyTheseMaterials(
    const std::string& file, std::initializer_list<const char*> materials)
{
    auto resource = ResEmbed::get(file, "Models");
    check(!resource.empty());

    auto bytes = eacp::Span<const std::uint8_t> {resource.data(), resource.size()};
    auto imported = BlenderSupport::importGltf(bytes);
    check(imported.model.has_value());

    if (!imported.model)
        return;

    auto meshes = BlenderSupport::extractMeshes(*imported.model);
    auto numMaterials = static_cast<int>(materials.size());
    check(meshes.size() == numMaterials);

    for (auto material: materials)
    {
        const auto* mesh = BlenderSupport::findExtractedMesh(meshes, material);
        check(mesh != nullptr);

        if (mesh == nullptr)
            continue;

        check(mesh->getNumTriangles() > 0);
        check(mesh->positions.size() == mesh->normals.size());

        auto numVertices = static_cast<std::uint32_t>(mesh->getNumVertices());
        auto everyIndexIsAVertex =
            std::all_of(mesh->indices.begin(),
                        mesh->indices.end(),
                        [numVertices](auto index) { return index < numVertices; });
        check(everyIndexIsAVertex);
    }
}
} // namespace

auto tCommittedGlbs = test("PropMeshes/theEmbeddedGlbsHoldEveryMaterial") = []
{
    checkEmbeddedGlbHoldsExactlyTheseMaterials(
        "barn.glb", {"wall", "trim", "roof", "wood", "hay", "metal", "twine"});
    checkEmbeddedGlbHoldsExactlyTheseMaterials("bale.glb", {"straw", "twine"});
};

#include <EACPModels/Extraction/MeshExtraction.h>
#include <EACPModels/Files/BundledAssets.h>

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
    check(EACPModels::bundledAssetBytes(file).has_value());

    auto imported = EACPModels::importBundledGltf(file);
    check(imported.model.has_value());

    if (!imported.model)
        return;

    auto meshes = EACPModels::extractMeshes(*imported.model);
    auto numMaterials = static_cast<int>(materials.size());
    check(meshes.size() == numMaterials);

    for (auto material: materials)
    {
        const auto* mesh = EACPModels::findExtractedMesh(meshes, material);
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

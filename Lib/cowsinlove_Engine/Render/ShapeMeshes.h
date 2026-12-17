#pragma once

#include "Render/Instances.h"
#include "Render/Mesh.h"

#include <functional>

namespace Cows
{
// One mesh per Shape, at its getShapeIndex: what a SurfaceBatch draws with.
// detail coarsens the solids only; content meshes keep the detail they were
// made at.
struct ShapeMeshes final
{
    explicit ShapeMeshes(const std::function<MeshData(Shape)>& content,
                         float detail = 1.f);

    Span<const Blocks::GpuMesh> getMeshes() const { return meshes; }
    Span<const Blocks::BoundingSphere> getBoundingSpheres() const
    {
        return boundingSpheres;
    }

private:
    Vector<Blocks::GpuMesh> meshes;
    Vector<Blocks::BoundingSphere> boundingSpheres;
};
} // namespace Cows

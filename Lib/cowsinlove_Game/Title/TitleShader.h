#pragma once

#include "Title/TitleFont.h"

#include "Render/Lighting.h"
#include "Render/Mesh.h"

namespace Cows
{
// Unshadowed: the title stands over the scene.
struct TitleShader final : Blocks::ComposedProgram
{
    TitleShader();

    void define() override;

    void reflectMembers(ShaderVisitor& visitor) override
    {
        scene.visit(visitor);
        EACP_GPU_FIELDS(visitor, placement, titleColor)
    }

    SceneUniforms scene;
    Uniform<Float4x4> placement;
    Uniform<Float3> titleColor;
};
} // namespace Cows

#pragma once

#include "Render/Instances.h"
#include "Render/Lighting.h"
#include "Render/Mesh.h"

namespace Cows
{
struct CornerVertex final
{
    Maths::Vec2 position;
};

// Draws SurfaceBatch instances through Blocks::drawInstances. Without
// spotted it skips the patchwork noise, whatever the material says.
struct SurfaceShader final : LitProgram
{
    explicit SurfaceShader(bool spottedToUse = true);

    void define() override;

    bool spotted = true;
};

struct GlowShader final : Blocks::ComposedProgram
{
    GlowShader();

    void define() override;

    void reflectMembers(ShaderVisitor& visitor) override
    {
        camera.visit(visitor);
        haze.visit(visitor);
        EACP_GPU_FIELDS(visitor, cameraRight, cameraUp)
    }

    Blocks::CameraUniforms camera;
    Blocks::HazeUniforms haze;
    Uniform<Float3> cameraRight;
    Uniform<Float3> cameraUp;
};
} // namespace Cows

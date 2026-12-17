#pragma once

#include "Render/Common.h"

#include <BlenderSupportBlocks/Program/ComposedProgram.h>
#include <BlenderSupportBlocks/Shading/SceneUniforms.h>
#include <BlenderSupportBlocks/Shadows/ShadowMap.h>
#include <BlenderSupportBlocks/Shadows/ShadowReceiver.h>

namespace Cows
{
Blocks::StylisedLight makeOriginalLight();
Blocks::SkyGradient makeOriginalSky();
// The mist fades into the sky's horizon.
Blocks::Haze makeOriginalHaze(const Blocks::SkyGradient& sky);

// The original's light, sky and mist, all linear.
struct Lighting final
{
    Blocks::StylisedLight light = makeOriginalLight();
    Blocks::SkyGradient sky = makeOriginalSky();
    Blocks::Haze haze = makeOriginalHaze(sky);
    Maths::Vec3 sunColour {1.f, 0.86f, 0.55f};
};

// What every lit program of the scene reads, set once per pass.
struct SceneUniforms final
{
    void visit(ShaderVisitor& visitor)
    {
        camera.visit(visitor);
        light.visit(visitor);
        haze.visit(visitor);
        EACP_GPU_FIELDS(visitor, time)
    }

    void set(const Lighting& lighting,
             const Maths::Mat4& viewProjection,
             const Maths::Vec3& eye,
             float seconds)
    {
        camera.set(viewProjection, eye);
        light.set(lighting.light);
        haze.set(lighting.haze);
        time = seconds;
    }

    // mist scales the haze: 0 for the sky's own things, which sit behind it.
    Float3 applyHaze(const Float3& lit, const Float3& world, const Float& mist) const
    {
        return haze.applyTo(lit, camera.eyePosition, world, mist);
    }

    Blocks::CameraUniforms camera;
    Blocks::StylisedLightUniforms light;
    Blocks::HazeUniforms haze;
    Uniform<Float> time;
};

// A scene program the key light's shadow falls on. Its shadow filter is the
// blocksShadowFilter override (makeShadowFilterOverrides), and its colour
// goes out through the blocksToneCurve override, left at the original's
// soft shoulder.
struct LitProgram : Blocks::ComposedProgram
{
    void reflectMembers(ShaderVisitor& visitor) override
    {
        scene.visit(visitor);
        shadow.visit(visitor);
    }

    void setUniforms(const Lighting& lighting,
                     const Maths::Mat4& viewProjection,
                     const Maths::Vec3& eye,
                     float seconds,
                     Blocks::ShadowMap& shadowMap)
    {
        scene.set(lighting, viewProjection, eye, seconds);
        shadow.set(shadowMap);
    }

    SceneUniforms scene;
    Blocks::ShadowReceiverUniforms shadow;
};

OverrideValues makeShadowFilterOverrides(Blocks::ShadowFilter filter);
} // namespace Cows

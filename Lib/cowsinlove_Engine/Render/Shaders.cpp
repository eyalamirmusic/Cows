#include "Render/Shaders.h"

#include <BlenderSupportBlocks/Instances/InstanceTransform.h>
#include <BlenderSupportBlocks/Shading/ToneCurve.h>

using namespace Maths;

namespace Cows
{
namespace
{
constexpr auto spotThreshold = 0.55f;
} // namespace

SurfaceShader::SurfaceShader(bool spottedToUse)
    : spotted(spottedToUse)
{
    compile();
}

void SurfaceShader::define()
{
    namespace Shading = Blocks::Shading;

    auto attribute = [this](auto field)
    { return instanceInput(field, Blocks::instanceAttributesSlot); };

    auto position = vertexInput(&Vertex::position);
    auto normal = vertexInput(&Vertex::normal);
    auto instance = Blocks::pullInstanceTransform(*this);

    auto world = instance.point(position);
    setPosition(scene.camera.viewProjection * float4(world, 1.f));

    auto surface = varying(world);
    auto surfaceNormal = normalize(varying(instance.normal(normal)));
    auto color = varying(attribute(&SurfaceAttributes::color));
    auto material = varying(attribute(&SurfaceAttributes::material));
    auto mist = varying(attribute(&SurfaceAttributes::mist));

    auto spots = constant(0.f);

    if (spotted)
    {
        auto pattern = float4x4(attribute(&SurfaceAttributes::pattern0),
                                attribute(&SurfaceAttributes::pattern1),
                                attribute(&SurfaceAttributes::pattern2),
                                attribute(&SurfaceAttributes::pattern3));
        auto patternPosition = varying((pattern * float4(position, 1.f)).xyz());
        auto blotch = Shading::valueNoise(patternPosition * 1.8f) * 0.72f
                      + Shading::valueNoise(patternPosition * 4.6f) * 0.28f;
        auto edge = fwidth(blotch) + 0.004f;
        spots = smoothstep(spotThreshold - edge, spotThreshold + edge, blotch)
                * material.x();
    }

    auto spotColor = float3(constant(0.012f), 0.011f, 0.014f);
    auto albedo = mix(color.xyz(), spotColor, spots);

    auto filter = Blocks::declareShadowFilter(*this);
    auto keyVisibility =
        Blocks::sampleShadow(*this, shadow, filter, surface, surfaceNormal);

    auto lit = Shading::shadeStylised(scene.light.values(),
                                      scene.camera.eyePosition,
                                      {albedo,
                                       surfaceNormal,
                                       surface,
                                       keyVisibility,
                                       material.z(),
                                       material.w() * (1.f - spots * 0.4f)});

    auto emission = material.y();
    auto glowing = lit * max(1.f - emission, 0.f) + color.xyz() * emission;
    auto shaded = scene.applyHaze(glowing, surface, mist);

    setFragment(float4(
        Blocks::applyToneCurve(Blocks::declareToneCurve(*this), shaded), color.w()));
}

GlowShader::GlowShader()
{
    compile();
}

void GlowShader::define()
{
    auto corner = vertexInput(&CornerVertex::position);
    auto centerAndSize = instanceInput(&GlowInstance::centerAndSize, 1);
    auto color = instanceInput(&GlowInstance::color, 1);

    auto offset =
        (cameraRight * corner.x() + cameraUp * corner.y()) * centerAndSize.w();
    auto world = centerAndSize.xyz() + offset;

    setPosition(camera.viewProjection * float4(world, 1.f));

    auto uv = varying(corner);
    auto tint = varying(color.xyz());
    auto mist = varying(color.w());
    auto surface = varying(world);

    auto distance = dot(uv, uv);
    auto falloff = exp(-distance * 4.5f) * (1.f - smoothstep(0.55f, 1.f, distance));
    auto clear = 1.f - haze.amountAt(camera.eyePosition, surface) * mist;

    setFragment(float4(tint * (falloff * clear), falloff * clear));
}
} // namespace Cows

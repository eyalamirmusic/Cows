#include "Render/Lighting.h"

using namespace Maths;

namespace Cows
{
Blocks::StylisedLight makeOriginalLight()
{
    auto light = Blocks::StylisedLight {};
    light.towardKey = normalize(Vec3 {0.8f, 0.95f, 0.3f});
    light.keyColour = {1.12f, 1.f, 0.84f};
    light.skyAmbient = {0.3f, 0.45f, 0.62f};
    light.groundAmbient = {0.1f, 0.16f, 0.05f};
    light.rimDirection = normalize(Vec3 {0.45f, 0.35f, -0.8f});
    light.rimColour = {1.f, 0.82f, 0.5f};
    light.specularStrength = 0.55f;
    light.rimStrength = 0.55f;
    return light;
}

Blocks::SkyGradient makeOriginalSky()
{
    auto sky = Blocks::SkyGradient {};
    sky.horizonColour = {0.5f, 0.78f, 1.f};
    sky.skyColour = {0.25f, 0.68f, 1.f};
    sky.zenithColour = {0.12f, 0.4f, 0.86f};
    return sky;
}

Blocks::Haze makeOriginalHaze(const Blocks::SkyGradient& sky)
{
    auto haze = Blocks::Haze {};
    haze.colour = sky.horizonColour;
    haze.start = 12.f;
    haze.density = 0.055f;
    haze.heightFalloff = 0.09f;
    return haze;
}

OverrideValues makeShadowFilterOverrides(Blocks::ShadowFilter filter)
{
    auto values = OverrideValues {};
    Blocks::setShadowFilter(values, filter);
    return values;
}
} // namespace Cows

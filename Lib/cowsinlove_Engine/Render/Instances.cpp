#include "Render/Instances.h"

using namespace Maths;

namespace Cows
{
SurfaceInstance
    makeInstance(const Mat4& model, const Material& material, const Mat4& pattern)
{
    auto instance = SurfaceInstance {};
    instance.transform = Blocks::InstanceTransform::from(model);

    auto& attributes = instance.attributes;
    attributes.pattern0 = pattern.column(0);
    attributes.pattern1 = pattern.column(1);
    attributes.pattern2 = pattern.column(2);
    attributes.pattern3 = pattern.column(3);
    attributes.color = {
        material.color.x, material.color.y, material.color.z, material.alpha};
    attributes.material = {
        material.spots, material.emission, material.softness, material.gloss};
    attributes.mist = material.mist;
    return instance;
}
} // namespace Cows

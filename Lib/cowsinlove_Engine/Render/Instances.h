#pragma once

#include "Render/Common.h"

#include <BlenderSupportBlocks/Instances/InstanceLists.h>

namespace Cows
{
struct Material final
{
    Maths::Vec3 color;
    float alpha = 1.f;

    // 0 for plain parts.
    float spots = 0.f;
    float emission = 0.f;
    // Wraps light round the terminator, for soft things like clouds.
    float softness = 0.f;
    float gloss = 0.3f;
    // 0 for the sky's own things, which sit behind the mist.
    float mist = 1.f;
};

// What the surface shaders read beside the transform, at
// Blocks::instanceAttributesSlot. Matrices go as columns since a vertex
// attribute cannot be a matrix.
struct SurfaceAttributes final
{
    // The rest pose, so spots stay painted on while the cow hops and squashes.
    Maths::Vec4 pattern0;
    Maths::Vec4 pattern1;
    Maths::Vec4 pattern2;
    Maths::Vec4 pattern3;
    Maths::Vec4 color;
    Maths::Vec4 material;
    float mist = 1.f;
};

struct SurfaceInstance final
{
    Blocks::InstanceTransform transform;
    SurfaceAttributes attributes;
};

SurfaceInstance makeInstance(const Maths::Mat4& model,
                             const Material& material,
                             const Maths::Mat4& pattern = {});

// Additive; color.w is Material::mist.
struct GlowInstance final
{
    Maths::Vec4 centerAndSize;
    Maths::Vec4 color;
};

inline GlowInstance makeGlow(const Maths::Vec3& center,
                             float size,
                             const Maths::Vec3& color,
                             float mist = 1.f)
{
    return {{center.x, center.y, center.z, size}, {color.x, color.y, color.z, mist}};
}

enum class Shape
{
    Sphere,
    Capsule,
    Horn,
    Heart,
    Barrel,
    Box,
    Wedge,
    Cylinder,
    Cone,
    Belly,
    BellyBand,
    Seat,
    SeatBand,
    BucketCrown,
    BucketBrim,
    WizardCone,
    WizardBrim,
    Star,
    BarnWall,
    BarnTrim,
    BarnRoof,
    BarnWood,
    BarnHay,
    BarnMetal,
    BarnTwine,
    BaleStraw,
    BaleTwine
};

constexpr auto shapeCount = 27;

// The mesh a shape's instances draw in ShapeMeshes, and its list in a batch.
constexpr int getShapeIndex(Shape shape)
{
    return static_cast<int>(shape);
}

struct SurfaceBatch final
{
    void add(Shape shape, const SurfaceInstance& instance)
    {
        lists.add(getShapeIndex(shape), instance.transform, instance.attributes);
    }

    void clear() { lists.clear(); }

    int getNumInstances(Shape shape) const
    {
        return lists.getNumInstances(getShapeIndex(shape));
    }

    Blocks::InstanceLists<SurfaceAttributes> lists {shapeCount};
};
} // namespace Cows

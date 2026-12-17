#pragma once

#include "Render/Common.h"

#include <array>
#include <cstdint>

namespace Cows
{
// The z each NoiseLattice channel holds Blocks::Shading::valueNoise at.
constexpr std::array<float, 4> latticePlanes {0.5f, 2.5f, 3.5f, 7.5f};

// RGBA8, one texel per cell, already mixed across z.
Vector<std::uint8_t> makeNoiseLattice();

struct NoiseLattice final
{
    NoiseLattice();

    static constexpr int size = 256;

    Texture texture;
};

constexpr TextureSampling latticeSampling {TextureFilter::Linear,
                                           TextureAddressMode::Repeat};

// valueNoise at latticePlanes[plane] in one fetch, tiling every NoiseLattice::size.
Float latticeNoise(const Uniform<Texture2D>& lattice,
                   const Float2& position,
                   int plane);
} // namespace Cows

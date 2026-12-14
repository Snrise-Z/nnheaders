#pragma once

#include <nn/types.h>

namespace nn::g3d {

class ResMaterial;

// TODO
class MaterialObj {
private:
    const ResMaterial* m_ResMaterial;

    // The remaining members are not modelled yet. The size has to stay exact, because material
    // objects are stored in a contiguous array whose elements are addressed by index.
    u8 _8[0x78];
};

}  // namespace nn::g3d

/**
 * @file EmitterSet.h
 * @brief VFX emitter set implementation.
 */

#pragma once

#include <nn/gfx/gfx_Types.h>
#include <nn/types.h>
#include <nn/util/MathTypes.h>
#include <nn/vfx/Types.h>

namespace nn {
namespace vfx {

/// One emitter set.  A system creates, calculates and draws emitter sets; an emitter set owns the
/// emitters that were created from an emitter set resource and their particles.
class EmitterSet {
public:
    /// Sets up the emitter set from the emitter set resource with the given ids.  Returns whether
    /// every emitter resource could be set up.
    bool Initialize(int, int, int, int, int, Heap*);

    /// Restores the per-frame state of the emitter set.
    void ResetCommon();

    /// Creates an emitter from the emitter resource.  The emitter is added to the emitter list when
    /// parent is null.
    Emitter* CreateEmitter(const EmitterResource*, int, Emitter*, int);

    /// Tears down the emitters of the given list and returns whether the list is empty afterwards.
    bool FinalizeEmitterList(Emitter*);

    /// Releases the emitter set and returns whether it could be finalized.
    bool Finalize();

    /// Calculates the emitter set for the given number of frames.
    void ForceCalculate(int);

    /// Calculates the emitter set and writes the sorted particle list that the callback fills in.
    void Calculate(float, BufferSwapMode, bool,
                   EmitterCalculationResult (*)(EmitterCalculateLodArg&));

    /// Calculates one emitter and returns whether it should be removed from its emitter list.
    EmitterCalculationResult
    CalculateEmitter(Emitter*, BufferSwapMode, bool,
                     EmitterCalculationResult (*)(EmitterCalculateLodArg&));

    void DrawEmitter(gfx::CommandBuffer*, Emitter*, unsigned int, bool, void*, DrawParameterArg*,
                     bool (*)(EmitterDrawCullArg&), void (*)(DrawEmitterProfilerArg&));
    void Draw(gfx::CommandBuffer*, unsigned int, bool, void*, DrawParameterArg*,
              bool (*)(EmitterDrawCullArg&), void (*)(DrawEmitterProfilerArg&));

    /// Removes the emitter from its list.
    void RemoveEmitterFromList(Emitter*);

    /// Starts fading the emitter set out.
    void Fade();

    void SetEmissionRatioScale(float);
    void SetEmissionIntervalScale(float);
    void SetParticleLifeScale(float);

    /// Applies the transform of the emitter set to all of its emitters.
    void SetMatrix(const util::neon::MatrixRowMajor4x3fType&);

    /// Kills the emitter set; the emitter set is removed from the system when immediately is true.
    void Kill(bool);

    /// Returns whether the emitter set contains an emitter that never stops.
    bool IsHaveInfinityEmitter() const;

    /// Returns the emitter with the given index in the emitter list, or null.
    Emitter* GetAliveEmitter(int) const;

    /// Emits one particle for every emitter with manual particle emission.
    void EmitParticle(const util::neon::Vector3fType&, void*);

    void SetEmitterColor0(const util::neon::Vector4fType&);
    void SetEmitterColor1(const util::neon::Vector4fType&);

    /// Emits the given number of particles for every emitter with manual particle emission.
    void SetManualParticleEmissionWithParticleCount(int);

    /// Overrides the callback set that is used by the emitters of this emitter set.
    void OverwriteCustomActionCallbackSet(CallbackSet*);

private:
    u8 _0[0x0e];          // 0x00
    bool mIsManual;       // 0x0e  manual particle emission is used
    u8 _0f[0x20 - 0x0f];  // 0x0f

    System* mSystem;        // 0x20
    u8 _28[0x2c - 0x28];    // 0x28
    s32 mEmitterSetId;      // 0x2c
    u8 _30[0x44 - 0x30];    // 0x30
    s32 mMaxParticleCount;  // 0x44
    u8 _48[0x174 - 0x48];   // 0x48

    s32 mEmitterCount;       // 0x174
    u8 _178[0x194 - 0x178];  // 0x178
    s32 mParticleCount0;     // 0x194
    s32 mParticleCount1;     // 0x198
    s32 mParticleCount2;     // 0x19c
    u8 _1a0[0x228 - 0x1a0];  // 0x1a0

    EmitterSetResource* mEmitterSetResource;  // 0x228
    u8 _230[0x240 - 0x230];                   // 0x230
    EmitReservationInfo* mReservationInfo;    // 0x240
    s32 mMaxEmitCountPerFrame;                // 0x248
    s32 mEmitReservationCursor;               // 0x24c
    u8 _250[0x260 - 0x250];                   // 0x250
};

static_assert(sizeof(EmitterSet) == 0x260, "EmitterSet size");

}  // namespace vfx
}  // namespace nn

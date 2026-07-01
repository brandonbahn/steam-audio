//
// SteamAudioParameterInterface
//
// Defines a MetaSound parameter interface that exposes Steam Audio's per-source
// simulation outputs (occlusion and 3-band transmission) inside a MetaSound graph,
// mirroring the way Unreal's built-in UE.Source.* interfaces work.
//
// Adapted from Microsoft Project Acoustics' AcousticsParameterInterface
// (Copyright (c) 2022 Microsoft Corporation, Licensed under the MIT License).
//

#pragma once

#include "IAudioExtensionPlugin.h"
#include "IAudioParameterInterfaceRegistry.h"

// Defines a MetaSound interface that inputs Steam Audio parameters.
namespace SteamAudioParameterInterface
{
    const extern FName Name;

    namespace Inputs
    {
        const extern FName Occlusion;
        const extern FName TransmissionLow;
        const extern FName TransmissionMid;
        const extern FName TransmissionHigh;
    } // namespace Inputs

    Audio::FParameterInterfacePtr GetInterface();
    void RegisterInterface();
} // namespace SteamAudioParameterInterface

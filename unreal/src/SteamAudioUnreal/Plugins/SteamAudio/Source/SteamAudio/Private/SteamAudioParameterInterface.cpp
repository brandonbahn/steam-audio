//
// SteamAudioParameterInterface
//
// Adapted from Microsoft Project Acoustics' AcousticsParameterInterface
// (Copyright (c) 2022 Microsoft Corporation, Licensed under the MIT License).
//

#include "SteamAudioParameterInterface.h"
#include "Sound/SoundBase.h"

// Required for ensuring the node is supported by all languages in engine.
#define LOCTEXT_NAMESPACE "SteamAudioParameterInterface"

#define AUDIO_PARAMETER_INTERFACE_NAMESPACE "SteamAudio"

namespace SteamAudioParameterInterface
{
    const FName Name = AUDIO_PARAMETER_INTERFACE_NAMESPACE;

    // The input parameters to the Steam Audio MetaSound interface.
    namespace Inputs
    {
        const FName Occlusion = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("Occlusion");
        const FName TransmissionLow = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("Transmission.Low");
        const FName TransmissionMid = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("Transmission.Mid");
        const FName TransmissionHigh = AUDIO_PARAMETER_INTERFACE_MEMBER_DEFINE("Transmission.High");
    } // namespace Inputs

    Audio::FParameterInterfacePtr GetInterface()
    {
        struct FInterface : public Audio::FParameterInterface
        {
#if (ENGINE_MAJOR_VERSION == 5 && ENGINE_MINOR_VERSION <= 2)
            FInterface() : FParameterInterface(SteamAudioParameterInterface::Name, {1, 0}, *USoundBase::StaticClass())
#else
            FInterface() : FParameterInterface(SteamAudioParameterInterface::Name, {1, 0})
#endif
            {
                Inputs = {
                    // Occlusion (direct-path attenuation factor).
                    {FText(),
                     LOCTEXT(
                         "OcclusionDescription",
                         "Steam Audio occlusion factor for the direct path. 1 = fully audible (no occlusion), "
                         "0 = fully occluded."), // Hovertext
                     FName(),
                     {Inputs::Occlusion, 1.0f}},
                    // Transmission - low band.
                    {FText(),
                     LOCTEXT(
                         "TransmissionLowDescription",
                         "Low-frequency (up to 800 Hz) transmission through occluding geometry. "
                         "1 = full pass, 0 = fully blocked."), // Hovertext
                     FName(),
                     {Inputs::TransmissionLow, 1.0f}},
                    // Transmission - mid band.
                    {FText(),
                     LOCTEXT(
                         "TransmissionMidDescription",
                         "Mid-frequency (800 Hz - 8 kHz) transmission through occluding geometry. "
                         "1 = full pass, 0 = fully blocked."), // Hovertext
                     FName(),
                     {Inputs::TransmissionMid, 1.0f}},
                    // Transmission - high band.
                    {FText(),
                     LOCTEXT(
                         "TransmissionHighDescription",
                         "High-frequency (8 kHz and above) transmission through occluding geometry. "
                         "1 = full pass, 0 = fully blocked."), // Hovertext
                     FName(),
                     {Inputs::TransmissionHigh, 1.0f}},
                };
            }
        };

        static Audio::FParameterInterfacePtr InterfacePtr;
        if (!InterfacePtr.IsValid())
        {
            InterfacePtr = MakeShared<FInterface>();
        }

        return InterfacePtr;
    }

    void RegisterInterface()
    {
        Audio::IAudioParameterInterfaceRegistry& InterfaceRegistry = Audio::IAudioParameterInterfaceRegistry::Get();
        InterfaceRegistry.RegisterInterface(GetInterface());
    }
} // namespace SteamAudioParameterInterface

#undef AUDIO_PARAMETER_INTERFACE_NAMESPACE
#undef LOCTEXT_NAMESPACE

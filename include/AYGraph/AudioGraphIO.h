#pragma once
// AYGraph/AudioGraphIO.h — .ayagraph JSON save/load (v0.5) via AYSerializer

#include <AYGraph/AudioGraph.h>

#include <string>
#include <unordered_map>

namespace ayt::graph
{

// Wire format version written into the JSON root.
constexpr int kAudioGraphFileVersion = 2;
using LegacyAudioGraphClipKeys = std::unordered_map<ayt::audio::AudioClipId, std::string>;

/// Save PlayClip asset keys. An in-memory PlayClip needs a key before saving.
bool saveAudioGraphToString(const AudioGraph& graph, std::string& outJson,
                            std::string* outError = nullptr);
/// Require unique serialized node IDs and preserve outGraph on load failure.
bool loadAudioGraphFromString(const std::string& json, AudioGraph& outGraph,
                              std::string* outError = nullptr);
/// Migrate legacy PlayClip slots using a mapping from the original host.
bool loadAudioGraphFromString(const std::string& json, AudioGraph& outGraph,
                              const LegacyAudioGraphClipKeys& legacyKeys,
                              std::string* outError = nullptr);

bool saveAudioGraphToFile(const AudioGraph& graph, const std::string& path,
                          std::string* outError = nullptr);
bool loadAudioGraphFromFile(const std::string& path, AudioGraph& outGraph,
                            std::string* outError = nullptr);
bool loadAudioGraphFromFile(const std::string& path, AudioGraph& outGraph,
                            const LegacyAudioGraphClipKeys& legacyKeys,
                            std::string* outError = nullptr);

} // namespace ayt::graph

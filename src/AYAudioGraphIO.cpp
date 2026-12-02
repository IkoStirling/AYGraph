#include <AYGraph/AudioGraphIO.h>

#include <AYSerializer.h>
#include <AYIO/File.h>

#include <cstdint>
#include <unordered_map>

namespace ayt::graph
{

struct NodeDto {
    UInt32 id = 0;
    std::string kind;
    std::string debugName;
    std::string name;
    UInt32 clip = 0;
    std::string clipKey;
    std::string bus;
    Float32 volume = 1.0f;
    bool loop = false;
    Float32 linearGain = 1.0f;
    Float32 depthDb = -9.0f;
    Float32 attackPerSec = 24.0f;
    Float32 releasePerSec = 6.0f;
    std::string path;
    std::string entityName;
    Float32 posX = 0.0f;
    Float32 posY = 0.0f;
    Float32 posZ = 0.0f;
    Int32 spatialMode = 0;
    ayt::audio::SpatializationParams spatial;
};

struct EdgeDto {
    UInt32 from = 0;
    UInt32 to = 0;
};

struct GraphDto {
    Int32 version = kAudioGraphFileVersion;
    std::vector<NodeDto> nodes;
    std::vector<EdgeDto> edges;
};

namespace
{

using namespace ayt::serializer;

const char* kindToString(AudioGraphNodeKind k) {
    switch (k) {
        case AudioGraphNodeKind::Trigger: return "Trigger";
        case AudioGraphNodeKind::PlayClip: return "PlayClip";
        case AudioGraphNodeKind::SetBusGain: return "SetBusGain";
        case AudioGraphNodeKind::ConfigureDuck: return "ConfigureDuck";
        case AudioGraphNodeKind::StopAll: return "StopAll";
        case AudioGraphNodeKind::StreamPlay: return "StreamPlay";
        case AudioGraphNodeKind::EmitterCue: return "EmitterCue";
    }
    return "Unknown";
}

bool kindFromString(const std::string& s, AudioGraphNodeKind& out) {
    if (s == "Trigger") { out = AudioGraphNodeKind::Trigger; return true; }
    if (s == "PlayClip") { out = AudioGraphNodeKind::PlayClip; return true; }
    if (s == "SetBusGain") { out = AudioGraphNodeKind::SetBusGain; return true; }
    if (s == "ConfigureDuck") { out = AudioGraphNodeKind::ConfigureDuck; return true; }
    if (s == "StopAll") { out = AudioGraphNodeKind::StopAll; return true; }
    if (s == "StreamPlay") { out = AudioGraphNodeKind::StreamPlay; return true; }
    if (s == "EmitterCue") { out = AudioGraphNodeKind::EmitterCue; return true; }
    return false;
}

const char* busToString(ayt::audio::AudioBus b) {
    using ayt::audio::AudioBus;
    switch (b) {
        case AudioBus::Master: return "Master";
        case AudioBus::Music: return "Music";
        case AudioBus::Sfx: return "Sfx";
        case AudioBus::Ui: return "Ui";
        case AudioBus::Voice: return "Voice";
        case AudioBus::Preview: return "Preview";
        default: break;
    }
    return "Sfx";
}

ayt::audio::AudioBus busFromString(const std::string& s) {
    using ayt::audio::AudioBus;
    if (s == "Master") return AudioBus::Master;
    if (s == "Music") return AudioBus::Music;
    if (s == "Ui") return AudioBus::Ui;
    if (s == "Voice") return AudioBus::Voice;
    if (s == "Preview") return AudioBus::Preview;
    return AudioBus::Sfx;
}

void serializeNodeFields(ISerializer& s, NodeDto& v) {
    s.field("id", v.id);
    s.field("kind", v.kind);
    s.field("debugName", v.debugName);
    s.field("name", v.name);
    if (v.kind != "PlayClip" || (s.isReading() && s.isFieldPending("clip"))) {
        s.field("clip", v.clip);
    }
    if (v.kind == "PlayClip" && (!s.isReading() || s.isFieldPending("clipKey"))) {
        s.field("clipKey", v.clipKey);
    }
    s.field("bus", v.bus);
    s.field("volume", v.volume);
    s.field("loop", v.loop);
    s.field("linearGain", v.linearGain);
    s.field("depthDb", v.depthDb);
    s.field("attackPerSec", v.attackPerSec);
    s.field("releasePerSec", v.releasePerSec);
    s.field("path", v.path);
    s.field("entityName", v.entityName);
    s.field("posX", v.posX);
    s.field("posY", v.posY);
    s.field("posZ", v.posZ);
    s.field("spatialMode", v.spatialMode);
    if (v.kind != "PlayClip" || (s.isReading() && !s.isFieldPending("spatial"))) return;
    s.beginObject("spatial");
    auto& spatial = v.spatial;
    auto attenuation = static_cast<UInt8>(spatial.attenuation);
    s.field("attenuation", attenuation);
    spatial.attenuation = static_cast<decltype(spatial.attenuation)>(attenuation);
    s.field("velocityX", spatial.velocity.x);
    s.field("velocityY", spatial.velocity.y);
    s.field("velocityZ", spatial.velocity.z);
    s.field("forwardX", spatial.forward.x);
    s.field("forwardY", spatial.forward.y);
    s.field("forwardZ", spatial.forward.z);
    s.field("referenceDistance", spatial.referenceDistance);
    s.field("maxDistance", spatial.maxDistance);
    s.field("rolloffFactor", spatial.rolloffFactor);
    s.field("minGain", spatial.minGain);
    s.field("maxGain", spatial.maxGain);
    s.field("stereoPan", spatial.stereoPan);
    s.field("spatialBlend", spatial.spatialBlend);
    s.field("innerConeAngleDeg", spatial.innerConeAngleDeg);
    s.field("outerConeAngleDeg", spatial.outerConeAngleDeg);
    s.field("outerConeGain", spatial.outerConeGain);
    s.field("airAbsorptionGainPerMeter", spatial.airAbsorptionGainPerMeter);
    s.field("occlusion", spatial.occlusion);
    s.field("obstruction", spatial.obstruction);
    s.field("occlusionLowPassHz", spatial.occlusionLowPassHz);
    s.field("reverbSend", spatial.reverbSend);
    s.field("environmentPreset", spatial.environmentPreset);
    s.field("sourceRadius", spatial.sourceRadius);
    s.field("priority", spatial.priority);
    s.field("curveCount", spatial.customCurveCount);
    for (unsigned i = 0; i < std::min<unsigned>(spatial.customCurveCount, spatial.kMaxCustomCurvePoints); ++i) {
        s.field(("distance" + std::to_string(i)).c_str(), spatial.customCurve[i].distance);
        s.field(("gain" + std::to_string(i)).c_str(), spatial.customCurve[i].gain);
    }
    s.endObject();
}

void serializeEdgeFields(ISerializer& s, EdgeDto& v) {
    s.field("from", v.from);
    s.field("to", v.to);
}

NodeDto nodeToDto(const AudioGraphNode& n) {
    NodeDto d{};
    d.id = n.id;
    d.kind = kindToString(n.kind);
    d.debugName = n.debugName;
    switch (n.kind) {
        case AudioGraphNodeKind::Trigger:
            d.name = n.trigger.name;
            break;
        case AudioGraphNodeKind::PlayClip:
            d.clipKey = n.playClip.clipKey;
            d.bus = busToString(n.playClip.bus);
            d.volume = n.playClip.volume;
            d.loop = n.playClip.loop;
            d.spatial = n.playClip.spatial;
            d.posX = n.playClip.spatial.position.x;
            d.posY = n.playClip.spatial.position.y;
            d.posZ = n.playClip.spatial.position.z;
            d.spatialMode = static_cast<Int32>(n.playClip.spatial.mode);
            break;
        case AudioGraphNodeKind::SetBusGain:
            d.bus = busToString(n.setBusGain.bus);
            d.linearGain = n.setBusGain.linearGain;
            break;
        case AudioGraphNodeKind::ConfigureDuck:
            d.depthDb = n.configureDuck.depthDb;
            d.attackPerSec = n.configureDuck.attackPerSec;
            d.releasePerSec = n.configureDuck.releasePerSec;
            break;
        case AudioGraphNodeKind::StopAll:
            break;
        case AudioGraphNodeKind::StreamPlay:
            d.path = n.streamPlay.path;
            d.bus = busToString(n.streamPlay.bus);
            d.volume = n.streamPlay.volume;
            d.loop = n.streamPlay.loop;
            break;
        case AudioGraphNodeKind::EmitterCue:
            d.clip = n.emitterCue.clip;
            d.entityName = n.emitterCue.entityName;
            d.bus = busToString(n.emitterCue.bus);
            d.volume = n.emitterCue.volume;
            d.loop = n.emitterCue.loop;
            break;
    }
    return d;
}

} // namespace

GraphDto graphToDto(const AudioGraph& graph) {
    GraphDto dto{};
    dto.version = kAudioGraphFileVersion;
    for (const AudioGraphNode& n : graph.nodes()) {
        if (n.id == InvalidAudioGraphNodeId) {
            continue;
        }
        dto.nodes.push_back(nodeToDto(n));
    }
    for (const AudioGraphEdge& e : graph.edges()) {
        EdgeDto ed{};
        ed.from = e.from;
        ed.to = e.to;
        dto.edges.push_back(ed);
    }
    return dto;
}

bool dtoToNodeAdd(AudioGraph& g, const NodeDto& d, int version,
                  const LegacyAudioGraphClipKeys& legacyKeys,
                  AudioGraphNodeId& outId, std::string* outError) {
    AudioGraphNodeKind kind{};
    if (!kindFromString(d.kind, kind)) {
        if (outError) {
            *outError = "unknown node kind: " + d.kind;
        }
        return false;
    }
    switch (kind) {
        case AudioGraphNodeKind::Trigger:
            outId = g.addTrigger(d.name, d.debugName.empty() ? nullptr : d.debugName.c_str());
            break;
        case AudioGraphNodeKind::PlayClip: {
            AudioGraphPlayClipParams p{};
            if (version < 2) {
                const auto key = legacyKeys.find(d.clip);
                if (key == legacyKeys.end() || key->second.empty()) {
                    if (outError) *outError = "legacy PlayClip slot " + std::to_string(d.clip) +
                        " needs an asset key from the original host";
                    return false;
                }
                p.clipKey = key->second;
            } else {
                if (d.clipKey.empty() || d.clip != ayt::audio::InvalidClipId) {
                    if (outError) *outError = "saved PlayClip requires an asset key";
                    return false;
                }
                p.clipKey = d.clipKey;
            }
            p.bus = busFromString(d.bus);
            p.volume = d.volume;
            p.loop = d.loop;
            p.spatial = d.spatial;
            p.spatial.position = {d.posX, d.posY, d.posZ};
            p.spatial.mode = static_cast<ayt::audio::SpatializationParams::Mode>(d.spatialMode);
            outId = g.addPlayClip(p, d.debugName.empty() ? nullptr : d.debugName.c_str());
            break;
        }
        case AudioGraphNodeKind::SetBusGain: {
            AudioGraphSetBusGainParams p{};
            p.bus = busFromString(d.bus);
            p.linearGain = d.linearGain;
            outId = g.addSetBusGain(p, d.debugName.empty() ? nullptr : d.debugName.c_str());
            break;
        }
        case AudioGraphNodeKind::ConfigureDuck: {
            AudioGraphConfigureDuckParams p{};
            p.depthDb = d.depthDb;
            p.attackPerSec = d.attackPerSec;
            p.releasePerSec = d.releasePerSec;
            outId = g.addConfigureDuck(p, d.debugName.empty() ? nullptr : d.debugName.c_str());
            break;
        }
        case AudioGraphNodeKind::StopAll:
            outId = g.addStopAll(d.debugName.empty() ? nullptr : d.debugName.c_str());
            break;
        case AudioGraphNodeKind::StreamPlay: {
            AudioGraphStreamPlayParams p{};
            p.path = d.path;
            p.bus = busFromString(d.bus);
            p.volume = d.volume;
            p.loop = d.loop;
            outId = g.addStreamPlay(p, d.debugName.empty() ? nullptr : d.debugName.c_str());
            break;
        }
        case AudioGraphNodeKind::EmitterCue: {
            AudioGraphEmitterCueParams p{};
            p.clip = d.clip;
            p.entityName = d.entityName;
            p.bus = busFromString(d.bus);
            p.volume = d.volume;
            p.loop = d.loop;
            outId = g.addEmitterCue(p, d.debugName.empty() ? nullptr : d.debugName.c_str());
            break;
        }
    }
    if (outId == InvalidAudioGraphNodeId) {
        if (outError) {
            *outError = "failed to materialize node kind " + d.kind;
        }
        return false;
    }
    return true;
}

} // namespace ayt::graph

namespace ayt::serializer
{

template<>
struct SerializerFor<ayt::graph::NodeDto, void> {
    static void apply(ISerializer& s, ayt::graph::NodeDto& v, const char* name) {
        if (name) {
            s.beginObject(name);
        }
        ayt::graph::serializeNodeFields(s, v);
        if (name) {
            s.endObject();
        }
    }
    static void applyRead(ISerializer& s, ayt::graph::NodeDto& v, const char* name) {
        apply(s, v, name);
    }
};

template<>
struct SerializerFor<ayt::graph::EdgeDto, void> {
    static void apply(ISerializer& s, ayt::graph::EdgeDto& v, const char* name) {
        if (name) {
            s.beginObject(name);
        }
        s.field("from", v.from);
        s.field("to", v.to);
        if (name) {
            s.endObject();
        }
    }
    static void applyRead(ISerializer& s, ayt::graph::EdgeDto& v, const char* name) {
        apply(s, v, name);
    }
};

template<>
struct SerializerFor<ayt::graph::GraphDto, void> {
    static void apply(ISerializer& s, ayt::graph::GraphDto& v, const char* name) {
        s.beginObject(name);
        s.field("version", v.version);
        s.field("nodes", v.nodes);
        s.field("edges", v.edges);
        s.endObject();
    }
    static void applyRead(ISerializer& s, ayt::graph::GraphDto& v, const char* name) {
        apply(s, v, name);
    }
};

} // namespace ayt::serializer

namespace ayt::graph
{

bool saveAudioGraphToString(const AudioGraph& graph, std::string& outJson,
                            std::string* outError) {
    using namespace ayt::serializer;
    std::string err;
    if (!graph.validate(&err)) {
        if (outError) {
            *outError = err;
        }
        return false;
    }
    for (const auto& node : graph.nodes()) {
        if (node.kind == AudioGraphNodeKind::PlayClip && node.playClip.clipKey.empty()) {
            if (outError) *outError = "saving PlayClip requires an asset key";
            return false;
        }
    }
    GraphDto dto = graphToDto(graph);
    auto writer = createSerializer(Format::Json, /*prettyPrint=*/true);
    SerializerFor<GraphDto>::apply(*writer, dto, "ayagraph");
    outJson = writer->output();
    return !outJson.empty();
}

bool loadAudioGraphFromString(const std::string& json, AudioGraph& outGraph,
                              std::string* outError) {
    return loadAudioGraphFromString(json, outGraph, LegacyAudioGraphClipKeys{}, outError);
}

bool loadAudioGraphFromString(const std::string& json, AudioGraph& outGraph,
                              const LegacyAudioGraphClipKeys& legacyKeys,
                              std::string* outError) {
    using namespace ayt::serializer;
    GraphDto dto{};
    auto reader = createSerializer(Format::Json);
    reader->deserialize(json);
    if (auto error = reader->lastError(); !error.ok()) {
        if (outError) *outError = error.message;
        return false;
    }
    SerializerFor<GraphDto>::applyRead(*reader, dto, "ayagraph");
    if (auto error = reader->lastError(); !error.ok()) {
        if (outError) *outError = error.message;
        return false;
    }

    if (dto.version > kAudioGraphFileVersion) {
        if (outError) {
            *outError = "unsupported ayagraph version";
        }
        return false;
    }

    AudioGraph candidate;
    std::unordered_map<UInt32, AudioGraphNodeId> idMap;
    for (const NodeDto& n : dto.nodes) {
        AudioGraphNodeId nid = InvalidAudioGraphNodeId;
        if (!dtoToNodeAdd(candidate, n, dto.version, legacyKeys, nid, outError)) {
            return false;
        }
        if (!idMap.emplace(n.id, nid).second) {
            if (outError) *outError = "duplicate audio graph node id: " + std::to_string(n.id);
            return false;
        }
    }
    for (const EdgeDto& e : dto.edges) {
        const auto fromIt = idMap.find(e.from);
        const auto toIt = idMap.find(e.to);
        if (fromIt == idMap.end() || toIt == idMap.end()) {
            if (outError) {
                *outError = "edge references unknown node id";
            }
            return false;
        }
        if (!candidate.connect(fromIt->second, toIt->second)) {
            if (outError) {
                *outError = "failed to connect edge";
            }
            return false;
        }
    }
    std::string err;
    if (!candidate.validate(&err)) {
        if (outError) {
            *outError = err;
        }
        return false;
    }
    outGraph = std::move(candidate);
    return true;
}

bool saveAudioGraphToFile(const AudioGraph& graph, const std::string& path,
                          std::string* outError) {
    std::string json;
    if (!saveAudioGraphToString(graph, json, outError)) {
        return false;
    }
    ayt::io::File f(path, ayt::io::File::Mode::BinaryWrite);
    if (!f.isOpen()) {
        if (outError) {
            *outError = "failed to open for write: " + path;
        }
        return false;
    }
    if (f.write(json.data(), json.size()) != json.size()) {
        if (outError) {
            *outError = "failed to write: " + path;
        }
        return false;
    }
    return true;
}

bool loadAudioGraphFromFile(const std::string& path, AudioGraph& outGraph,
                            std::string* outError) {
    return loadAudioGraphFromFile(path, outGraph, LegacyAudioGraphClipKeys{}, outError);
}

bool loadAudioGraphFromFile(const std::string& path, AudioGraph& outGraph,
                            const LegacyAudioGraphClipKeys& legacyKeys,
                            std::string* outError) {
    ayt::io::File f(path, ayt::io::File::Mode::BinaryRead);
    if (!f.isOpen()) {
        if (outError) {
            *outError = "failed to open for read: " + path;
        }
        return false;
    }
    const size_t n = f.size();
    std::string json(n, '\0');
    if (n > 0 && f.read(json.data(), n) != n) {
        if (outError) {
            *outError = "failed to read: " + path;
        }
        return false;
    }
    return loadAudioGraphFromString(json, outGraph, legacyKeys, outError);
}

} // namespace ayt::graph
